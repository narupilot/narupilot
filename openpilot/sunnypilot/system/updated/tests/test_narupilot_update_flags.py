from collections import defaultdict
from unittest.mock import patch

from openpilot.system.updated import updated


def test_update_flags_distinguish_download_install_and_current(tmp_path):
  updater = updated.Updater.__new__(updated.Updater)
  updater.branches = defaultdict(str, {"dev": "new"})
  states = {updated.BASEDIR: ("dev", "old"), str(tmp_path): ("dev", "new")}
  with patch.object(updated, "FINALIZED", str(tmp_path)), patch.object(updated.Updater, "target_branch", "dev"), \
       patch.object(updated.Updater, "get_branch", side_effect=lambda path: states[path][0]), \
       patch.object(updated.Updater, "get_commit_hash", side_effect=lambda path: states[path][1]):
    assert updater.update_flags() == (True, False)
    (tmp_path / ".overlay_consistent").touch()
    assert updater.update_flags() == (False, True)
    states[str(tmp_path)] = ("dev", "stale")
    assert updater.update_flags() == (True, False)
    states[updated.BASEDIR] = ("dev", "new")
    assert updater.update_flags() == (False, False)
