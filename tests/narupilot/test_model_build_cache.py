import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from scripts.narupilot import model_build_cache
from scripts.narupilot.model_build_cache import (
  LINUX_BACKEND_FLAGS,
  MODEL_TARGETS,
  SCHEMA,
  SOURCE_FILES,
  compatibility_inputs,
  digest_json,
)


class TestModelBuildCache(unittest.TestCase):
  def _inputs(self):
    return compatibility_inputs(
      arch="X64",
      compiler={"python": "3.12", "scons": "4.8", "llvm": "19.1"},
      environment={"HOME": "/home/runner", "PYTHONPATH": "/workspace"},
      files={
        "openpilot/selfdrive/modeld/models/driving_supercombo.onnx": "model-sha",
        "openpilot/selfdrive/modeld/SConscript": "consumer-and-flags-sha",
        "openpilot/system/camerad/cameras/nv12_info.py": "warp-sha",
        "tinygrad_repo/examples/openpilot/compile_onnx.py": "compiler-file-sha",
      },
      tinygrad_revision="0123456789abcdef",
    )

  def test_cache_identity_binds_each_model_input_dimension(self):
    original = self._inputs()
    digest = digest_json(original)
    for field, value in (
      ("arch", "ARM64"),
      ("tinygrad_revision", "fedcba9876543210"),
      ("backend_flags", "DEV=CPU:MOCK"),
      ("compiler", {"python": "3.12", "scons": "4.8", "llvm": "19.2"}),
      ("environment", {"HOME": "/home/runner", "PYTHONPATH": "/different"}),
      ("environment", {"HOME": "/home/runner", "PYTHONPATH": "/workspace",
                        "ImageOS": "ubuntu24", "ImageVersion": "202612.1.0"}),
      ("files", {**original["files"], "openpilot/selfdrive/modeld/models/driving_supercombo.onnx": "changed-model"}),
    ):
      changed = {**original, field: value}
      self.assertNotEqual(digest, digest_json(changed), field)

  def test_filesystem_identity_tracks_real_model_and_compiler_bytes(self):
    with TemporaryDirectory() as temp_dir:
      root = Path(temp_dir)
      onnx = root / "models/driving_supercombo.onnx"
      recipe = root / "model/SConscript"
      consumer = root / "model/modeld.py"
      warp = root / "warp/nv12_info.py"
      compiler = root / "tinygrad_repo/examples/openpilot/compile_onnx.py"
      for path, content in ((onnx, b"model-one"), (recipe, b"DEV=CPU:LLVM"),
                            (consumer, b"consumer-one"), (warp, b"warp-one"), (compiler, b"compiler-one")):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
      with patch.object(model_build_cache, "SOURCE_FILES", ("model/SConscript",)), \
           patch.object(model_build_cache, "tracked_modeld_paths", return_value=[
             "models/driving_supercombo.onnx", "model/modeld.py", "warp/nv12_info.py",
           ]), \
           patch.object(model_build_cache, "tinygrad_paths", return_value=["tinygrad_repo/examples/openpilot/compile_onnx.py"]), \
           patch.object(model_build_cache, "tinygrad_revision", return_value="pinned-tinygrad"), \
           patch.object(model_build_cache.platform, "system", return_value="Linux"):
        first = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner"}, machine="x86_64",
          compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        onnx.write_bytes(b"model-two")
        changed_model = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner"}, machine="x86_64",
          compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        self.assertNotEqual(first, changed_model)
        consumer.write_bytes(b"consumer-two")
        changed_consumer = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner"}, machine="x86_64",
          compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        self.assertNotEqual(changed_model, changed_consumer)
        warp.write_bytes(b"warp-two")
        changed_warp = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner"}, machine="x86_64",
          compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        self.assertNotEqual(changed_consumer, changed_warp)
        compiler.write_bytes(b"compiler-two")
        changed_compiler = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner"}, machine="x86_64",
          compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        self.assertNotEqual(changed_warp, changed_compiler)
        image_identity = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner", "ImageOS": "ubuntu24", "ImageVersion": "202612.1.0"},
          machine="x86_64", compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        refreshed_image_identity = model_build_cache.model_identity(
          root, environ={"HOME": "/home/runner", "ImageOS": "ubuntu24", "ImageVersion": "202612.2.0"},
          machine="x86_64", compiler={"python": "3.12", "llvm": "19"},
        )["identity"]
        self.assertNotEqual(image_identity, refreshed_image_identity)

  def test_cache_contract_is_linux_cpu_llvm_and_has_six_model_targets(self):
    self.assertEqual(SCHEMA, "nrp-linux-tinygrad-model-v1")
    self.assertEqual(LINUX_BACKEND_FLAGS, "DEV=CPU:LLVM")
    self.assertEqual(len(MODEL_TARGETS), 6)
    self.assertEqual(len(set(MODEL_TARGETS)), 6)
    self.assertTrue(all(target.endswith("_tinygrad.pkl") for target in MODEL_TARGETS))
    self.assertTrue({
      "openpilot/selfdrive/modeld/SConscript",
      "openpilot/common/transformations/camera.py",
      "openpilot/common/transformations/model.py",
      "openpilot/system/camerad/cameras/nv12_info.py",
      "tinygrad_repo/examples/openpilot/compile_onnx.py",
      "tinygrad_repo/examples/openpilot/compile_warp.py",
      "scripts/narupilot/model_build_cache.py",
    }.issubset(set(SOURCE_FILES)))


if __name__ == "__main__":
  unittest.main()
