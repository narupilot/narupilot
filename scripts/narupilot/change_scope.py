#!/usr/bin/env python3
"""Classify changed files for product validation and UI render requirements.

Unknown paths and an empty/unavailable diff fail closed: they require product
validation and a UI render. Documentation-only exceptions remain explicit.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from dataclasses import dataclass
from pathlib import PurePosixPath

OWNERSHIP_FILE = "narupilot/patches/operational-files.txt"
BRANDING_PATCH_DIR = "narupilot/patches/versions/0001-branding/"
DEV_SERIES = "narupilot/patches/dev.series"
UPSTREAM_BASELINE_FILE = "narupilot/deployment/staging-baseline.json"

DOC_ONLY_FILES = {
  "README.md",
  "AGENTS.md",
  ".github/pull_request_template.md",
  "scripts/narupilot/patch_docs.py",
  "tests/narupilot/test_patch_docs.py",
}

CATEGORY_ORDER = (
  "metadata",
  "ui",
  "python",
  "safety",
  "model",
  "native",
  "submodules",
  "build-automation",
  "unknown",
)

SUBMODULES = {
  "panda",
  "opendbc_repo",
  "msgq_repo",
  "rednose_repo",
  "teleoprtc_repo",
  "tinygrad_repo",
  "openpilot/sunnypilot/neural_network_data",
}

UI_ROOTS = (
  "openpilot/sunnypilot/ui/",
  "openpilot/selfdrive/ui/",
  "openpilot/system/ui/",
  "tests/narupilot/render_screensaver.py",
  "scripts/narupilot/capture_branding_ui.py",
  "openpilot/selfdrive/ui/tests/diff/replay.py",
)
PYTHON_ROOTS = (
  "openpilot/",
  "selfdrive/",
  "system/",
  "common/",
  "cereal/",
  "opendbc/",
)
SAFETY_ROOTS = (
  "openpilot/sunnypilot/selfdrive/controls/",
  "openpilot/selfdrive/car/",
  "openpilot/selfdrive/controls/",
  "openpilot/selfdrive/locationd/",
  "openpilot/selfdrive/monitoring/",
  "openpilot/panda/",
)
MODEL_ROOTS = (
  "openpilot/sunnypilot/selfdrive/modeld/",
  "openpilot/selfdrive/modeld/",
  "openpilot/sunnypilot/neural_network_data/",
  "tinygrad_repo/",
)
NATIVE_SUFFIXES = {".c", ".cc", ".cpp", ".h", ".hpp", ".capnp", ".cereal", ".rs"}
BUILD_FILES = {
  "SConstruct",
  "Makefile",
  "pyproject.toml",
  "uv.lock",
  "requirements.txt",
  "setup.py",
}


@dataclass(frozen=True)
class ChangeScope:
  product_change: bool
  categories: tuple[str, ...]
  affected_targets: tuple[str, ...]
  render_required: bool


def is_operational_path(path: str) -> bool:
  normalized = PurePosixPath(path).as_posix()
  return normalized in DOC_ONLY_FILES or normalized.startswith("docs/")


def docs_patch_ownership_only(diff: str) -> bool:
  """Allow only adding the docs/patches ownership glob to the product filter."""
  added = []
  removed = []
  for line in diff.splitlines():
    if line.startswith("+++") or line.startswith("---") or not line:
      continue
    if line.startswith("+"):
      added.append(line[1:])
    elif line.startswith("-"):
      removed.append(line[1:])
  return added == ["docs/patches/**"] and not removed


def product_change(paths: list[str], ownership_diff: str | None = None) -> bool:
  # Missing diffs are never treated as safe documentation-only changes.
  if not paths:
    return True
  for path in paths:
    if is_operational_path(path):
      continue
    if path == OWNERSHIP_FILE and ownership_diff is not None and docs_patch_ownership_only(ownership_diff):
      continue
    return True
  return False


def git_output(args: list[str], repo: str = ".") -> str:
  return subprocess.run(args, cwd=repo, check=True, text=True, capture_output=True).stdout


def changed_paths(base: str, head: str, repo: str = ".") -> list[str]:
  output = git_output(
    ["git", "diff", "--name-only", "--no-renames", base, head, "--"],
    repo=repo,
  )
  return [line for line in output.splitlines() if line]


def _starts_with(path: str, roots: tuple[str, ...]) -> bool:
  return any(path == root.rstrip("/") or path.startswith(root) for root in roots)


def classify_path(path: str) -> tuple[set[str], set[str], bool]:
  normalized = PurePosixPath(path).as_posix()
  categories: set[str] = set()
  targets: set[str] = set()
  render = False

  if is_operational_path(normalized):
    return {"metadata"}, {"documentation"}, False
  if normalized == UPSTREAM_BASELINE_FILE:
    return {"metadata"}, {"upstream-baseline"}, False
  if normalized == OWNERSHIP_FILE or normalized.startswith("narupilot/patches/"):
    categories.add("metadata")
    targets.add("patch-catalog")
    if normalized.startswith(BRANDING_PATCH_DIR):
      categories.add("ui")
      targets.add("branding-ui")
      render = True
    return categories, targets, render

  if normalized in SUBMODULES or any(normalized.startswith(root.rstrip("/") + "/") for root in SUBMODULES):
    categories.add("submodules")
    submodule = next((root for root in SUBMODULES if normalized == root or normalized.startswith(root.rstrip("/") + "/")), normalized)
    targets.add(f"submodule:{submodule}")
    if submodule == "panda":
      categories.add("safety")
      targets.add("panda-safety")
    if submodule in {"tinygrad_repo", "openpilot/sunnypilot/neural_network_data"}:
      categories.add("model")
      targets.add("model-inference")
    return categories, targets, False

  if _starts_with(normalized, UI_ROOTS):
    categories.add("ui")
    if normalized.startswith("openpilot/system/ui/"):
      targets.add("system-ui")
    elif normalized.startswith("openpilot/selfdrive/ui/sunnypilot/"):
      targets.add("sunnypilot-ui")
    elif normalized.startswith("openpilot/selfdrive/ui/"):
      targets.add("mici-ui")
    else:
      targets.add("ui-render")
    render = True

  if _starts_with(normalized, MODEL_ROOTS) or normalized.endswith((".onnx", ".onnx.gz", ".tflite")):
    categories.add("model")
    targets.add("model-inference")

  if _starts_with(normalized, SAFETY_ROOTS):
    categories.add("safety")
    targets.add("vehicle-safety")

  path = PurePosixPath(normalized)
  if path.suffix == ".py" and _starts_with(normalized, PYTHON_ROOTS):
    categories.add("python")
    targets.add("python-source")
  if path.suffix in NATIVE_SUFFIXES:
    categories.add("native")
    targets.add("native-code")

  if normalized == "openpilot/common/hardware/comma/agnos.json":
    categories.add("build-automation")
    targets.add("agnos-system")
    render = True
  if (normalized.startswith(".github/workflows/") or normalized.startswith("scripts/narupilot/")
      or normalized.startswith("tests/narupilot/") or normalized in BUILD_FILES or path.name == "SConscript"):
    if path.name == "SConscript":
      render = True
    categories.add("build-automation")
    targets.add("ci-and-build")
    if normalized in {"scripts/narupilot/capture_branding_ui.py", "tests/narupilot/render_screensaver.py"}:
      categories.add("ui")
      targets.add("ui-render")
      render = True

  if not categories:
    categories.add("unknown")
    targets.add(f"unknown:{normalized}")
    render = True
  return categories, targets, render


def _branding_version(series: str) -> str | None:
  selected: list[str] = []
  for raw in series.splitlines():
    line = raw.strip()
    if not line or line.startswith("#"):
      continue
    if line.count("@") != 1:
      raise ValueError(f"invalid dev.series reference: {line}")
    patch_id, version = line.split("@", 1)
    if not patch_id or not version:
      raise ValueError(f"invalid dev.series reference: {line}")
    if patch_id == "0001-branding":
      selected.append(version)
  if len(selected) > 1:
    raise ValueError("dev.series selects multiple 0001-branding versions")
  return selected[0] if selected else None


def branding_series_changed(base: str, head: str, repo: str = ".") -> bool:
  """Return whether dev.series selects a different branding patch version."""
  before = git_output(["git", "show", f"{base}:{DEV_SERIES}"], repo=repo)
  after = git_output(["git", "show", f"{head}:{DEV_SERIES}"], repo=repo)
  return _branding_version(before) != _branding_version(after)


def _ordered(values: set[str], order: tuple[str, ...]) -> tuple[str, ...]:
  return tuple(name for name in order if name in values)


def classify_scope(base: str, head: str, repo: str = ".") -> ChangeScope:
  paths = changed_paths(base, head, repo)
  ownership_diff = ""
  if OWNERSHIP_FILE in paths:
    ownership_diff = git_output(
      ["git", "diff", "--no-ext-diff", "--unified=0", base, head, "--", OWNERSHIP_FILE],
      repo=repo,
    )

  categories: set[str] = set()
  targets: set[str] = set()
  render = not paths
  if not paths:
    categories.add("unknown")
    targets.add("unknown")

  for path in paths:
    path_categories, path_targets, path_render = classify_path(path)
    categories.update(path_categories)
    targets.update(path_targets)
    render = render or path_render

  if DEV_SERIES in paths:
    categories.add("metadata")
    targets.add("patch-catalog")
    try:
      if branding_series_changed(base, head, repo):
        categories.add("ui")
        targets.add("branding-ui")
        render = True
    except (OSError, ValueError, subprocess.CalledProcessError):
      categories.add("unknown")
      targets.add("unknown:branding-series")
      render = True

  ordered_categories = _ordered(categories, CATEGORY_ORDER)
  return ChangeScope(
    product_change=product_change(paths, ownership_diff if ownership_diff else None),
    categories=ordered_categories,
    affected_targets=tuple(sorted(targets)),
    render_required=render,
  )


def classify(base: str, head: str, repo: str = ".") -> bool:
  """Backward-compatible product-impact result."""
  return classify_scope(base, head, repo).product_change


def _emit(scope: ChangeScope) -> None:
  print(f"product_change={'true' if scope.product_change else 'false'}")
  print(f"categories={','.join(scope.categories)}")
  print(f"affected_targets={','.join(scope.affected_targets)}")
  print(f"render_required={'true' if scope.render_required else 'false'}")


def _fail_closed() -> ChangeScope:
  return ChangeScope(True, ("unknown",), ("unknown",), True)


def main(argv: list[str] | None = None) -> int:
  parser = argparse.ArgumentParser()
  parser.add_argument("command", choices=("classify",))
  parser.add_argument("--base", required=True)
  parser.add_argument("--head", required=True)
  parser.add_argument("--repo", default=".")
  args = parser.parse_args(argv)
  try:
    scope = classify_scope(args.base, args.head, args.repo)
  except (OSError, subprocess.CalledProcessError, ValueError) as exc:
    print(f"change-scope: could not inspect diff; fail closed: {exc}", file=sys.stderr)
    scope = _fail_closed()
  _emit(scope)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
