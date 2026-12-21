"""공개 플랫폼 목록과 속도 학습 자료의 식별자 대조. CAN 신호 검증은 수행하지 않는다."""
import argparse
import ast
import hashlib
import json
import re
import subprocess
from pathlib import Path


def load(path):
  return json.loads(Path(path).read_text())


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def local_enums(root):
  result = {}
  for file in sorted((Path(root) / "opendbc/car").glob("*/values.py")):
    tree = ast.parse(file.read_text())
    for cls in tree.body:
      if isinstance(cls, ast.ClassDef) and cls.name == "CAR":
        for statement in cls.body:
          targets = statement.targets if isinstance(statement, ast.Assign) else []
          for target in targets:
            if isinstance(target, ast.Name) and target.id.isupper():
              result.setdefault(target.id, []).append(file.parent.name)
  return result


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  for arg in ("database", "opendbc", "profiles", "priors", "sources", "car-list", "output"):
    parser.add_argument("--" + arg, required=True, type=Path)
  args = parser.parse_args()
  database = load(args.database)
  profiles = load(args.profiles)["signals"]
  priors = load(args.priors)["platforms"]
  sources = load(args.sources)["sources"]
  local = local_enums(args.opendbc)
  profile_map = {}
  for name, profile in profiles.items():
    for platform in profile["platforms"]:
      profile_map.setdefault(platform, []).append(name)
  public = {}
  for source, record in sources.items():
    index = {}
    for brand, file in record["files"].items():
      for name in file.get("names", []):
        index.setdefault(name, []).append(brand)
    public[source] = index

  # 표시명과 연식의 정규화 일치는 검토 후보일 뿐이다.
  def normalize(value):
    return re.sub(r"[^A-Z0-9]", "", value.upper())
  candidates = {}
  for name, card in load(args.car_list).items():
    for year in card.get("year", []):
      labels = (name, f'{card.get("make", "")} {card.get("model", "")} {year}')
      for label in labels:
        candidates.setdefault(normalize(label), set()).add(card["platform"])

  rows: list[dict] = []
  for platform, segments in sorted(database.items()):
    if not isinstance(segments, list) or not all(isinstance(s, str) and len(s.split("/")) >= 3 for s in segments):
      raise ValueError("잘못된 세그먼트 형식: " + platform)
    if len(segments) != len(set(segments)):
      raise ValueError("중복 세그먼트: " + platform)
    if platform in priors and platform in profile_map:
      status = "사전값 및 프로필 선언"
    elif platform in profile_map:
      status = "프로필 선언"
    elif platform in priors:
      status = "사전값 선언"
    elif platform in local:
      status = "로컬 식별자 일치"
    else:
      status = "로컬 식별자 불일치"
    brands = set(local.get(platform, []))
    if not segments:
      signal = "원본 데이터 부족"
    elif platform in profile_map:
      signal = "기존 신호 프로필"
    elif brands & {"honda", "volkswagen", "hyundai", "rivian"} or platform == "RIVIAN_R1_GEN1":
      signal = "기존 제조사 디코더 후보, 차량별 검증 필요"
    elif "toyota" in brands:
      signal = "고정 배율 1.015, 원신호 미확인"
    else:
      signal = "계기판 원신호 미확인"
    rows.append({
      "signal": signal,
      "platform": platform, "segments": len(segments),
      "devices": len({s.split("/")[0] for s in segments}),
      "routes": len({"/".join(s.split("/")[:2]) for s in segments}),
      "local_brands": local.get(platform, []),
      "name_year_candidates": sorted(candidates.get(normalize(platform), set())) if platform not in local else [],
      "public_brands": {source: index.get(platform, []) for source, index in public.items()},
      "profiles": sorted(profile_map.get(platform, [])),
      "prior_count": len(priors.get(platform, [])), "status": status,
    })
  counts = {}
  for row in rows:
    counts[row["status"]] = counts.get(row["status"], 0) + 1
  summary = {
    "platforms": len(rows), "segments": sum(r["segments"] for r in rows),
    "local_exact": sum(bool(r["local_brands"]) for r in rows),
    "profiles_total": len(profile_map), "profiles_in_manifest": len(set(profile_map) & set(database)),
    "priors_total": len(priors), "priors_in_manifest": len(set(priors) & set(database)),
    "profile_outside_manifest": sorted(set(profile_map) - set(database)),
    "prior_outside_manifest": sorted(set(priors) - set(database)),
    "public_exact": {source: sum(bool(r["public_brands"][source]) for r in rows) for source in public},
    "unavailable_files": {source: [b for b, f in rec["files"].items() if "error" in f]
                          for source, rec in sources.items()},
    "status_counts": counts,
    "unmatched_with_name_year_candidates": sum(bool(r["name_year_candidates"]) for r in rows),
  }
  enum_digest = hashlib.sha256()
  for file in sorted((args.opendbc / "opendbc/car").glob("*/values.py")):
    enum_digest.update(str(file.relative_to(args.opendbc)).encode() + b"\0" + file.read_bytes() + b"\0")
  revision = subprocess.run(["git", "-C", str(args.opendbc), "rev-parse", "HEAD"], capture_output=True, text=True)
  result = {"local_enum_sha256": enum_digest.hexdigest(),
            "local_git_head": revision.stdout.strip() if revision.returncode == 0 else None,
            "schema": 1, "scope": "문자열 식별자 대조만 수행, 신호·실차 검증 아님",
            "input_sha256": {name: sha256(getattr(args, name)) for name in ("database", "profiles", "priors", "sources", "car_list")},
            "source_refs": {s: {"repo": r["repo"], "ref": r["ref"]} for s, r in sources.items()},
            "summary": summary, "rows": rows}
  args.output.mkdir(parents=True, exist_ok=True)
  (args.output / "audit.json").write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n")
  lines = ["# 플랫폼 식별자 감사", "", "문자열 일치와 자료 선언을 집계한다. 신호 정확도나 실차 적격성을 판정하지 않는다.",
           "", "## 집계", "", "~~~json", json.dumps(summary, ensure_ascii=False, indent=2), "~~~", "",
           "## 플랫폼별 근거", "", "| 플랫폼 | 세그먼트 | 장치 | 경로 | 로컬 | 이름·연식 후보 | 공개 식별자 일치 | 프로필 | 사전값 수 | 분류 | 신호 |",
           "| --- | ---: | ---: | ---: | --- | --- | --- | ---: | --- | --- |"]
  for r in rows:
    links = []
    for source, brands in r["public_brands"].items():
      record = sources[source]
      for brand in brands:
        path = record["files"][brand]["path"]
        links.append(f'[{source}](https://github.com/{record["repo"]}/blob/{record["ref"]}/{path})')
    sources_present = ", ".join(links) or "—"
    lines.append(f'| {r["platform"]} | {r["segments"]} | {r["devices"]} | {r["routes"]} | ' +
                 f'{", ".join(r["local_brands"]) or "—"} | {", ".join(r["name_year_candidates"]) or "—"} | {sources_present} | ' +
                 f'{", ".join(r["profiles"]) or "—"} | {r["prior_count"]} | {r["status"]} | {r["signal"]} |')
  lines.extend(["", "## 공개 소스", "",
                "- [commaCarSegments 데이터 설명](https://huggingface.co/datasets/commaai/commaCarSegments)",
                "- [플랫폼 목록 원본](https://huggingface.co/datasets/commaai/commaCarSegments/blob/main/database.json)",
                "- [sunnypilot 차량 목록](https://github.com/sunnypilot/opendbc/blob/1ed5c2331c72d832ad39affeb09ad2eb684f75f6/opendbc/sunnypilot/car/car_list.json)"])
  for source, record in sources.items():
    lines.append(f'- {source} [{record["repo"]}@{record["ref"][:12]}](https://github.com/{record["repo"]}/tree/{record["ref"]})')
  lines.extend(["", "파일별 경로, Git blob SHA 및 식별자 목록은 sources.json에 기록되어 있다.",
                "원본 데이터와 프로필 파일의 SHA-256은 audit.json에 기록되어 있다.",
                "이름·연식 후보는 로컬 car_list.json의 이름과 연식을 영숫자로 정규화한 결과다. 동일 플랫폼을 입증하지 않으며 자동 합치지 않는다.",
                "자료가 없는 항목도 전체 모집단에 포함한다.",
                "프로필과 사전값 선언은 신호 검증을 의미하지 않는다. 별도의 신호 및 시간 정렬 검증이 필요하다.", ""])
  (args.output / "report.md").write_text("\n".join(lines))
  print(json.dumps(summary, ensure_ascii=False, indent=2))


if __name__ == "__main__":
  main()
