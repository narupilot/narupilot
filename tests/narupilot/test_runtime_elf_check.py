from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from scripts.narupilot import runtime_elf_check as check


class RuntimeLoaderTests(unittest.TestCase):
  def test_consumer_must_resolve_every_packaged_private_library(self):
    root = Path("/tmp/narupilot-elf-fixture")
    lines = [f"  {name} => {root / check.PRIVATE_DIR / name} (0x123)" for name in check.PRIVATE_LIBS]
    self.assertEqual(check.verify_private_resolution(root, "\n".join(lines)), [])
    self.assertEqual(len(check.verify_private_resolution(root, "\n".join(lines[:-1]))), 1)
    self.assertEqual(len(check.verify_private_resolution(root, "\n".join(lines).replace(
      str(root / check.PRIVATE_DIR), "/usr/lib"))), len(check.PRIVATE_LIBS))

  @unittest.skipUnless(shutil.which("gcc") and shutil.which("ldd"), "Linux linker fixture")
  def test_transitive_origin_scope_is_not_the_leaf_standalone_scope(self):
    with tempfile.TemporaryDirectory() as directory:
      root = Path(directory)
      (root / "leaf.c").write_text("int nrp_fixture_dependency(void) { return 1; }\n")
      (root / "mid.c").write_text("extern int nrp_fixture_dependency(void); int nrp_fixture_mid(void) { return nrp_fixture_dependency(); }\n")
      (root / "top.c").write_text("extern int nrp_fixture_mid(void); int nrp_fixture_top(void) { return nrp_fixture_mid(); }\n")
      def gcc(*args):
        subprocess.run(["gcc", *args], cwd=root, check=True, capture_output=True)
      gcc("-shared", "-fPIC", "leaf.c", "-Wl,-soname,libnrp_fixture_leaf.so", "-o", "libnrp_fixture_leaf.so")
      gcc("-shared", "-fPIC", "mid.c", "-L.", "-lnrp_fixture_leaf", "-Wl,-soname,libnrp_fixture_mid.so", "-o", "libnrp_fixture_mid.so")
      gcc("-shared", "-fPIC", "top.c", "-L.", "-lnrp_fixture_mid", "-Wl,--disable-new-dtags,-rpath,$ORIGIN", "-o", "libnrp_fixture_top.so")
      standalone = check.loader(root / "libnrp_fixture_mid.so")
      self.assertIn("not found", standalone.stdout)
      self.assertNotIn("not found", check.loader(root / "libnrp_fixture_mid.so", root).stdout)
      top = check.loader(root / "libnrp_fixture_top.so")
      self.assertEqual(top.returncode, 0)
      self.assertEqual(check.resolved_paths(top.stdout)["libnrp_fixture_leaf.so"], root / "libnrp_fixture_leaf.so")
      (root / "libnrp_fixture_leaf.so").unlink()
      self.assertIn("not found", check.loader(root / "libnrp_fixture_top.so").stdout)


if __name__ == "__main__":
  unittest.main()
