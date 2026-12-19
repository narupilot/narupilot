#!/usr/bin/env python3
"""Trusted-source-only preparation of an experimental opendbc integration patch."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

REPO = "narupilot/opendbc"
ID = "opendbc-integration"
SHA = re.compile(r"[0-9a-f]{40}\Z")
HASH = re.compile(r"[0-9a-f]{64}\Z")
TAG = re.compile(r"narupilot-dev-[0-9a-f]{64}\Z")
KEYS = ("channel", "source", "base", "parent_source", "patchset", "tree")


def require(condition, message):
  if not condition:
    raise ValueError(message)


def run(*args, data=None, env=None):
  return subprocess.run(args, input=data, stdout=subprocess.PIPE, check=True, env=env).stdout


def gh(path, binary=False):
  result = run("gh", "api", *(["-H", "Accept: application/octet-stream"] if binary else []), path)
  return result if binary else json.loads(result)


def canonical(obj):
  return (json.dumps(obj, sort_keys=True, separators=(",", ":")) + "\n").encode()


def digest(data):
  return hashlib.sha256(data).hexdigest()


def validate_manifest(m):
  require(set(m) == set(KEYS) | {"schema", "commit", "tag"}, "unexpected manifest fields")
  require(m["schema"] == 1 and m["channel"] == "dev", "not a dev release")
  for key in ("source", "base", "tree", "commit"):
    require(isinstance(m[key], str) and SHA.fullmatch(m[key]), f"invalid {key}")
  require(isinstance(m["parent_source"], str) and SHA.fullmatch(m["parent_source"]),
          "invalid parent source")
  require(isinstance(m["patchset"], str) and HASH.fullmatch(m["patchset"]), "invalid patchset")
  expected = "narupilot-dev-" + digest(canonical({k: m[k] for k in KEYS}))
  require(m["tag"] == expected, "tag does not bind manifest")


def verify_release(base, pinned):
  # Only releases produced by the dev channel are eligible. Never consume stable.
  pages = json.loads(run("gh", "api", "--paginate", "--slurp", f"repos/{REPO}/releases?per_page=100"))
  releases = [r for page in pages for r in page]
  candidates = [r for r in releases if r["prerelease"] and not r["draft"] and TAG.fullmatch(r["tag_name"])]
  require(candidates, "no published dev release")
  release = max(candidates, key=lambda r: r["published_at"])
  assets = {a["name"]: a for a in release["assets"]}
  require(len(assets) == len(release["assets"]) and set(assets) == {"release.json", "SHA256SUMS", "source.tar.gz"},
          "unexpected release assets")
  def asset(name):
    return gh(f"repos/{REPO}/releases/assets/{assets[name]['id']}", binary=True)
  manifest_bytes = asset("release.json")
  m = json.loads(manifest_bytes)
  validate_manifest(m)
  live = gh(f"repos/{REPO}/git/ref/heads/dev")["object"]
  require(live == dict(live, type="commit", sha=m["commit"]), "deployment moved")
  require(m["parent_source"] == git("rev-parse", "refs/remotes/origin/upstream").decode().strip(), "parent baseline mismatch")
  require(m["tag"] == release["tag_name"] and m["base"] == base, "release does not match official gitlink")
  sums = asset("SHA256SUMS").decode("ascii").splitlines()
  require(len(sums) == 2, "invalid checksum list")
  checks = {}
  for line in sums:
    match = re.fullmatch(r"([0-9a-f]{64})  (release\.json|source\.tar\.gz)", line)
    require(match and match[2] not in checks, "invalid checksum entry")
    checks[match[2]] = match[1]
  require(checks.get("release.json") == digest(manifest_bytes), "manifest checksum mismatch")
  # Stream the archive without extracting or executing it.
  proc = subprocess.Popen(["gh", "api", "-H", "Accept: application/octet-stream",
                           f"repos/{REPO}/releases/assets/{assets['source.tar.gz']['id']}"], stdout=subprocess.PIPE)
  h = hashlib.sha256()
  while chunk := proc.stdout.read(1024 * 1024):
    h.update(chunk)
  require(proc.wait() == 0 and h.hexdigest() == checks.get("source.tar.gz"), "archive checksum mismatch")
  ref = gh(f"repos/{REPO}/git/ref/tags/{m['tag']}")["object"]
  require(ref["type"] == "commit" and ref["sha"] == m["commit"], "tag target mismatch")
  commit = gh(f"repos/{REPO}/git/commits/{m['commit']}")
  require(commit["tree"]["sha"] == m["tree"], "deployment tree mismatch")
  recorded = json.loads(commit["message"])
  require(recorded == dict(m, commit=""), "deployment commit manifest mismatch")
  require(commit["parents"][-1]["sha"] == m["source"], "deployment source mismatch")
  require(len(commit["parents"]) in (1, 2), "invalid deployment parents")
  source = gh(f"repos/{REPO}/compare/{m['source']}...dev-source")
  require(source["status"] in ("ahead", "identical"), "source is outside dev-source")
  if pinned != m["commit"]:
    comparison = gh(f"repos/{REPO}/compare/{pinned}...{m['commit']}")
    require(comparison["status"] == "ahead", "deployment is not a forward update")
  return m


def git(*args, data=None, env=None):
  return run("git", "-c", "core.hooksPath=/dev/null", "-c", "commit.gpgSign=false", *args, data=data, env=env)


def prepare(out):
  def blob(path):
    # Read the protected branch as Git data. Never check out or execute its code.
    require(not path.startswith("/") and ".." not in Path(path).parts, "invalid source path")
    return git("show", f"refs/remotes/origin/dev-source:{path}")
  prefix = "narupilot/patches/"
  catalog = json.loads(blob(prefix + "catalog.json"))
  series = blob(prefix + "dev.series").decode()
  refs = [s.strip() for s in series.splitlines() if s.strip() and not s.strip().startswith("#")]
  matches = [r for r in refs if r.startswith(ID+"@")]
  if not matches:
    return None
  require(len(matches) == 1, "duplicate integration")
  old = matches[0].split("@")[1]
  require(re.fullmatch(r"1\.0\.[0-9]+", old), "unsupported integration version")
  entries = {p["id"]: p for p in catalog["patches"]}
  versions = {(p["id"], v["version"]): v for p in catalog["patches"] for v in p["versions"]}
  entry = versions[(ID, old)]
  original = blob(prefix + entry["file"])
  require(digest(original) == entry["sha256"], "existing patch checksum mismatch")
  pins = re.findall(rb"^\+Subproject commit ([0-9a-f]{40})$", original, re.M)
  require(len(pins) == 1, "expected one integration gitlink")
  pinned = pins[0].decode()
  base_line = git("ls-tree", "refs/remotes/origin/upstream", "opendbc_repo").decode().strip()
  match = re.fullmatch(r"160000 commit ([0-9a-f]{40})\topendbc_repo", base_line)
  require(match, "official opendbc gitlink missing")
  current = git("ls-tree", "refs/remotes/origin/dev-source", "opendbc_repo").decode().strip()
  require(current == f"160000 commit {pinned}\topendbc_repo", "gitlink and patch differ")
  m = verify_release(match[1], pinned)
  if m["commit"] == pinned:
    return None
  new = "1.0." + str(int(old.split(".")[-1]) + 1)
  require((ID, new) not in versions, "version already exists")
  with tempfile.TemporaryDirectory() as tmp:
    env = dict(os.environ, GIT_INDEX_FILE=tmp + "/index",
               GIT_AUTHOR_NAME="narupilot automation", GIT_AUTHOR_EMAIL="41898282+github-actions[bot]@users.noreply.github.com",
               GIT_COMMITTER_NAME="narupilot automation", GIT_COMMITTER_EMAIL="41898282+github-actions[bot]@users.noreply.github.com",
               GIT_AUTHOR_DATE="2000-01-01T00:00:00Z", GIT_COMMITTER_DATE="2000-01-01T00:00:00Z")
    upstream = git("rev-parse", "refs/remotes/origin/upstream").decode().strip()
    git("read-tree", upstream, env=env)
    for ref in refs:
      id_, ver = ref.split("@")
      item = versions[(id_, ver)]
      patch_data = blob(prefix + item["file"])
      require(digest(patch_data) == item["sha256"], "patch checksum mismatch")
      if id_ == ID:
        break
      git("apply", "--cached", "--binary", data=patch_data, env=env)
    prior_tree = git("write-tree", env=env).decode().strip()
    prior = git("commit-tree", prior_tree, "-p", upstream, data=b"Replayed development patches\n", env=env).decode().strip()
    git("apply", "--cached", "--binary", "--exclude=opendbc_repo", data=original, env=env)
    git("update-index", "--cacheinfo", f"160000,{m['commit']},opendbc_repo", env=env)
    tree = git("write-tree", env=env).decode().strip()
    message = f"narupilot {ID}@{new}\n\nopendbc dev release: {m['tag']}\nopendbc commit: {m['commit']}\n"
    commit = git("commit-tree", tree, "-p", prior, data=message.encode(), env=env).decode().strip()
    patch = git("format-patch", "-1", "--binary", "--full-index", "--no-signature", "--stdout", commit, env=env)
  rel = f"versions/{ID}/{new}.patch"
  entries[ID]["versions"].append(dict(version=new, file=rel, sha256=digest(patch), source_commit=commit,
                                      depends_on=entry["depends_on"], approval={"status": "experimental"}))
  doc = blob(f"docs/patches/{ID}.md").decode()
  doc += (f"\n<a id=\"version-{new.replace('.', '-')}\" ></a>\n## 버전 {new}\n\n"
          f"### 변경 사항\n\nopendbc 개발 릴리스 `{m['tag']}`로 고정합니다.\n\n"
          f"### 의존성\n\n" + (", ".join(f"`{x}`" for x in entry["depends_on"]) or "없음") +
          f"\n\n### 안전 영향\n\n차량 데이터베이스 변경에 대한 별도 검토와 실기기 검증이 필요합니다.\n\n"
          f"### 검증 결과\n\n릴리스 출처와 체크섬을 확인했습니다. 제품 및 실기기 검증은 미수행입니다.\n\n"
          f"### 실제 패치 파일\n\n- [`{new}.patch`](../../narupilot/patches/{rel})\n"
          f"- SHA-256 `{digest(patch)}`\n- 원본 커밋 `{commit}`\n")
  readme = blob("README.md").decode()
  lines = readme.splitlines(keepends=True)
  matches = [i for i, line in enumerate(lines) if line.startswith(f"| `{ID}` |")]
  require(len(matches) == 1, "integration README row missing")
  i = matches[0]
  old_link = f"[{old}](docs/patches/{ID}.md#version-{old.replace('.', '-')})"
  new_link = f"[{new}](docs/patches/{ID}.md#version-{new.replace('.', '-')})"
  require(lines[i].endswith(f" | {old_link} |\n"), "unexpected integration README row")
  lines[i] = lines[i].removesuffix(f"{old_link} |\n") + f"{new_link} |\n"
  files = {"README.md": "".join(lines).encode(), f"narupilot/patches/{rel}": patch,
           "narupilot/patches/catalog.json": (json.dumps(catalog, ensure_ascii=False, indent=2) + "\n").encode(),
           "narupilot/patches/dev.series": series.replace(f"{ID}@{old}", f"{ID}@{new}").encode(),
           f"docs/patches/{ID}.md": doc.encode()}
  out.mkdir(parents=True, exist_ok=True)
  for name, content in files.items():
    p = out / name
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_bytes(content)
  (out/"pin").write_text(m["commit"]+"\n")
  return new


def fingerprint(directory):
  files = sorted(p for p in directory.rglob("*") if p.is_file())
  return digest(canonical({str(p.relative_to(directory)): digest(p.read_bytes()) for p in files}))


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument("--output", type=Path, required=True)
  args = parser.parse_args()
  require(not args.output.exists() or not any(args.output.iterdir()), "output must be empty")
  version = prepare(args.output)
  if "GITHUB_OUTPUT" in os.environ:
    with open(os.environ["GITHUB_OUTPUT"], "a") as f:
      f.write(f"version={version or ''}\nfingerprint={fingerprint(args.output)}\n")


if __name__ == "__main__":
  main()
