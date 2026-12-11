from __future__ import annotations

import json
import tempfile
import unittest
from pathlib import Path

from openpilot.common.version import (NARUPILOT_CHANNEL_FILENAME, BuildMetadata, OpenpilotMetadata,
                                      filter_update_branches, get_build_metadata, is_narupilot_origin,
                                      validate_update_target_branch)


class NarupilotVersionTests(unittest.TestCase):
  def metadata(self, branch: str, marker: str | None) -> BuildMetadata:
    return BuildMetadata(branch, OpenpilotMetadata("v", "notes", "a" * 40, "origin", "date", "agnos", False), marker)

  def test_explicit_runtime_channel_overrides_source_branch_classification(self) -> None:
    dev = self.metadata("dev-source", "dev")
    stable = self.metadata("main-source", "stable")
    self.assertTrue(dev.development_channel)
    self.assertEqual(dev.channel_type, "development")
    self.assertFalse(stable.development_channel)
    self.assertTrue(stable.narupilot_stable_channel)
    self.assertFalse(stable.release_channel)
    self.assertFalse(stable.release_sp_channel)
    self.assertEqual(stable.channel_type, "release")

  def test_build_metadata_reads_fail_closed_marker(self) -> None:
    with tempfile.TemporaryDirectory(prefix="narupilot-runtime-metadata-") as tmp:
      root = Path(tmp)
      (root / "build.json").write_text(json.dumps({"channel": "main-source", "openpilot": {}}))
      marker = root / NARUPILOT_CHANNEL_FILENAME
      marker.write_text(json.dumps({"schema_version": 1, "channel": "stable"}))
      metadata = get_build_metadata(str(root))
      self.assertFalse(metadata.development_channel)
      self.assertEqual(metadata.channel_type, "release")
      marker.write_text(json.dumps({"schema_version": 99, "channel": "stable"}))
      with self.assertRaisesRegex(ValueError, "invalid Narupilot runtime channel marker"):
        get_build_metadata(str(root))

  def test_legacy_and_non_narupilot_classification_is_unchanged(self) -> None:
    self.assertTrue(self.metadata("dev-prebuilt", None).development_channel)
    self.assertTrue(self.metadata("main-prebuilt", None).development_channel)
    self.assertFalse(self.metadata("main", None).development_channel)
    refs = {"master": "a", "dev": "b"}
    self.assertEqual(filter_update_branches(refs, "https://github.com/sunnypilot/sunnypilot.git"), refs)

  def test_narupilot_update_targets_expose_only_deployment_branches(self) -> None:
    refs = {name: str(index) for index, name in enumerate((
      "upstream", "dev-source", "main-source", "dev", "main", "dev-prebuilt", "main-prebuilt"))}
    for origin in ("https://github.com/narupilot/narupilot.git", "git@github.com:narupilot/openpilot.git",
                   "ssh://git@github.com/narupilot/openpilot.git"):
      with self.subTest(origin=origin):
        self.assertTrue(is_narupilot_origin(origin))
        self.assertEqual(set(filter_update_branches(refs, origin)), {"dev", "main"})
        for branch in ("dev", "main"):
          self.assertEqual(validate_update_target_branch(branch, origin), branch)
        for branch in ("upstream", "dev-source", "main-source", "dev-prebuilt", "main-prebuilt"):
          with self.assertRaisesRegex(ValueError, "choose dev or main"):
            validate_update_target_branch(branch, origin)


if __name__ == "__main__":
  unittest.main()
