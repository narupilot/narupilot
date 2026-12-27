# 패치 개발 절차

이 문서는 sunnypilot 소스에 narupilot 자체 변경을 패치로 만들고 개발 채널에 제출하는 절차입니다. 저장소 구조, 채널 불변조건, staging 수용 및 배포 정책은 [업스트림 정책](upstream-policy.md)을 따릅니다. 관리자 운영과 장애 대응은 [운영 안내](operations.md)를 봅니다.

## 기준과 작업 방식

제품 변경은 `narupilot/patches/versions/<패치-id>/<버전>.patch`에만 기록합니다. 적용된 제품 트리를 직접 수정한 결과만 제출하지 않습니다. 패치는 `git format-patch` 형식이어야 하며 파일 내용 SHA-256과 원본 커밋 SHA를 카탈로그에 고정합니다.

운영 문서와 제품 패치의 소유권을 혼합하지 않습니다. `AGENTS.md`, `README.md`, `docs/upstream-policy.md`, `docs/patch-development.md`, `docs/operations.md`는 dev-source/main-source 운영 브랜치가 소유하고 `operational-files.txt`에 정확히 등록합니다. 과거 불변 패치에 든 문서 seed는 고정된 legacy 예외로만 재생되며, 채널 후보 생성 단계가 각 대상 브랜치의 문서를 덮어씁니다. 신규 제품 패치는 이 경로를 변경할 수 없습니다. 패치 파일과 승인 기록은 수정하지 않습니다.

- `upstream`은 마지막으로 받아들인 staging 배포의 sunnypilot 원본 커밋입니다. 개발 기준선으로 사용합니다.
- `dev.series`는 개발 채널에 적용할 패치 버전과 순서를 고정합니다.
- `stable.series`는 명시적으로 승인된 버전과 순서를 고정합니다. 개발자는 안정 승인을 직접 기록하거나 `stable.series`를 수정하지 않습니다.
- 패치 버전은 불변입니다. 내용을 바꾸거나 상류 충돌을 해결한 변경은 새 버전으로 만듭니다.

패치 ID는 [업스트림 정책](upstream-policy.md)의 독립 기능 기준에 따라 선택합니다. ID를 새로 정하기 전에 기존 패치의 `docs/patches/<패치-id>.md` 기능 명세를 확인합니다.

## 개발 환경

저장소 전체 이력이 필요합니다. shallow clone을 만들거나 `upstream`, `dev-source`, `main-source`을 강제 갱신하지 않습니다.

```sh
export GIT_LFS_SKIP_SMUDGE=1 GIT_LFS_SKIP_PUSH=1
git clone https://github.com/narupilot/narupilot.git
cd narupilot
git fetch origin --prune
git switch --track origin/dev-source
git submodule update --init --recursive
export UV_CACHE_DIR="${UV_CACHE_DIR:-${TMPDIR:-/tmp}/narupilot-uv-cache}"
uv sync --locked --extra testing --extra tools --python "$(command -v python3.12)"
git config user.name "Your Name"
git config user.email "your-verified-github-email"
```

Python은 `pyproject.toml`이 요구하는 3.12 버전을 사용합니다. LFS smudge와 push를 기본 차단하고, 테스트가 실제 LFS 객체를 요구할 때만 `git lfs pull --include='<필요한 경로>'`로 해당 자산을 읽습니다. `git lfs push`, LFS 동기화 또는 Hugging Face 업로드 명령을 실행하지 않습니다. 일부 Linux 전용 검사와 ARM64/AGNOS 빌드는 macOS에서 실행되지 않으므로 해당 게이트는 GitHub Actions에서 확인합니다.

## 작업 브랜치와 제품 트리 준비

PR 기준 브랜치는 `dev-source`입니다. 동일 저장소의 ready-for-review PR은 dev-source Linux CI 통과 후 trusted main-source `workflow_run` 컨트롤러가 현재 검증된 head SHA를 확인해 일반 merge 기반 auto-merge에 등록합니다. 운영 문서 PR도 main-source 대상 필수 검증과 같은 컨트롤러 경로를 따르며, main-source 대상 stable 편입은 명시 지시가 기록된 경우에만 허용 maintainer 목록에 의해 등록됩니다. 실패한 검사, 오래된 SHA, fork PR은 등록되지 않습니다. dev-source CI, main-source 운영 검증, stable 승인, 자동 병합, staging intake·dry-run, channel publisher, release-resume 등 `.github/workflows/narupilot-*.yml` 신뢰 워크플로와 `scripts/narupilot/**`, `tests/narupilot/**`를 변경하는 PR은 자동 등록되지 않으며 독립 관리 검토가 필요합니다. 제품 패치 작성용 임시 worktree는 수용된 `origin/upstream` 기준에서 만들고, 현재 개발 패치 전체를 순서대로 재생합니다. 아래 예시의 브랜치 이름, 상위 디렉터리, `PATCH_ID`와 `VERSION`을 작업에 맞게 바꾸세요.

```sh
git fetch origin --prune
git switch -c codex/PATCH_ID-topic origin/dev-source
BASE=$(git rev-parse origin/upstream)
PRODUCT_TREE="$(mktemp -d "${TMPDIR:-/tmp}/narupilot-product.XXXXXX")"
git worktree add --detach "$PRODUCT_TREE" "$BASE"
```

새 ID 기능은 기존 dev 패치 전체 뒤에서 작업합니다. 기존 ID의 새 버전은 해당 ID의 이전 버전이 적용되기 전 트리에서 만듭니다.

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
    subprocess.run(["git", "-C", str(tree), "am", "--no-gpg-sign", str(patch)], check=True)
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
git -C "$PRODUCT_TREE" diff --check "$PATCH_SOURCE_COMMIT^" "$PATCH_SOURCE_COMMIT"
```

원본 커밋에서 공백 오류를 먼저 확인합니다. `format-patch`가 빈 문맥 줄에 넣는 공백도 패치의 일부이므로 아래 stage 검사에서는 생성한 패치 파일을 제외합니다. 패치 파일 자체는 해시와 정규 재생으로 확인하며 공백을 일괄 삭제하지 않습니다.

PR 작업 디렉터리에서 새 패치 파일을 만든 뒤 해시를 계산합니다.

```sh
PATCH_ID=example-feature
VERSION=1.0.0
[[ "$PATCH_ID" =~ ^[a-z0-9][a-z0-9._-]*$ && "$VERSION" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
PATCH_FILE="narupilot/patches/versions/$PATCH_ID/$VERSION.patch"
mkdir -p "$(dirname "$PATCH_FILE")"
git -C "$PRODUCT_TREE" format-patch -1 --binary --full-index --no-signature --stdout HEAD > "$PATCH_FILE"
PATCH_SHA256=$(.venv/bin/python -c 'import hashlib,sys;print(hashlib.sha256(open(sys.argv[1],"rb").read()).hexdigest())' "$PATCH_FILE")
printf 'source_commit=%s\nsha256=%s\n' "$PATCH_SOURCE_COMMIT" "$PATCH_SHA256"
```

패치 파일을 만든 다음 카탈로그와 `dev.series`를 새 버전 선택으로 갱신합니다. 그 전체 series를 새 기준선에서 다시 재생해 결과를 만들고, `origin/dev-source`의 제품 트리와 그 재생 결과 사이의 차이를 PR branch에 반영합니다. 이 방식은 후속 패치도 포함하고 버전 갱신 때 제거된 이전 동작도 정확히 반영합니다.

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
    subprocess.run(["git", "-C", str(candidate), "am", "--no-gpg-sign", str(patch)], check=True)
PY
.venv/bin/python scripts/narupilot/patch_stack.py sanitize --root "$PRODUCT_CANDIDATE"
CANDIDATE_SHA=$(git -C "$PRODUCT_CANDIDATE" rev-parse HEAD)
git diff --binary origin/dev-source "$CANDIDATE_SHA" -- . \
  ':(exclude)narupilot/patches/**' \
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

재생은 자동화와 동일하게 `git am --no-gpg-sign`을 사용합니다. `git am --3way`는 기준 트리에서 문맥 적용이 실패해도 로컬 blob을 이용해 병합할 수 있어 plain `git am`과 성공 조건이 다릅니다. 운영 검증은 plain `git am`의 결과를 비교하므로 `--3way`만 성공한 로컬 패치를 성공으로 간주하지 않습니다. 충돌하면 자동화와 동일한 방식으로 실패를 보존하고, upstream 기준선·패치 순서·의존성을 검토해 새 패치 버전을 만듭니다. `git apply` 충돌을 강제로 덮어쓰지 않습니다. `operational-files.txt`에 나열된 자체 운영 문서는 upstream 제품 트리 비교 대상이 아닙니다. 이 synchronization 단계가 끝난 뒤 패치 파일, catalog/series, 운영 문서와 테스트를 PR branch에 커밋합니다.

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

앞 단계의 `git apply --3way`는 임시 재생 worktree의 생성된 제품 트리 차이를 현재 `dev-source` 작업 브랜치에 반영합니다. 생성 결과는 `HEAD` 비교 대상이므로, 먼저 `git status --short`로 의도하지 않은 변경을 확인하고 생성된 제품 트리 변경과 패치 artifact/catalog/series를 같은 PR 브랜치에 커밋합니다. 그 뒤에만 `--expected HEAD` 검증을 실행합니다.

```sh
git status --short
# 출력된 의도된 제품 트리 경로와 패치 등록 파일만 선택해 stage합니다.
git add <생성된-제품-경로> <패치-artifact와-catalog-series-경로>
git diff --cached --check -- . ':(exclude,glob)narupilot/patches/versions/*/*.patch'
git commit -m "feat: integrate <PATCH_ID> patch tree"
```

완성한 개발 시리즈 전체를 `origin/upstream`에서 새 임시 worktree로 재생하고 예상 tree를 PR branch에 반영한 뒤, 정확한 PR HEAD를 자동 비교합니다. `BASE`는 `origin/upstream` SHA입니다. 버전 갱신이나 후속 패치가 있는 경우 전체 series 재생이 성공해야 하며, 기존 패치 트리와 다른 파일은 이 단계에서 모두 반영되어야 합니다.

```sh
.venv/bin/python scripts/narupilot/patch_stack.py verify \
  --channel dev --base "$BASE" --expected HEAD
```

운영 파일 및 검토된 상속 workflow는 제품 트리 비교에서 정책에 따라 처리됩니다. 검증기가 운영 파일 경로에 대한 패치 변경이나 등록되지 않은 workflow를 거부하면 이를 제품 패치로 우회하지 말고 유지 관리자에게 문의합니다.

PR의 dev-source Linux CI가 `narupilot-dev-ci.yml`에 선언된 lint, Linux build, 통합·안전 회귀 및 fixture 검증을 정확한 PR head SHA에서 실행합니다. 로컬 환경에서 실행할 수 없는 Linux 전용 명령을 성공했다고 표시하지 않습니다. 주행·안전 동작 변경 PR에는 차량·안전 회귀 결과와 아직 수행하지 않은 시험을 구분해 적습니다. Dev와 Stable의 요구사항은 [채널별 차량 검증 기준](upstream-policy.md#채널별-차량-검증-기준)을 따릅니다. 배포 provenance는 `device_validation_status: not_performed`를 기록합니다. 채널별 조건을 충족해 설치 ref가 갱신되더라도, 이는 comma four 실기기 설치·업데이트·롤백 시험 완료를 뜻하지 않습니다.

### 의존성 감사와 기능 제거 연습

현재 통합된 Dev 커밋을 감사할 때는 Dev Linux CI와 같은 공통 조상을 사용합니다. 시리즈와 등록 파일을 커밋한 뒤 깨끗한 작업 트리에서 실행합니다.

```sh
git fetch origin upstream dev-source main-source
BASE=$(git merge-base HEAD origin/upstream)
.venv/bin/python scripts/narupilot/patch_stack.py verify \
  --channel dev --base "$BASE" --expected HEAD --check-dependencies
```

검증기는 전체 재생과 제품 트리 비교를 먼저 끝냅니다. 이어 임시 저장소에서 각 패치와 그 패치가 요구하는 모든 선행 버전만 순서대로 재생합니다. 해당 패치와 이를 직·간접으로 요구하는 패치를 모두 뺀 나머지도 재생합니다. 각 조합에서 같은 패치가 수정한 경로와 변경 전후 파일 모드가 전체 재생과 일치해야 합니다. 서로 다른 기능에서 실행 비트를 바꿨다가 되돌리는 경우도 확인합니다. 운영 문서 이관 예외와 채널별 승인 검사는 그대로 적용합니다.

첫 실패에서 누락된 선행 버전인지, 주변 줄에 다른 기능이 우연히 끼어들었는지 확인합니다. 실제 선행 기능은 `depends_on`에 정확한 버전으로 명시합니다. 우연한 문맥 충돌은 새 버전에서 공통 문맥을 사용하도록 수정합니다. 같은 파일을 제공하는 두 버전 조합을 함께 선택하지 않습니다. 공통 모듈을 옮길 때는 공급 패치와 소비 패치를 함께 전환하고 이전 시리즈로도 복원 시험을 합니다.

독립 재생 성공은 해당 기능의 런타임 시험을 대신하지 않습니다. 공통 조상과 최신 `origin/upstream`이 다르면 이 결과는 현재 통합본에만 유효합니다. 최신 기준선은 별도 후보에서 동일한 시리즈 전체를 재생하고 검증합니다. 충돌한 패치를 건너뛰거나 기준선을 임의로 변경하지 않습니다.

## PR 제출과 자동 검증 확인

패치, 카탈로그, `dev.series`, 해당 테스트와 필요한 개발 문서를 커밋해 `dev-source` 대상 PR을 엽니다. `main-source`를 대상으로 개발 PR을 만들거나 `dev-source` 전체를 main-source에 병합하지 않습니다.

```sh
PATCH_FILE="narupilot/patches/versions/PATCH_ID/VERSION.patch"
git status --short
# 깨끗한 PR worktree에서 검토한 변경만 포함되는지 확인한 뒤 실행합니다.
git add -A
git diff --cached --check -- . ':(exclude,glob)narupilot/patches/versions/*/*.patch'
git diff --cached --stat
git commit -m "patch: add PATCH_ID@VERSION"
```

```sh
BRANCH=$(git branch --show-current)
git push --set-upstream origin "$BRANCH"
```

GitHub에서 draft PR의 base를 `dev-source`로 선택합니다. PR 본문에는 패치 ID·버전·SHA-256, 변경 요약, 의존성, 제품 기준선 SHA, 실제 로컬 테스트 결과, 안전 영향과 추가 검증 계획을 적습니다. PR의 정확한 head SHA에서 필수 Linux CI가 성공했는지 확인합니다. 채널 빌드는 staging intake 또는 승인된 baseline rebuild 이후 수행되므로 PR CI만으로 ARM64/AGNOS 채널 산출물 검증을 완료했다고 보지 않습니다. 실행이 없거나 실패·취소된 검증은 통과로 간주하지 않습니다. 실패 상세와 충돌한 upstream 경로를 기록하고 수정 버전을 새 버전으로 제출합니다.

## 패치 상세 명세와 README 목록

새 패치 ID를 등록하거나 기존 패치 ID에 새 버전을 추가할 때는 `docs/patches/<패치-id>.md`를 함께 갱신합니다. 명세에는 분류(제품 또는 내부 인프라·운영), 이름, 간략 설명, 개발 목적, 작동 원리, 변경 범위, 카탈로그에 등록된 각 버전의 변경 내용·의존성·안전 영향·검증 결과·실제 `.patch` 파일 링크를 기록합니다. 버전 선택과 승인 상태를 설명 문서에 독립적으로 복제하지 않습니다. `catalog.json`과 해당 채널 `series`가 선택 버전의 기준이며, README 표는 문서 메타데이터와 채널 선택을 연결한 검토용 목록입니다. 공개 릴리스 반영 여부는 GitHub Releases에서 따로 확인합니다.

문서 명세는 현재 브랜치 카탈로그의 모든 patch ID와 버전을 빠짐없이 포함해야 합니다. README는 main-source와 dev-source 카탈로그의 ID 합집합으로 행을 만들고, stable 열은 main-source의 `stable.series`, dev 열은 dev-source의 `dev.series`를 각각 읽습니다. 작업 브랜치에 상대 채널 전용 패치 명세가 없으면 해당 채널 브랜치의 상세 명세 링크를 사용합니다. 안정 승인, 채널 선택 및 실제 공개 릴리스는 서로 다른 상태이므로 문서에 합쳐 표시하지 않습니다.

새 패치 등록·버전 갱신 또는 stable 편입 PR에서는 상세 명세를 함께 작성하고 README 목록을 다시 생성합니다. README의 두 버전 열은 PR 대상 브랜치와 반대 채널의 실제 기준 브랜치에서 읽습니다. 원격 기준을 먼저 가져온 뒤 대상별 명령만 실행합니다. 목록을 커밋하기 전에는 현재 채널의 참조를 생략하여 작업 트리에서 읽고 상대 채널만 원격 참조로 고정합니다. 첫 표는 Stable 선택 순서 뒤에 Dev 전용 ID를 적용 순서로 붙입니다. 두 채널에서 모두 선택하지 않은 제품 ID는 이전 이력으로 접어 둡니다. 채널 변경 후 상대 브랜치에서도 병합된 참조를 가져와 새 목록을 생성하고 검증합니다.

```sh
git fetch origin main-source dev-source
# main-source 대상 PR에서 목록을 커밋하기 전에 실행
.venv/bin/python scripts/narupilot/patch_docs.py render --dev-ref origin/dev-source
.venv/bin/python scripts/narupilot/patch_docs.py validate --dev-ref origin/dev-source

# dev-source 대상 PR에서 목록을 커밋하기 전에 실행
.venv/bin/python scripts/narupilot/patch_docs.py render --stable-ref origin/main-source
.venv/bin/python scripts/narupilot/patch_docs.py validate --stable-ref origin/main-source

# 변경 파일을 커밋한 뒤 해당 PR의 명령만 사용합니다.
# main-source 대상 PR
NARUPILOT_STABLE_REF=HEAD NARUPILOT_DEV_REF=origin/dev-source .venv/bin/python -m unittest tests.narupilot.test_patch_docs -v
# dev-source 대상 PR
NARUPILOT_STABLE_REF=origin/main-source NARUPILOT_DEV_REF=HEAD .venv/bin/python -m unittest tests.narupilot.test_patch_docs -v
```

`render`는 stable은 `main-source/stable.series`, dev는 `dev-source/dev.series`에서 읽어 README 목록을 갱신합니다. 반대 채널 값은 같은 로컬 복사본에서 추정하지 않습니다. `validate`는 문서 누락, catalog/series/명세 버전 불일치, 실제 패치 바이트의 SHA-256, 로컬 링크, 분류 인덱스와 README 목록을 검사합니다. 문서 전용 변경은 문서·자동화 회귀 검증만 실행하고 제품 빌드·채널 재게시를 촉발하지 않습니다. `docs/patches/**`는 main-source와 dev-source 양쪽의 운영 문서 소유 경로에 등록해 제품 패치로 재생하지 않습니다. 승인된 패치 바이트와 해시는 수정하지 않습니다.

## Stable 승인 PR

개발 PR 병합과 dev 채널 검증은 stable 승인이 아닙니다. 패치 개발자는 stable 승인 메타데이터나 `stable.series`를 dev-source PR에서 직접 변경하지 않습니다. 관리자는 main-source 대상 PR로 정확히 검증된 버전을 선택하며, 읽기 전용 승인 검증이 현재 dev-source에서 확인한 패치 바이트·SHA-256·의존성과 일치하는지 확인합니다. 일반적인 편입 절차는 다음과 같습니다.

1. `dev-source`에서 패치 ID·버전의 불변 artifact, catalog 항목, `dev.series` 선택, 의존성 및 해당 검증의 정확한 PR/CI URL과 head SHA를 확인합니다. dev 선택이 바뀌면 해당 변경이 `dev-source`에 반영된 뒤 현재 dev-source SHA의 push 검증을 성공시킵니다. Stable approval은 GitHub Actions workflow ID `445609327`의 `event=push`, `head_branch=dev-source` 성공 run과 그 run SHA가 현재 `origin/dev-source`와 정확히 일치하는지 확인합니다. PR CI나 과거의 다른 dev SHA만으로는 대체하지 않습니다.
2. `main-source`에서 stable 승인용 작업 브랜치를 만들고, 새 버전이면 dev-source의 해당 `.patch`와 catalog 버전 항목을 복사합니다. 기존 버전 artifact나 metadata를 고쳐 쓰지 않습니다.
3. catalog의 해당 버전에 관리자의 `approval` metadata를 기록하고 `stable.series`에서 의도한 정확한 버전만 선택합니다. PR에는 검토자, 근거, dev CI 출처, patch SHA-256, 의존성 및 안전/차량 영향 자료를 설명합니다.
4. `main-source` 대상 PR의 stable approval 검증이 위 dev CI 출처와 정확한 series/catalog/artifact 바이트를 확인하고, 모든 dependency가 dev에서 검증되었으며 stable에서 승인·선택 가능한지, 해시·불변성·선택 순서·전체 stable replay가 맞는지 확인하는 것을 기다립니다. 실패 시 승인 우회나 검증 생략 없이 오류를 해결합니다.
5. PR 병합 후에도 승인은 승인 카탈로그 상태일 뿐입니다. stable 후보의 별도 Linux·안전 회귀·ARM64/AGNOS 검증 및 게시가 성공하기 전까지 stable source ref나 배포 artifact가 갱신됐다고 보고하지 않습니다. 실기기 검증을 요구하는 source/patchset별 수동 승인 게이트는 없습니다. 주행·안전 변경의 Stable 편입 요청에 [채널별 차량 검증 기준](upstream-policy.md#채널별-차량-검증-기준)에 따른 시험 대상과 통과 근거를 첨부합니다. 빌드 자체의 실기기 검증 상태와 구분합니다.

새 버전 artifact와 catalog metadata를 dev-source에서 가져오는 기본 명령은 다음과 같습니다. `PATCH_ID`, `VERSION`을 검증 완료된 값으로 지정하고, 의존 패치가 있으면 선행 승인 PR을 먼저 완료합니다. 아래 복사 명령은 patch 파일을 dev-source ref에서 그대로 가져와 해시를 대조하며, 기존 경로가 있으면 덮어쓰지 않고 실패합니다.

```sh
set -euo pipefail
git fetch origin --prune
PATCH_ID=example-feature
VERSION=1.0.0
PATCH_FILE="narupilot/patches/versions/$PATCH_ID/$VERSION.patch"
git switch -c "codex/stable-$PATCH_ID-$VERSION" origin/main-source
mkdir -p "$(dirname "$PATCH_FILE")"
test ! -e "$PATCH_FILE"
git show "origin/dev-source:$PATCH_FILE" > "$PATCH_FILE"
.venv/bin/python - "$PATCH_FILE" <<'PY'
import hashlib
import json
import subprocess
import sys

patch_file = sys.argv[1]
patch_id, version = patch_file.split("/")[-2:]
version = version.removesuffix(".patch")
catalog = json.loads(subprocess.check_output(
    ["git", "show", "origin/dev-source:narupilot/patches/catalog.json"], text=True))
series = subprocess.check_output(
    ["git", "show", "origin/dev-source:narupilot/patches/dev.series"], text=True).splitlines()
if series.count(f"{patch_id}@{version}") != 1:
    raise SystemExit("the requested version is not selected exactly once in current dev.series")
entry = next(p for p in catalog["patches"] if p["id"] == patch_id)
record = next(v for v in entry["versions"] if v["version"] == version)
with open(patch_file, "rb") as patch:
    digest = hashlib.sha256(patch.read()).hexdigest()
if digest != record["sha256"]:
    raise SystemExit("copied patch bytes differ from the dev-source catalog SHA-256")
print(f"{patch_id}@{version} sha256={digest}")
PY
```

그다음 catalog에서 dev-source가 선택한 동일 patch version 객체를 복사하되 `approval.status`는 승인 검증이 요구하는 승인 metadata로 기록합니다. 기존 catalog item/version을 수정하지 않습니다. 해당 ID가 main-source catalog에 없을 때에만 ID entry를 추가하고, 의존성 ID/version이 이미 stable 승인 상태인지 먼저 확인합니다. 의존 패치가 안정 편입되지 않았다면 그 dependency를 먼저 별도 승인합니다. `stable.series`에는 필요한 정확한 참조를 의존성 순서로 추가합니다. stable 검증이 해당 버전의 exact source commit와 current dev CI 출처를 찾지 못하면 PR을 진행하지 않습니다. 승인 PR에는 catalog, stable.series, 새 불변 패치 파일, 생성한 README 및 새 버전을 가져오는 ID의 상세 명세를 포함합니다. 새 ID를 처음 등록할 때만 docs/patches/README.md의 목록도 갱신합니다. 제품 파일, dev.series, 도구, 원장, 운영 state는 포함하지 않습니다.

이전 승인 버전으로 복원할 때에는 먼저 dev-source PR에서 그 정확한 버전을 다시 `dev.series`에 선택합니다. 기존 catalog record·patch artifact·hash는 복원하거나 다시 기록하지 않고 바이트를 그대로 둡니다. 변경이 `dev-source`에 반영된 후 현재 dev-source SHA의 workflow ID `445609327` push 검증을 성공시켜야 합니다. 그 뒤 main-source PR에서 `stable.series`의 정확한 이전 승인 참조를 선택합니다. Stable validator는 과거 기록만으로 복원을 승인하지 않고, 현재 dev-source에서 검증된 정확한 참조와 의존성을 확인합니다. Stable에서 패치를 제거할 때는 main-source PR에서 `stable.series` 선택만 제거하고 승인 이력·artifact를 삭제하지 않습니다. dev에서도 제거하려면 별도 dev-source PR로 `dev.series` 참조를 빼고 catalog와 artifact를 보존합니다. 다른 stable 패치가 해당 버전을 의존한다면 제거를 거부하고, 의존성도 안전하게 새 버전으로 조정해 별도로 검증·승인합니다. 승인 PR의 병합, stable source 후보 게시, 배포 artifact 게시와 실기기 검증 여부는 서로 다른 상태입니다.

격리된 두 번째 가상 패치로 신규 등록부터 stable 편입, 새 immutable 버전 선택, upstream 기준선 전진 후 재검증, 이전 버전 복원, dev/stable 제거를 모두 연습하는 회귀 fixture는 아래 명령으로 실행합니다. 이 검사는 temporary Git 저장소만 사용하며 운영 catalog·series·영구 ref·원장·게시 경로를 수정하지 않습니다.

```sh
.venv/bin/python -m unittest discover -s tests/narupilot -p 'test_patch_lifecycle.py' -v
.venv/bin/python -m unittest discover -s tests/narupilot -p 'test_stable_approval.py' -v
```

## 충돌, 실패, 제거 및 복구

- 새 upstream에서 patch 적용 충돌이 나면 충돌 로그와 원본 SHA를 수집합니다. 패치 원본을 수정하지 않습니다. 변경된 새 패치 버전을 만들고 dev에서 다시 검증합니다. stable 충돌은 stable 자동 게시를 차단하며 관리자에게 보고합니다.
- 해시 불일치는 파일이 버전 발행 뒤 변경되었음을 뜻합니다. 원래 바이트를 복구하거나 새 버전 파일을 만듭니다. 기존 버전의 해시를 새 파일 내용에 맞춰 덮어쓰지 않습니다.
- 의존성 오류는 참조가 누락되었거나 적용 순서가 잘못된 경우입니다. `dev.series` 순서를 고치고, 의존 버전이 stable에 승인되지 않았다면 stable로 요청하지 않습니다.
- 실패한 테스트는 원인을 해결한 뒤 전체 관련 검사를 다시 실행합니다. 수용된 upstream 충돌을 조용히 건너뛰거나 검증을 생략하지 않습니다.
- dev에서 패치를 잠시 빼려면 `dev.series`에서 해당 버전 참조를 제거하거나 이전 버전 참조로 되돌립니다. 카탈로그의 이전 버전과 패치 파일은 보존합니다. 다른 패치가 이를 의존한다면 의존성을 먼저 해결합니다.
- Stable 버전 복원 및 제거는 위의 Stable 승인 PR 절차를 따릅니다. 운영 ref나 마지막 정상 산출물을 수동으로 강제 갱신하지 않습니다.

작업 종료 뒤 임시 worktree를 제거합니다.

```sh
git worktree remove "$PRODUCT_TREE"
```


## PR 자동 병합

개발 PR과 운영 PR은 검증을 자동 대기열에 연결합니다. PR은 같은 narupilot 저장소의 브랜치에서 열고, 개발 변경은 반드시 `dev-source`를 대상으로 합니다. `main-source` PR은 사용자가 stable 편입을 명시적으로 지시했거나 운영 파일의 main-source 동기화가 필요한 경우에만 만듭니다.

- dev-source PR의 필수 체크는 `Linux build, patch replay and regression tests`입니다. 최신 `dev-source` 대상 커밋으로 통합 검증이 성공한 뒤 일반 merge commit으로 자동 병합됩니다.
- stable 편입과 main-source 운영 파일 PR은 `Main operations code checks (read only)`와 `Validate immutable stable patch approval`을 모두 통과해야 합니다. stable 체크는 stable 카탈로그 변경이 없으면 적용 가능 여부만 검사하고, stable 변경 PR에서는 현재 dev-source의 정확한 성공 push, 불변 patch 바이트·해시·의존성, 승인 정책과 전체 재생을 검사합니다.
- main-source PR의 자동 병합은 신뢰된 maintainer 작성자만 자동 등록합니다. stable 편입 요청을 담은 main-source PR이 그 명시적 요청의 감사 기록이며, 검증 통과 후 별도의 GitHub 승인 클릭은 필요하지 않습니다. 목록을 바꿀 때는 [.github/workflows/narupilot-pr-automerge.yml](../.github/workflows/narupilot-pr-automerge.yml)의 `TRUSTED_MAIN_PR_AUTHORS`를 함께 검토합니다.
- 운영 문서만 바꾼 PR도 main-source 전용 읽기 전용 코드 검증을 받습니다. 변경된 PR head SHA가 바뀌면 새 SHA에 필수 검증이 다시 수행되어야 합니다.
- PR 자동 등록은 GitHub 기본 `main-source`에서 실행되는 제한된 `workflow_run`입니다. PR 브랜치를 체크아웃하거나 실행하지 않고, 같은 저장소·지원 대상·신뢰된 main-source 작성자인지 확인한 뒤 `--auto --merge`만 요청합니다. 병합 자체는 GitHub의 필수 ruleset과 체크가 결정합니다.
- 실패, 누락 체크, 오래된 head, 충돌, draft, 외부 fork 또는 신뢰되지 않은 main-source 작성자는 자동 병합하지 않습니다. PR을 수정하고 동일 검증을 다시 통과시킵니다. 보호 규칙을 우회하거나 merge method를 바꾸지 않습니다.

병합 상태는 다음 읽기 전용 명령으로 확인할 수 있습니다.

```sh
gh pr view <PR번호> --repo narupilot/narupilot \
  --json state,baseRefName,headRefName,headRefOid,autoMergeRequest,mergeStateStatus,statusCheckRollup
```

`autoMergeRequest`가 설정되면 GitHub가 필요한 체크와 branch 최신성을 기다리는 중입니다. 체크가 실패하거나 main이 갱신되면 자동 병합은 대기 상태로 남습니다. 기존 병합 이후 빌드·게시 workflow가 `GITHUB_TOKEN`으로 발생한 push 이벤트에 의존하지 않으며, 게시 여부는 채널 pipeline 결과로 따로 확인합니다.
