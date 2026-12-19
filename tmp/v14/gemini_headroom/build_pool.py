#!/usr/bin/env python3
"""Build a balanced ~48-instance headroom pool emphasising N >= 200.

Sources (nothing in bench/cases is modified or deleted):
  - All 27 cases in bench/cases/ skipping trivial 01-05 (06..32)
  - 14 N>=200 instances from raw_rgen (seed 20261) and raw_rgen2 (seed 20262),
    selected purely by N>=200 and input-generator S/R/DAG/window diversity
    (no solver scores are inspected)
  - 7 N=500 fresh instances from raw_fresh (mkfresh.py seed 9091)
"""
import json
import os
import shutil
from pathlib import Path

ROOT = Path("/home/feifeishomeserver/ICPC")
WORK = ROOT / "tmp/v14/gemini_headroom"
POOL = WORK / "pool"


def main():
    POOL.mkdir(parents=True, exist_ok=True)
    for f in POOL.glob("*.in"):
        f.unlink()
    manifest = {}

    # 1. bench/cases 06..32 (27 instances, symlinks)
    for p in sorted((ROOT / "bench/cases").glob("*.in")):
        if p.name[:2] in {"01", "02", "03", "04", "05"}:
            continue
        dst = POOL / p.name
        os.symlink(p, dst)
        manifest[p.stem] = {"source": "bench", "family": p.stem[3:], "path": str(p)}

    # 2. fresh rgen instances (N>=200), balanced coverage of S kinds
    rgen_all = sorted((WORK / "raw_rgen").glob("*.in")) + sorted((WORK / "raw_rgen2").glob("*.in"))
    rgen_n200 = []
    for p in rgen_all:
        parts = p.stem.split("_")
        # r{seed}_{idx}_n{N}_{sk}_{rk}_{dk}_{wk}_s{slack}_m{mix}
        n = int(parts[2][1:])
        if n >= 200:
            rgen_n200.append((p, parts[3], parts[4], parts[5], parts[6], parts[7], parts[8], n))

    # Pick up to 2 per S-kind (deterministic order), then fill to 14 if needed
    chosen = []
    sk_cnt = {}
    used = set()
    # First pass: try to cover diverse window/dag/slack inside each sk
    for item in rgen_n200:
        p, sk, rk, dk, wk, sl, mx, n = item
        if sk_cnt.get(sk, 0) < 2 and len(chosen) < 14:
            # Prefer at most 1 plantc/plant before ensuring others exist
            chosen.append(item)
            sk_cnt[sk] = sk_cnt.get(sk, 0) + 1
            used.add(p.name)
    for item in rgen_n200:
        if len(chosen) >= 14:
            break
        if item[0].name not in used:
            chosen.append(item)
            used.add(item[0].name)

    for p, sk, rk, dk, wk, sl, mx, n in sorted(chosen):
        # copy so pool is self-contained for rgen/mkfresh inputs
        dst = POOL / p.name
        shutil.copy2(p, dst)
        manifest[p.stem] = {
            "source": "rgen",
            "family": f"rgen_{sk}_{rk}_{dk}_{wk}_{sl}_{mx}",
            "sk": sk, "rk": rk, "dk": dk, "wk": wk, "slack_tag": sl, "mix_tag": mx,
            "path": str(dst),
        }

    # 3. 7 diverse mkfresh instances (seed 9091, N=500)
    fresh_pick = [10, 15, 20, 21, 24, 27, 31]
    fresh_names = {
        10: "clustered_roles",
        15: "gain_vs_risk_anti",
        20: "cost_vs_gain_conflict",
        21: "cost_vs_all_unif",
        24: "win_fixed_anchors",
        27: "dag_long_chains",
        31: "all3_balanced_n500_a",
    }
    for cid in fresh_pick:
        p = WORK / "raw_fresh/cases" / f"f9091c{cid:02d}.in"
        assert p.exists(), f"missing {p}"
        dst = POOL / p.name
        shutil.copy2(p, dst)
        manifest[p.stem] = {
            "source": "mkfresh",
            "family": f"fresh_{fresh_names[cid]}",
            "path": str(dst),
        }

    (WORK / "pool_manifest.json").write_text(json.dumps(manifest, indent=2, sort_keys=True))
    print(f"Built pool with {len(manifest)} instances")
    from collections import Counter
    print("By source:", Counter(v["source"] for v in manifest.values()))
    rgen_sk = Counter(v["sk"] for v in manifest.values() if v["source"] == "rgen")
    print("rgen sk:", dict(sorted(rgen_sk.items())))
    for k in sorted(manifest):
        if manifest[k]["source"] == "rgen":
            print(" ", k)


if __name__ == "__main__":
    main()
