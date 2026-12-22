import collections,hashlib,json,os
from pathlib import Path
p=Path(os.environ["TMPDIR"])
a,b=[json.loads((p/x/"manifest.json").read_text()) for x in ("dev50","extra50")]
assert a["weights"]==b["weights"] and a["profile_params"]==b["profile_params"]
cases=a["cases"]+[c for c in b["cases"] if c["stratum"] in ("sp10","ssq")]
seen=set()
for c in cases:
    h=hashlib.sha256(Path(c["path"]).read_bytes()).hexdigest()
    assert h==c["sha256"] and h not in seen
    seen.add(h)
prior=set()
for m in [*Path("tmp/v18_plan/data").glob("*/manifest.json"),Path("tmp/v19_plan/data/dev50/manifest.json")]:
    prior.update(c["sha256"] for c in json.loads(m.read_text())["cases"])
assert len(cases)==58 and not (seen & prior)
print(collections.Counter(c["stratum"] for c in cases),len(prior))
print(hashlib.sha256(("\n".join(sorted(seen))+"\n").encode()).hexdigest())
(p/"dev58.json").write_text(json.dumps(dict(weights=a["weights"],profile="cal",master_seeds=[1921,1922],cases=cases),indent=2))
