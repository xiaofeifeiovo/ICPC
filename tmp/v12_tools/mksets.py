import sys, json
from pathlib import Path
sys.path.insert(0, 'bench')
import gen
out = Path(sys.argv[1])
for name, fn in (('hold', gen.build_holdout), ('mixed', gen.build_mixed)):
    d = out / name
    d.mkdir(parents=True, exist_ok=True)
    rows = fn(d)
    json.dump(rows, open(d / 'rows.json', 'w'), indent=1, default=str)
    print(name, len(rows))
