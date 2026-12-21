import sys, types
from pathlib import Path
core = Path(sys.argv[1]); out = Path(sys.argv[2]); prefix = sys.argv[3]
sys.path.insert(0, str(core / "tools"))
import build
cfg = types.SimpleNamespace(prefix=prefix, work=out.parent, jobs=1, assembler=None)
d = build.stage_sdk(cfg, out)
print("staged", d)
