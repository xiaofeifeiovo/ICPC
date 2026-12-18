import sys, json
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'bench'))
import numpy as np
import gen
out = Path(sys.argv[1]); seed = int(sys.argv[2])
out.mkdir(parents=True, exist_ok=True); cases = out / 'cases'; cases.mkdir(exist_ok=True)
rows = []
for cid, raw in gen.build_all_cases(seed_offset=seed * 7919):
    if cid <= 5 or cid in (16, 19, 22, 30): continue
    raw.name = f"f{seed}c{cid:02d}"
    rows.append(gen.emit_and_verify(raw, np.random.default_rng(seed * 100 + cid), out, cases))
print(len(rows))
