#!/usr/bin/env python3
"""Emit the experimental NaruPilot UI bridge patch; never deploy a sender."""

from __future__ import annotations

import argparse
import ast
import difflib
from pathlib import Path
import subprocess
import sys


MIRROR_COMMIT = "5e82f95e1eee663c58284423256a875ae694c4d5"
UI_ROOT = "openpilot/system/ui/lib/"
SETTINGS_ROOT = "openpilot/selfdrive/ui/mici/layouts/settings/"
RENDERER = UI_ROOT + "application.py"
SETTINGS = SETTINGS_ROOT + "settings.py"
PINNED_UI_BLOBS = {
  RENDERER: "9e9d7897f632b831e62e967fea5b35d0d2d0c694",
  SETTINGS: "2e45db8c9d5f78f7e332969c8e1a2bd407017ba8",
}
HELPERS = {
  UI_ROOT + "zoompilot_capture.py": "zoompilot/capture_hook.py",
  UI_ROOT + "zoompilot_raw_ipc.py": "zoompilot/ui_source.py",
  UI_ROOT + "zoompilot_media_contract.py": "comma/media_contract.py",
  UI_ROOT + "zoompilot_mici_control.py": "zoompilot/mici_control.py",
  SETTINGS_ROOT + "comma_mirror.py": "zoompilot/mici_panel.py",
}
MAX_SOURCE_BYTES = 256 * 1024


def git(repo: Path, *args: str) -> bytes:
  return subprocess.run(
    ["git", "--no-replace-objects", "-C", str(repo), *args],
    stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=True, timeout=20,
  ).stdout


def entry(repo: Path, commit: str, path: str) -> str | None:
  info = git(repo, "ls-tree", commit, "--", path)
  if not info:
    return None
  metadata, name = info.rstrip(b"\n").split(b"\t")
  mode, kind, oid = metadata.decode("ascii").split()
  if mode != "100644" or kind != "blob" or name.decode("utf-8") != path:
    raise ValueError(f"expected a plain tracked Python source file: {path}")
  return oid


def read_source(repo: Path, commit: str, path: str, expected_oid: str | None = None) -> str:
  oid = entry(repo, commit, path)
  if oid is None or (expected_oid is not None and oid != expected_oid):
    raise ValueError(f"source does not match the reviewed Git blob: {path}")
  if int(git(repo, "cat-file", "-s", oid)) > MAX_SOURCE_BYTES:
    raise ValueError(f"source exceeds experiment size limit: {path}")
  source = git(repo, "cat-file", "blob", oid).decode("utf-8")
  if not source.strip() or not source.endswith("\n"):
    raise ValueError(f"source is empty or lacks a final newline: {path}")
  return source


def templates(source: str) -> dict[str, str]:
  wanted = {"IMPORT", "CALL", "SETTINGS_IMPORT", "SETTINGS_TILE"}
  result = {}
  for node in ast.parse(source).body:
    if isinstance(node, ast.Assign) and len(node.targets) == 1 and isinstance(node.targets[0], ast.Name):
      name = node.targets[0].id
      if name in wanted:
        value = ast.literal_eval(node.value)
        if not isinstance(value, str) or not value:
          raise ValueError(f"invalid Mirror adapter template: {name}")
        result[name] = value
  if set(result) != wanted:
    raise ValueError("the pinned Mirror adapter template is incomplete")
  return result


def inject(source: str, anchor: str, amended: str) -> str:
  if source.count(anchor) != 1 or amended in source:
    raise ValueError("expected exactly one unpatched UI anchor")
  return source.replace(anchor, amended, 1)


def build_patch(target_repo: Path, mirror_repo: Path) -> str:
  target = git(target_repo, "rev-parse", "--verify", "HEAD^{commit}").strip().decode("ascii")
  hooks = templates(read_source(mirror_repo, MIRROR_COMMIT, "zoompilot/install_capture.py"))
  renderer = read_source(target_repo, target, RENDERER, PINNED_UI_BLOBS[RENDERER])
  settings = read_source(target_repo, target, SETTINGS, PINNED_UI_BLOBS[SETTINGS])
  new_renderer = inject(renderer, "import raylib_nb as rl\n", "import raylib_nb as rl\n" + hooks["IMPORT"])
  anchor = "        rl.end_drawing()\n"
  new_renderer = inject(new_renderer, anchor, hooks["CALL"] + anchor)
  anchor = "from openpilot.system.ui.lib.application import gui_app, FontWeight\n"
  new_settings = inject(settings, anchor, anchor + hooks["SETTINGS_IMPORT"])
  anchor = "      developer_btn,\n    ])\n"
  new_settings = inject(new_settings, anchor, anchor[:-1] + hooks["SETTINGS_TILE"])

  changes = [(RENDERER, renderer, new_renderer), (SETTINGS, settings, new_settings)]
  for dest, src in HELPERS.items():
    if entry(target_repo, target, dest) is not None:
      raise ValueError(f"refusing to replace an existing integration source: {dest}")
    changes.append((dest, "", read_source(mirror_repo, MIRROR_COMMIT, src)))

  parts: list[str] = []
  for path, old, new in changes:
    # Syntax-check without importing a target module or executing Mirror code.
    ast.parse(new, filename=path)
    parts.append(f"diff --git a/{path} b/{path}\n")
    if not old:
      parts.append("new file mode 100644\n")
    parts.extend(difflib.unified_diff(
      old.splitlines(keepends=True), new.splitlines(keepends=True),
      fromfile=f"a/{path}" if old else "/dev/null", tofile=f"b/{path}",
    ))
  return "".join(parts)


def main() -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--target", type=Path, required=True, help="NaruPilot source checkout with reviewed UI blobs")
  parser.add_argument("--mirror", type=Path, required=True, help="Mirror checkout containing the pinned commit")
  args = parser.parse_args()
  try:
    patch = build_patch(args.target, args.mirror)
  except (OSError, ValueError, SyntaxError, subprocess.SubprocessError) as error:
    parser.exit(2, f"Mirror experiment refused: {error}\n")
  sys.stdout.write(patch)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
