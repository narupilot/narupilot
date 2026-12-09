# 패치 개발 절차

이 문서는 sunnypilot 소스에 narupilot 자체 변경을 패치로 만들고 개발 채널에 제출하는 절차입니다. 저장소 구조, 채널 불변조건, staging 수용 및 배포 정책은 [업스트림 정책](upstream-policy.md)을 따릅니다. 관리자 운영과 장애 대응은 [운영 안내](operations.md)를 봅니다.

## 기준과 작업 방식

제품 변경은 `narupilot/patches/versions/<패치-id>/<버전>.patch`에만 기록합니다. 적용된 제품 트리를 직접 수정한 결과만 제출하지 않습니다. 패치는 `git format-patch` 형식이어야 하며 파일 내용 SHA-256과 원본 커밋 SHA를 카탈로그에 고정합니다.

운영 문서와 제품 패치의 소유권을 혼합하지 않습니다. `AGENTS.md`, `README.md`, `docs/upstream-policy.md`, `docs/patch-development.md`, `docs/operations.md`는 dev/main 운영 브랜치가 소유하고 `operational-files.txt`에 정확히 등록합니다. 과거 불변 패치에 든 문서 seed는 고정된 legacy 예외로만 재생되며, 채널 후보 생성 단계가 각 대상 브랜치의 문서를 덮어씁니다. 신규 제품 패치는 이 경로를 변경할 수 없습니다. 패치 파일과 승인 기록은 수정하지 않습니다.

- `upstream`은 마지막으로 받아들인 staging 배포의 sunnypilot 원본 커밋입니다. 개발 기준선으로 사용합니다.
- `dev.series`는 개발 채널에 적용할 패치 버전과 순서를 고정합니다.
- `stable.series`는 명시적으로 승인된 버전과 순서를 고정합니다. 개발자는 안정 승인을 직접 기록하거나 `stable.series`를 수정하지 않습니다.
- 패치 버전은 불변입니다. 내용을 바꾸거나 상류 충돌을 해결한 변경은 새 버전으로 만듭니다.

## 개발 환경

저장소 전체 이력이 필요합니다. shallow clone을 만들거나 `upstream`, `dev`, `main`을 강제 갱신하지 않습니다.

```sh
export GIT_LFS_SKIP_SMUDGE=1 GIT_LFS_SKIP_PUSH=1
git clone https://github.com/narupilot/narupilot.git
cd narupilot
git fetch origin --prune
git switch --track origin/dev
git submodule update --init --recursive
export UV_CACHE_DIR="${UV_CACHE_DIR:-${TMPDIR:-/tmp}/narupilot-uv-cache}"
uv sync --locked --extra testing --extra tools --python "$(command -v python3.12)"
git config user.name "Your Name"
git config user.email "your-verified-github-email"
```

Python은 `pyproject.toml`이 요구하는 3.12 버전을 사용합니다. LFS smudge와 push를 기본 차단하고, 테스트가 실제 LFS 객체를 요구할 때만 `git lfs pull --include='<필요한 경로>'`로 해당 자산을 읽습니다. `git lfs push`, LFS 동기화 또는 Hugging Face 업로드 명령을 실행하지 않습니다. 일부 Linux 전용 검사와 ARM64/AGNOS 빌드는 macOS에서 실행되지 않으므로 해당 게이트는 GitHub Actions에서 확인합니다.

## 작업 브랜치와 제품 트리 준비

PR 기준 브랜치는 `dev`입니다. 제품 패치 작성용 임시 worktree는 수용된 `origin/upstream` 기준에서 만들고, 현재 개발 패치 전체를 순서대로 재생합니다. 아래 예시의 브랜치 이름, 상위 디렉터리, `PATCH_ID`와 `VERSION`을 작업에 맞게 바꾸세요.

```sh
git fetch origin --prune
git switch -c codex/PATCH_ID-topic origin/dev
BASE=$(git rev-parse origin/upstream)
PRODUCT_TREE="$(mktemp -d "${TMPDIR:-/tmp}/narupilot-product.XXXXXX")"
git worktree add --detach "$PRODUCT_TREE" "$BASE"
```

새 패치 ID는 기존 dev 패치 전체 뒤에서 작업합니다. 기존 패치 ID의 버전을 올릴 때는 기존 버전이 적용되기 전의 트리에서 새 버전의 전체 결과를 만듭니다. 아래 `PATCH_ID`는 새 ID를 지정하거나, 버전 갱신이면 갱신할 ID를 지정합니다.

```sh
.venv/bin/python - "$PWD" "$PRODUCT_TREE" <<'PY'
import json
import subprocess
import sys
from pathlib import Path

repo, tree = map(Path, sys.argv[1:3])
root = repo / "narupilot/patches"
target_id = "PATCH_ID"
catalog = json.loads((root / "catalog.json").read_text(encoding="utf-8"))
versions = {
    (item["id"], version["version"]): version["file"]
    for item in catalog["patches"]
    for version in item["versions"]
}
for line in (root / "dev.series").read_text(encoding="utf-8").splitlines():
    ref = line.strip()
    if not ref or ref.startswith("#"):
        continue
    if ref.split("@", 1)[0] == target_id:
        break
    patch = root / versions[tuple(ref.split("@", 1))]
    subprocess.run(["git", "-C", str(tree), "am", "--3way", str(patch)], check=True)
PY

.venv/bin/python scripts/narupilot/patch_stack.py sanitize --root "$PRODUCT_TREE"
```

이제 제품 코드 변경을 `$PRODUCT_TREE` 안에서 구현합니다. 기존 패치를 수정하지 말고, 제품 코드와 필요한 테스트를 함께 변경합니다. 변경을 하나의 설명 가능한 커밋으로 만들고 패치 파일로 내보냅니다.

```sh
git -C "$PRODUCT_TREE" switch -c codex/PATCH_ID-product-change
# $PRODUCT_TREE 아래 제품 코드와 테스트를 편집
git -C "$PRODUCT_TREE" add <변경한-제품-파일> <변경한-테스트-파일>
git -C "$PRODUCT_TREE" commit -m "설명하는 짧은 제목"
PATCH_SOURCE_COMMIT=$(git -C "$PRODUCT_TREE" rev-parse HEAD)
```

PR 작업 디렉터리에서 새 패치 파일을 만든 뒤 해시를 계산합니다.

```sh
PATCH_ID=example-feature
VERSION=1.0.0
PATCH_FILE="narupilot/patches/versions/$PATCH_ID/$VERSION.patch"
mkdir -p "$(dirname "$PATCH_FILE")"
git -C "$PRODUCT_TREE" format-patch -1 --binary --full-index --no-signature --stdout HEAD > "$PATCH_FILE"
PATCH_SHA256=$(.venv/bin/python -c 'import hashlib,sys;print(hashlib.sha256(open(sys.argv[1],"rb").read()).hexdigest())' "$PATCH_FILE")
printf 'source_commit=%s\nsha256=%s\n' "$PATCH_SOURCE_COMMIT" "$PATCH_SHA256"
```

패치 파일을 만든 다음 카탈로그와 `dev.series`를 새 버전 선택으로 갱신합니다. 그 전체 series를 새 기준선에서 다시 재생해 결과를 만들고, `origin/dev`의 제품 트리와 그 재생 결과 사이의 차이를 PR branch에 반영합니다. 이 방식은 후속 패치도 포함하고 버전 갱신 때 제거된 이전 동작도 정확히 반영합니다.

```sh
git add "$PATCH_FILE" narupilot/patches/catalog.json narupilot/patches/dev.series
PRODUCT_CANDIDATE="$(mktemp -d "${TMPDIR:-/tmp}/narupilot-candidate.XXXXXX")"
git worktree add --detach "$PRODUCT_CANDIDATE" "$BASE"
.venv/bin/python - "$PWD" "$PRODUCT_CANDIDATE" <<'PY'
import json
import subprocess
import sys
from pathlib import Path

repo, candidate = map(Path, sys.argv[1:3])
root = repo / "narupilot/patches"
catalog = json.loads((root / "catalog.json").read_text(encoding="utf-8"))
versions = {
    (item["id"], version["version"]): version["file"]
    for item in catalog["patches"]
    for version in item["versions"]
}
for line in (root / "dev.series").read_text(encoding="utf-8").splitlines():
    ref = line.strip()
    if not ref or ref.startswith("#"):
        continue
    patch = root / versions[tuple(ref.split("@", 1))]
    subprocess.run(["git", "-C", str(candidate), "am", "--3way", str(patch)], check=True)
PY
.venv/bin/python scripts/narupilot/patch_stack.py sanitize --root "$PRODUCT_CANDIDATE"
CANDIDATE_SHA=$(git -C "$PRODUCT_CANDIDATE" rev-parse HEAD)
git diff --binary origin/dev "$CANDIDATE_SHA" -- . \
  ':(exclude)narupilot/patches/**' \
  ':(exclude)narupilot/deployment/device-eligibility.json' \
  ':(exclude)narupilot/deployment/staging-baseline.json' \
  ':(exclude)AGENTS.md' ':(exclude)README.md' \
  ':(exclude)docs/upstream-policy.md' \
  ':(exclude)docs/patch-development.md' \
  ':(exclude)docs/operations.md' \
  ':(exclude)scripts/narupilot/**' ':(exclude)tests/narupilot/**' \
  ':(exclude).github/workflows/narupilot-*.yml' \
  ':(exclude).github/workflows/narupilot-*.yaml' \
  ':(exclude).github/workflows/inherited-disabled/**' \
  ':(exclude).github/pull_request_template.md' \
  | git apply --3way
git worktree remove "$PRODUCT_CANDIDATE"
```

`git apply` 충돌은 강제로 해결하지 말고 패치 순서/의존성을 검토합니다. `operational-files.txt`에 나열된 자체 운영 문서는 upstream 제품 트리 비교 대상이 아닙니다. 이 synchronization 단계가 끝난 뒤 패치 파일, catalog/series, 운영 문서와 테스트를 PR branch에 커밋합니다.

기존 패치를 갱신할 때는 해당 ID에 아직 없는 버전을 사용하고 새 파일을 추가합니다. 기존 `.patch` 파일의 바이트, 해시, 버전 기록은 바꾸지 않습니다. 새 버전은 시리즈에서 이전 버전을 대체하며 그 자리에서 적용 가능한 전체 결과여야 합니다. 그 뒤 series 순서의 모든 후속 패치를 재생하고, 충돌 시 해당 패치도 별도 새 버전으로 조정합니다. `depends_on`은 다른 패치 ID의 선행 버전만 가리킵니다. 같은 ID의 이전 버전을 의존성으로 등록하거나 한 series에 두 버전을 넣지 않습니다.

## 카탈로그와 시리즈 등록

`narupilot/patches/catalog.json`에 패치 항목과 버전 항목을 추가합니다. 기존 ID를 갱신하는 경우 기존 버전 객체를 보존하고 버전 객체를 하나 더 추가합니다. 버전 항목은 다음 필드를 사용합니다.

```json
{
  "version": "1.0.0",
  "file": "versions/example-feature/1.0.0.patch",
  "sha256": "<PATCH_SHA256>",
  "source_commit": "<PATCH_SOURCE_COMMIT>",
  "depends_on": [],
  "approval": { "status": "experimental" }
}
```

새 개발 패치 상태는 `experimental` 또는 `pending`으로 둡니다. `approved`는 관리자가 안정 편입을 승인할 때만 사용합니다. 의존성은 반드시 해당 채널 시리즈에서 먼저 선택되어야 하며, stable에서는 모든 의존 버전도 stable 승인 상태여야 합니다.

정확한 참조 `example-feature@1.0.0`를 `dev.series`에 의존성 순서대로 추가합니다. 동일 ID의 두 버전을 한 시리즈에 함께 넣지 않습니다. 개발 중인 패치나 버전은 `stable.series`에 넣지 않습니다. 필요할 때만 `narupilot/patches/operational-files.txt`에 운영 파일 경로를 등록합니다. 제품 패치가 운영 설정·워크플로 경로를 건드리려면 운영 정책과 유지 관리 경계를 먼저 확인합니다.

## 로컬 검증

먼저 카탈로그, 해시, 승인 상태, 의존성, 파일 형식과 시리즈 선택을 검사합니다.

```sh
.venv/bin/python scripts/narupilot/patch_stack.py list --channel dev
.venv/bin/python scripts/narupilot/patch_stack.py list --channel stable
.venv/bin/python -m unittest discover -s tests/narupilot -v
```

`list`가 실패하면 오류가 가리키는 파일 또는 metadata를 고친 뒤 다시 실행합니다. `stable` 목록은 승인된 버전이 바뀌지 않았는지 확인하기 위해 실행합니다.

완성한 개발 시리즈 전체를 `origin/upstream`에서 새 임시 worktree로 재생하고 예상 tree를 PR branch에 반영한 뒤, 정확한 PR HEAD를 자동 비교합니다. `BASE`는 `origin/upstream` SHA입니다. 버전 갱신이나 후속 패치가 있는 경우 전체 series 재생이 성공해야 하며, 기존 패치 트리와 다른 파일은 이 단계에서 모두 반영되어야 합니다.

```sh
.venv/bin/python scripts/narupilot/patch_stack.py verify \
  --channel dev --base "$BASE" --expected HEAD
```

운영 파일 및 검토된 상속 workflow는 제품 트리 비교에서 정책에 따라 처리됩니다. 검증기가 운영 파일 경로에 대한 패치 변경이나 등록되지 않은 workflow를 거부하면 이를 제품 패치로 우회하지 말고 유지 관리자에게 문의합니다.

PR의 dev Linux CI가 `narupilot-dev-ci.yml`에 선언된 lint, Linux build, 통합·안전 회귀 및 fixture 검증을 정확한 PR head SHA에서 실행합니다. 로컬 환경에서 실행할 수 없는 Linux 전용 명령을 성공했다고 표시하지 않습니다. 주행·안전 동작 변경은 검토된 차량/안전 회귀와 필요한 벤치·차량 검증을 별도로 마련합니다. 일반 CI 성공만으로 실기기 적격성을 주장하지 않습니다.

## PR 제출과 자동 검증 확인

패치, 카탈로그, `dev.series`, 해당 테스트와 필요한 개발 문서를 커밋해 `dev` 대상 PR을 엽니다. `main`을 대상으로 개발 PR을 만들거나 `dev` 전체를 main에 병합하지 않습니다.

```sh
PATCH_FILE="narupilot/patches/versions/PATCH_ID/VERSION.patch"
git status --short
# 깨끗한 PR worktree에서 검토한 변경만 포함되는지 확인한 뒤 실행합니다.
git add -A
git diff --cached --check
git diff --cached --stat
git commit -m "patch: add PATCH_ID@VERSION"
```

```sh
BRANCH=$(git branch --show-current)
git push --set-upstream origin "$BRANCH"
```

GitHub에서 draft PR의 base를 `dev`로 선택합니다. PR 본문에는 패치 ID·버전·SHA-256, 변경 요약, 의존성, 제품 기준선 SHA, 실제 로컬 테스트 결과, 안전 영향과 추가 검증 계획을 적습니다. PR의 정확한 head SHA에서 필수 Linux CI가 성공했는지 확인합니다. 채널 빌드는 staging intake 또는 승인된 baseline rebuild 이후 수행되므로 PR CI만으로 ARM64/AGNOS 채널 산출물 검증을 완료했다고 보지 않습니다. 실행이 없거나 실패·취소된 검증은 통과로 간주하지 않습니다. 실패 상세와 충돌한 upstream 경로를 기록하고 수정 버전을 새 버전으로 제출합니다.

## Stable 편입 요청

개발 PR 병합은 stable 승인이 아닙니다. 개발자는 stable 목록이나 승인 필드를 직접 바꾸지 않습니다. dev 검증이 완료된 뒤 관리자에게 다음 내용을 전달해 정확한 버전의 stable 편입을 요청합니다.

- 패치 ID, 버전, 불변 `.patch` 파일의 SHA-256
- 성공한 PR 및 CI/채널 검증 링크와 정확한 커밋 SHA
- 해당 버전의 의존성 목록과 stable에 이미 승인된 의존성 버전
- 안전·차량 영향, 미수행된 실기기/벤치 검증

관리자는 검토 후 별도 승인 경로에서 카탈로그의 해당 버전을 승인하고 `stable.series`에 정확히 그 버전을 추가합니다. 승인된 패치 바이트는 이후에도 변경하지 않습니다. 변경이 필요해지면 새 버전을 개발하고 새 승인을 요청합니다.

## 충돌, 실패, 제거 및 복구

- 새 upstream에서 patch 적용 충돌이 나면 충돌 로그와 원본 SHA를 수집합니다. 패치 원본을 수정하지 않습니다. 변경된 새 패치 버전을 만들고 dev에서 다시 검증합니다. stable 충돌은 stable 자동 게시를 차단하며 관리자에게 보고합니다.
- 해시 불일치는 파일이 버전 발행 뒤 변경되었음을 뜻합니다. 원래 바이트를 복구하거나 새 버전 파일을 만듭니다. 기존 버전의 해시를 새 파일 내용에 맞춰 덮어쓰지 않습니다.
- 의존성 오류는 참조가 누락되었거나 적용 순서가 잘못된 경우입니다. `dev.series` 순서를 고치고, 의존 버전이 stable에 승인되지 않았다면 stable로 요청하지 않습니다.
- 실패한 테스트는 원인을 해결한 뒤 전체 관련 검사를 다시 실행합니다. 수용된 upstream 충돌을 조용히 건너뛰거나 검증을 생략하지 않습니다.
- dev에서 패치를 잠시 빼려면 `dev.series`에서 해당 버전 참조를 제거하거나 이전 버전 참조로 되돌립니다. 카탈로그의 이전 버전과 패치 파일은 보존합니다. 다른 패치가 이를 의존한다면 의존성을 먼저 해결합니다.
- stable에서 승인본을 되돌릴지는 관리자 판단입니다. 관리자는 `stable.series`를 이전의 승인된 정확한 버전으로 변경하는 별도 승인 변경을 검토합니다. 운영 ref나 마지막 정상 산출물을 수동으로 강제 갱신하지 않습니다.

작업 종료 뒤 임시 worktree를 제거합니다.

```sh
git worktree remove "$PRODUCT_TREE"
```
