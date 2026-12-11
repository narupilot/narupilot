#!/usr/bin/env python3
"""Validate the assembled Linux runtime in its real consumer loading context."""
from __future__ import annotations

import os
from pathlib import Path
import re
import subprocess
import sys

MPC_DIR = Path("openpilot/selfdrive/controls/lib/longitudinal_mpc_lib")
PRIVATE_DIR = MPC_DIR / "c_generated_code"
PRIVATE_LIBS = ("libacados.so", "libblasfeo.so", "libhpipm.so", "libqpOASES_e.so.3.1")
SOLVER = PRIVATE_DIR / "libacados_ocp_solver_long.so"
CONSUMER = MPC_DIR / "acados_ocp_solver_pyx.so"


def loader(path: Path, private_dir: Path | None = None) -> subprocess.CompletedProcess:
  env = dict(os.environ)
  # Check the real consumer without global search-path assistance. For the four
  # bundled leaf libraries only, reproduce the solver's inherited ORIGIN scope.
  env.pop("LD_LIBRARY_PATH", None)
  env.pop("LD_PRELOAD", None)
  if private_dir is not None:
    env["LD_LIBRARY_PATH"] = str(private_dir)
  return subprocess.run(["ldd", str(path)], env=env, stdout=subprocess.PIPE,
                        stderr=subprocess.STDOUT, text=True, timeout=60)


def resolved_paths(output: str) -> dict[str, Path]:
  return {name: Path(path).resolve() for name, path in
          re.findall(r"^\s*(\S+)\s+=>\s+(/[^\s]+)\s+\(", output, re.MULTILINE)}


def verify_private_resolution(root: Path, output: str) -> list[str]:
  paths = resolved_paths(output)
  errors = []
  for name in PRIVATE_LIBS:
    expected = (root / PRIVATE_DIR / name).resolve()
    if paths.get(name) != expected:
      errors.append(f"{name}: consumer resolved {paths.get(name)} rather than {expected}")
  return errors


def check(root: Path, machine_expected: str = "AArch64") -> list[str]:
  errors = []
  checked = 0
  firmware = []
  private = {PRIVATE_DIR / name for name in PRIVATE_LIBS}
  required = private | {SOLVER, CONSUMER}
  for path in sorted(required):
    if not (root / path).is_file():
      errors.append(f"required MPC runtime object absent: {path}")
  for path in sorted(p for p in root.rglob("*") if p.is_file()):
    with path.open("rb") as stream:
      if stream.read(4) != b"\x7fELF":
        continue
    relative = path.relative_to(root)
    header = subprocess.run(["readelf", "-h", str(path)], capture_output=True, text=True)
    match = re.search(r"^\s*Machine:\s*(.+)$", header.stdout, re.MULTILINE)
    machine = match.group(1).strip() if match else ""
    if header.returncode:
      errors.append(f"unreadable ELF header: {relative}")
      continue
    if machine == "ARM" and relative.parts[0] == "panda":
      firmware.append(str(relative))
      continue
    if machine != machine_expected:
      errors.append(f"unexpected ELF machine {machine!r}: {relative}")
      continue
    dynamic = subprocess.run(["readelf", "-d", str(path)], capture_output=True, text=True)
    if dynamic.returncode:
      errors.append(f"unreadable ELF dynamic section: {relative}")
      continue
    if "(NEEDED)" not in dynamic.stdout:
      continue
    checked += 1
    result = loader(path, root / PRIVATE_DIR if relative in private else None)
    if result.returncode or "not found" in result.stdout:
      errors.append(f"unresolved dependencies for {relative}:\n{result.stdout}")
    if relative in {SOLVER, CONSUMER}:
      errors.extend(f"{relative}: {message}" for message in verify_private_resolution(root, result.stdout))
  if not checked:
    errors.append("no dynamically linked runtime ELF was checked")
  print(f"Checked {checked} ELF dependency sets; excluded {len(firmware)} Panda MCU firmware objects")
  return errors


def main() -> int:
  root = Path(sys.argv[1]).resolve()
  errors = check(root)
  for error in errors:
    print(error, file=sys.stderr)
  if errors:
    return 1
  # Actual production entry point, without LD_LIBRARY_PATH or preloaded vendor
  # libraries. No vehicle interface, hardware process, or actuation is started.
  os.environ.pop("LD_LIBRARY_PATH", None)
  os.environ.pop("LD_PRELOAD", None)
  from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import LongitudinalMpc
  mpc = LongitudinalMpc()
  mpc.reset()
  maps = Path("/proc/self/maps").read_text()
  for name in PRIVATE_LIBS:
    expected = str((root / PRIVATE_DIR / name).resolve())
    if expected not in maps:
      raise RuntimeError(f"actual MPC initialization did not load packaged library: {name}")
  print("Initialized and reset the packaged longitudinal MPC using its normal loader scope.")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
