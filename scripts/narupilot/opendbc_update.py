#!/usr/bin/env python3
"""Trusted-source-only preparation of an experimental opendbc integration patch."""
import argparse
import fnmatch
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
# Only reviewed dependency families may be regenerated automatically.
DEPENDENTS = {"speed-source-selection", "hyundai-lead-display", "maneuver-linked-turn-signals", "hyundai-cruise-engagement"}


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


def proposal_base(upstream, env):
  """Carry only the accepted upstream delta, projected through the Dev replay."""
  dev = "refs/remotes/origin/dev-source"
  previous = git("merge-base", dev, upstream).decode().strip()
  if previous == upstream:
    return git("rev-parse", dev+"^{tree}").decode().strip()
  trusted = Path(__file__).resolve().parents[2] / "narupilot/patches"
  patterns = [s.strip() for s in (trusted / "operational-files.txt").read_text().splitlines()
              if s.strip() and not s.lstrip().startswith("#")]
  suppressed = {item["path"] for item in json.loads((trusted / "suppressed-upstream-workflows.json").read_bytes())["suppressed"]}
  require(patterns and suppressed, "missing trusted operational manifest")
  def entries(ref):
    rows = (line.split(b"\t", 1) for line in git("ls-tree", "-rz", ref).split(b"\0") if line)
    return {os.fsdecode(name): meta for meta, name in rows}
  current = entries(dev)
  product = entries(git("write-tree", env=env).decode().strip())
  delta = {os.fsdecode(p) for p in git("diff", "--name-only", "--no-renames", "-z", previous, upstream).split(b"\0") if p}
  for path in sorted(delta & suppressed):
    require(path not in current and product.get(path, b"").startswith((b"100644 blob ", b"100755 blob ")),
            "unexpected inherited workflow state: "+path)
    print(f"Kept disabled for review: {path} {product[path].decode()}")
  for path in delta - suppressed - {"opendbc_repo"}:
    require(not path.startswith(".github/workflows/") and not any(fnmatch.fnmatchcase(path, x) for x in patterns),
            "upstream changed a protected operational path: "+path)
    if path in product:
      current[path] = product[path]
    else:
      current.pop(path, None)
  # Keep the previous gitlink until the explicitly checked pin is written.
  data = b"".join(meta+b"\t"+os.fsencode(name)+b"\0" for name, meta in current.items())
  git("read-tree", "--empty", env=env)
  git("update-index", "-z", "--index-info", data=data, env=env)
  return git("write-tree", env=env).decode().strip()


def dependency_mail(mail, original, prior, expected, env):
  # Reformatting on a new base changes blob IDs and hunk offsets. Keep the
  # complete reviewed diff, then independently replay the final mail bytes.
  def parts(data):
    offset = data.find(b"\ndiff --git ")
    require(offset >= 0, "patch has no product diff")
    return data[:offset], data[offset:]
  result = parts(mail)[0] + parts(original)[1]
  require(parts(result)[1] == parts(original)[1], "dependent diff changed")
  git("read-tree", prior, env=env)
  git("apply", "--cached", "--binary", data=result, env=env)
  require(git("write-tree", env=env).decode().strip() == expected, "dependent replay tree changed")
  return result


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
  replacements = {}
  files = {}
  readme = blob("README.md").decode().splitlines(keepends=True)
  new_series = []
  with tempfile.TemporaryDirectory() as tmp:
    env = dict(os.environ, GIT_INDEX_FILE=tmp + "/index",
               GIT_AUTHOR_NAME="narupilot automation", GIT_AUTHOR_EMAIL="41898282+github-actions[bot]@users.noreply.github.com",
               GIT_COMMITTER_NAME="narupilot automation", GIT_COMMITTER_EMAIL="41898282+github-actions[bot]@users.noreply.github.com",
               GIT_AUTHOR_DATE="2000-01-01T00:00:00Z", GIT_COMMITTER_DATE="2000-01-01T00:00:00Z")
    upstream = git("rev-parse", "refs/remotes/origin/upstream").decode().strip()
    git("read-tree", upstream, env=env)
    seen = set()
    for ref in refs:
      id_, ver = ref.split("@")
      item = versions[(id_, ver)]
      require(ref not in seen and all(dep in seen for dep in item["depends_on"]), f"invalid dependency order: {ref}")
      seen.add(ref)
      patch_data = blob(prefix + item["file"])
      require(digest(patch_data) == item["sha256"], "patch checksum mismatch")
      deps = [replacements.get(dep, dep) for dep in item["depends_on"]]
      changed = id_ == ID or deps != item["depends_on"]
      if id_ == ID:
        target = new
      elif changed:
        require(id_ in DEPENDENTS, f"unreviewed dependent: {id_}")
        if id_ == "hyundai-cruise-engagement":
          require(len(deps) == 1 and deps[0].startswith("speed-source-selection@"),
                  "cruise dependency must be speed-source-selection only")
        require(re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", ver), "invalid dependent version")
        target = ver.rsplit(".", 1)[0] + "." + str(int(ver.rsplit(".", 1)[1]) + 1)
        require((id_, target) not in versions, "dependent version already exists")
      else:
        target = ver
      prior_tree = git("write-tree", env=env).decode().strip()
      if id_ == ID:
        git("apply", "--cached", "--binary", "--exclude=opendbc_repo", data=patch_data, env=env)
        git("update-index", "--cacheinfo", f"160000,{m['commit']},opendbc_repo", env=env)
      else:
        git("apply", "--cached", "--binary", data=patch_data, env=env)
      new_series.append((ref, f"{id_}@{target}"))
      if not changed:
        continue
      replacements[ref] = f"{id_}@{target}"
      prior = git("commit-tree", prior_tree, "-p", upstream, data=b"Replayed development patches\n", env=env).decode().strip()
      tree = git("write-tree", env=env).decode().strip()
      detail = (f"opendbc dev release: {m['tag']}\nopendbc commit: {m['commit']}\n" if id_ == ID
                else f"Dependency refresh of {ref}; original source: {item['source_commit']}\n")
      message = f"narupilot {id_}@{target}\n\n{detail}"
      commit = git("commit-tree", tree, "-p", prior, data=message.encode(), env=env).decode().strip()
      patch = git("format-patch", "-1", "--binary", "--full-index", "--no-signature", "--stdout", commit, env=env)
      if id_ != ID:
        patch = dependency_mail(patch, patch_data, prior_tree, tree, env)
      rel = f"versions/{id_}/{target}.patch"
      entries[id_]["versions"].append(dict(version=target, file=rel, sha256=digest(patch), source_commit=commit,
                                           depends_on=deps, approval={"status": "experimental"}))
      files[prefix + rel] = patch
      docname = f"docs/patches/{id_}.md"
      doc = blob(docname).decode()
      note = (f"opendbc 개발 릴리스 `{m['tag']}`로 고정합니다." if id_ == ID
              else f"제품 변경 없이 `{ref}`의 의존 버전을 갱신합니다.")
      doc += (f"\n<a id=\"version-{target.replace('.', '-')}\"></a>\n## 버전 {target}\n\n"
              f"### 변경 사항\n\n{note}\n\n### 의존성\n\n" +
              (", ".join(f"`{x}`" for x in deps) or "없음") +
              f"\n\n### 안전 영향\n\n별도 안전 검토와 실기기 검증이 필요합니다.\n\n"
              f"### 검증 결과\n\n제품 및 실기기 검증은 미수행입니다.\n\n"
              f"### 실제 패치 파일\n\n- [`{target}.patch`](../../narupilot/patches/{rel})\n"
              f"- SHA-256 `{digest(patch)}`\n- 원본 커밋 `{commit}`\n")
      files[docname] = doc.encode()
      rows = [i for i, line in enumerate(readme) if line.startswith(f"| `{id_}` |")]
      require(len(rows) == 1, f"README row missing: {id_}")
      i = rows[0]
      old_link = f"[{ver}](docs/patches/{id_}.md#version-{ver.replace('.', '-')})"
      new_link = f"[{target}](docs/patches/{id_}.md#version-{target.replace('.', '-')})"
      require(readme[i].endswith(f" | {old_link} |\n"), f"unexpected README row: {id_}")
      readme[i] = readme[i].removesuffix(f"{old_link} |\n") + f"{new_link} |\n"
    basis = proposal_base(upstream, env)
  for before, after in new_series:
    if before != after:
      lines = series.splitlines(keepends=True)
      require(sum(line.strip() == before for line in lines) == 1, "ambiguous series entry")
      series = "".join(line.replace(before, after, 1) if line.strip() == before else line for line in lines)
  files.update({"README.md": "".join(readme).encode(),
                "narupilot/patches/catalog.json": (json.dumps(catalog, ensure_ascii=False, indent=2) + "\n").encode(),
                "narupilot/patches/dev.series": series.encode()})
  out.mkdir(parents=True, exist_ok=True)
  for name, content in files.items():
    p = out / name
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_bytes(content)
  (out / "basis").write_text(basis + "\n")
  (out / "pin").write_text(m["commit"] + "\n")
  (out / "paths.json").write_bytes(canonical(sorted(files)))
  return new


def fingerprint(directory):
  files = sorted(p for p in directory.rglob("*") if p.is_file())
  return digest(canonical({str(p.relative_to(directory)): digest(p.read_bytes()) for p in files}))


def validated_paths(directory):
  paths = json.loads((directory / "paths.json").read_bytes())
  require(isinstance(paths, list) and paths == sorted(set(paths)), "invalid proposal path list")
  fixed = {"README.md", "narupilot/patches/catalog.json", "narupilot/patches/dev.series"}
  require(fixed <= set(paths), "missing required proposal paths")
  patch_ids = set()
  doc_ids = set()
  allowed = DEPENDENTS | {ID}
  for path in paths:
    if path in fixed:
      continue
    patch = re.fullmatch(r"narupilot/patches/versions/([a-z0-9-]+)/([0-9]+\.[0-9]+\.[0-9]+)\.patch", path)
    doc = re.fullmatch(r"docs/patches/([a-z0-9-]+)\.md", path)
    require(patch or doc, f"unexpected proposal path: {path}")
    id_ = (patch or doc)[1]
    require(id_ in allowed, f"unreviewed proposal path: {path}")
    ids = patch_ids if patch else doc_ids
    require(id_ not in ids, f"duplicate proposal path: {path}")
    ids.add(id_)
  require(ID in patch_ids and patch_ids == doc_ids, "inconsistent proposal paths")
  return paths


def main():
  parser = argparse.ArgumentParser()
  mode = parser.add_mutually_exclusive_group(required=True)
  mode.add_argument("--output", type=Path)
  mode.add_argument("--validate-paths", type=Path)
  args = parser.parse_args()
  if args.validate_paths:
    print("\n".join(validated_paths(args.validate_paths)))
    return
  require(not args.output.exists() or not any(args.output.iterdir()), "output must be empty")
  version = prepare(args.output)
  if "GITHUB_OUTPUT" in os.environ:
    with open(os.environ["GITHUB_OUTPUT"], "a") as f:
      f.write(f"version={version or ''}\nfingerprint={fingerprint(args.output)}\n")


if __name__ == "__main__":
  main()
