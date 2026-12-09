from __future__ import annotations

import hashlib
import json
import unittest

from scripts.narupilot.stable_approval import ApprovalError, validate_transition


APPROVER = "release-maintainer"
CORE = "platform-policy"
FEATURE = "lane-monitoring"


def artifact(patch_id: str, version: str) -> bytes:
  return f"From {patch_id}-{version} Mon Sep 17 00:00:00 2001\nSubject: {patch_id} {version}\n".encode()


def version_record(patch_id: str, version: str, state: str, deps: list[str] | None = None,
                   approved_by: str = APPROVER) -> tuple[dict, bytes, str]:
  patch = artifact(patch_id, version)
  approval = {"status": state}
  if state == "approved":
    approval.update({"approved_by": approved_by, "approved_at": "2026-12-09",
                     "evidence": "isolated fixture approval"})
  return ({"version": version, "file": f"versions/{patch_id}/{version}.patch",
           "sha256": hashlib.sha256(patch).hexdigest(),
           "source_commit": f"{patch_id}-{version}-source", "depends_on": deps or [],
           "approval": approval}, patch, f"narupilot/patches/versions/{patch_id}/{version}.patch")


def catalog_bytes(values: dict[str, list[dict]]) -> bytes:
  return json.dumps({"schema_version": 1,
                     "patches": [{"id": key, "versions": versions} for key, versions in values.items()]},
                    sort_keys=True).encode()


def files(*versions: tuple[dict, bytes, str]) -> dict[str, bytes]:
  return {path: patch for _, patch, path in versions}


class StableApprovalTests(unittest.TestCase):
  def setUp(self) -> None:
    self.core = version_record(CORE, "1.0.0", "approved")
    self.feature_v1 = version_record(FEATURE, "1.0.0", "experimental", [f"{CORE}@1.0.0"])
    self.feature_v11 = version_record(FEATURE, "1.1.0", "experimental", [f"{CORE}@1.0.0"])
    self.approved_v1 = version_record(FEATURE, "1.0.0", "approved", [f"{CORE}@1.0.0"])
    self.approved_v11 = version_record(FEATURE, "1.1.0", "approved", [f"{CORE}@1.0.0"])
    for record in (self.approved_v1, self.approved_v11):
      record[0]["approval"].update({"dev_ci_sha": "d" * 40, "dev_ci_run_id": "42"})
    self.old_catalog = catalog_bytes({CORE: [self.core[0]]})
    self.old_series = f"{CORE}@1.0.0\n".encode()
    self.old_artifacts = files(self.core)

  def validate(self, *, new_records: dict[str, list[dict]] | None = None,
               new_series: bytes | None = None,
               new_artifacts: dict[str, bytes] | None = None,
               dev_records: dict[str, list[dict]] | None = None,
               dev_series: bytes | None = None,
               dev_artifacts: dict[str, bytes] | None = None,
               changed: set[str] | None = None,
               ci: bool = True) -> list[str]:
    new_records = new_records or {CORE: [self.core[0]]}
    new_series = new_series if new_series is not None else self.old_series
    new_artifacts = new_artifacts if new_artifacts is not None else self.old_artifacts
    dev_records = dev_records or {CORE: [self.core[0]], FEATURE: [self.feature_v1[0]]}
    dev_series = dev_series if dev_series is not None else f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode()
    dev_artifacts = dev_artifacts if dev_artifacts is not None else files(self.core, self.feature_v1)
    return validate_transition(
      old_catalog=self.old_catalog, new_catalog=catalog_bytes(new_records),
      old_series=self.old_series, new_series=new_series,
      old_artifacts=self.old_artifacts, new_artifacts=new_artifacts,
      dev_catalog=catalog_bytes(dev_records), dev_series=dev_series,
      dev_artifacts=dev_artifacts,
      changed_files=changed if changed is not None else {
        "narupilot/patches/catalog.json", "narupilot/patches/stable.series",
        self.feature_v1[2],
      }, approver=APPROVER, dev_ci_succeeded=ci, dev_ci_sha="d" * 40, dev_ci_run_id="42",
    )

  def test_non_branding_patch_can_be_approved_from_exact_verified_dev_bytes(self) -> None:
    refs = self.validate(
      new_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]},
      new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
      new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
      changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2]},
    )
    self.assertEqual(refs, [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])

  def test_version_update_restore_upstream_independent_selection_and_removal(self) -> None:
    # v1.0.0 is approved first.
    approved_catalog = {CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]}
    approved_files = {**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]}
    approved_series = f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode()

    # A later dev CI selects exact v1.1.0 bytes; stable promotes it as a new immutable version.
    updated = version_record(FEATURE, "1.1.0", "approved", [f"{CORE}@1.0.0"])
    updated[0]["approval"].update({"dev_ci_sha": "d" * 40, "dev_ci_run_id": "42"})
    update_records = {CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]}
    self.old_catalog, self.old_series, self.old_artifacts = (
      catalog_bytes(approved_catalog), approved_series, approved_files
    )
    update_refs = self.validate(
      new_records=update_records,
      new_series=f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode(),
      new_artifacts={**approved_files, updated[2]: updated[1]},
      dev_records={CORE: [self.core[0]], FEATURE: [self.feature_v11[0]]},
      dev_series=f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode(),
      dev_artifacts=files(self.core, self.feature_v11),
      changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", updated[2]},
    )
    self.assertIn(f"{FEATURE}@1.1.0", update_refs)

    # Restoration is allowed once dev explicitly selects the previous approved version again.
    self.old_catalog = catalog_bytes(update_records)
    self.old_series = f"{CORE}@1.0.0\n{FEATURE}@1.1.0\n".encode()
    self.old_artifacts = {**approved_files, updated[2]: updated[1]}
    restored = self.validate(
      new_records=update_records,
      new_series=approved_series,
      new_artifacts=self.old_artifacts,
      dev_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]},
      dev_series=approved_series,
      dev_artifacts={**approved_files, self.feature_v11[2]: self.feature_v11[1]},
      changed={"narupilot/patches/stable.series"},
    )
    self.assertEqual(restored, [f"{CORE}@1.0.0", f"{FEATURE}@1.0.0"])

    # A forward upstream movement is handled by the separate replay gate; it does not rewrite refs.
    upstream_advanced_stable = self.validate(
      new_records=update_records,
      new_series=approved_series,
      new_artifacts=self.old_artifacts,
      dev_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]},
      dev_series=approved_series,
      dev_artifacts={**approved_files, self.feature_v11[2]: self.feature_v11[1]},
      changed={"narupilot/patches/stable.series"},
    )
    self.assertEqual(upstream_advanced_stable, restored)

    # Removing the non-branding patch from stable leaves immutable catalog history intact.
    self.old_catalog = catalog_bytes(update_records)
    self.old_series = approved_series
    self.old_artifacts = {**approved_files, updated[2]: updated[1]}
    removed = self.validate(
      new_records=update_records,
      new_series=f"{CORE}@1.0.0\n".encode(),
      new_artifacts=self.old_artifacts,
      dev_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0], updated[0]]},
      dev_series=approved_series,
      dev_artifacts={**approved_files, self.feature_v11[2]: self.feature_v11[1]},
      changed={"narupilot/patches/stable.series"},
    )
    self.assertEqual(removed, [f"{CORE}@1.0.0"])

  def test_rejects_missing_current_dev_ci_and_unapproved_dependency(self) -> None:
    with self.assertRaisesRegex(ApprovalError, "no successful trusted Linux CI"):
      self.validate(ci=False)

    new_feature = version_record(FEATURE, "1.0.0", "approved", ["missing-dependency@1.0.0"])
    new_feature[0]["approval"].update({"dev_ci_sha": "d" * 40, "dev_ci_run_id": "42"})
    with self.assertRaisesRegex(ApprovalError, "dependency"):
      self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [new_feature[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, new_feature[2]: new_feature[1]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", new_feature[2]},
      )

  def test_rejects_edited_existing_bytes_changed_actor_and_product_changes(self) -> None:
    changed_core = dict(self.core[0])
    changed_core["evidence"] = "tampered"
    with self.assertRaisesRegex(ApprovalError, "immutable patch version changed"):
      self.validate(
        new_records={CORE: [changed_core]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series"},
      )
    wrong_actor = version_record(FEATURE, "1.0.0", "approved", [f"{CORE}@1.0.0"], "someone-else")
    with self.assertRaisesRegex(ApprovalError, "PR author"):
      self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [wrong_actor[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2]},
      )
    with self.assertRaisesRegex(ApprovalError, "unauthorized files"):
      self.validate(changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", "openpilot/product.py"})
    with self.assertRaisesRegex(ApprovalError, "artifact changes"):
      self.validate(changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series",
                             self.feature_v1[2], "narupilot/patches/versions/orphan/9.9.9.patch"})

  def test_new_approval_pins_exact_successful_dev_sha_and_run(self) -> None:
    approval = self.approved_v1[0]["approval"]
    approval["dev_ci_sha"] = "e" * 40
    with self.assertRaisesRegex(ApprovalError, "pin the exact successful"):
      self.validate(
        new_records={CORE: [self.core[0]], FEATURE: [self.approved_v1[0]]},
        new_series=f"{CORE}@1.0.0\n{FEATURE}@1.0.0\n".encode(),
        new_artifacts={**self.old_artifacts, self.feature_v1[2]: self.feature_v1[1]},
        changed={"narupilot/patches/catalog.json", "narupilot/patches/stable.series", self.feature_v1[2]},
      )


if __name__ == "__main__":
  unittest.main()
