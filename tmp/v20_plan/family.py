from pathlib import Path
from collections import Counter
import hashlib, json, sys
sys.path.insert(0, str(Path("tmp/v18_plan").resolve()))
import strat_gen as g

path, seed, profile, mode = sys.argv[1:]
out = Path(path)
assert mode in {"mid", "low", "high"} and not out.exists()
sizes = {}
for t in g.POS_SPECS:
    lo, hi = t["n_rng"]
    n = {"mid": (lo + hi) // 2, "low": lo, "high": hi}[mode]
    sizes[t["pos"]] = n
    t["n_rng"] = (n, n)
assert set(sizes) == set(range(1, 26))
out.mkdir(parents=True)
sys.argv = ["strat_gen", path, "--seed", seed, "--profile", profile,
            "--copies", "4", "--prefix", "f"]
g.main()
manifest = out / "manifest.json"
d = json.loads(manifest.read_text())
C = d["cases"]
assert len(C) == 100
assert Counter(c["pos"] for c in C) == Counter({i: 4 for i in sizes})
assert Counter(c["stratum"] for c in C) == Counter({k: 4*w for k,w in d["weights"].items()})
for p in sizes:
    rows = [c for c in C if c["pos"] == p]
    assert {c["copy"] for c in rows} == set(range(4))
    assert len({(c["stratum"], c["sub"]) for c in rows}) == 1
for c in C:
    b = Path(c["path"]).read_bytes()
    assert int(b.split(None, 1)[0]) == sizes[c["pos"]] == c["features"]["N"]
    assert hashlib.sha256(b).hexdigest() == c["sha256"]
for key in ("gen_seed", "sha256"):
    vals = {c[key] for c in C}
    assert len(vals) == 100
    history = list(Path("tmp").glob("v1[89]_plan/data/*/manifest.json"))
    for other in history + list(out.parent.glob("*/manifest.json")):
        if other.resolve() != manifest.resolve():
            assert vals.isdisjoint(c[key] for c in json.loads(other.read_text())["cases"]), other
d.update(size_mode=mode, fixed_N=sizes)
manifest.write_text(json.dumps(d, indent=2) + "\n")
print("verified", seed, profile, mode, "25 x 4")
