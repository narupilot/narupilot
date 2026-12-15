from pathlib import Path

ROOT = Path(__file__).resolve().parent
STATE = Path("/data/narupilot-mirror")
CONTROL_SOCKET = STATE / "mici.sock"
UI_SOCKET = STATE / "ui.sock"
BRIDGE = ROOT / "bin" / "webrtc-integration"
ENCODER = ROOT / "bin" / "msm-v4l2-encoder-helper"
