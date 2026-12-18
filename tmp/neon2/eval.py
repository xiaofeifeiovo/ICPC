#!/usr/bin/env python3
import concurrent.futures
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path("/Users/feifeixiao/Desktop/ICPC")
SCORER = ROOT / "local_scorer"
V12_BIN = ROOT / "tmp/v13/v12"
V12_SCORES_PATH = ROOT / "tmp/v13/v12_scores.json"


def parse_scorer(out_text: str):
    res = {"valid": False, "points": 0.0, "cost": None, "budget": None, "gain": None, "risk": None}
    for line in out_text.splitlines():
        if line.startswith("valid:"):
            res["valid"] = line.split(":", 1)[1].strip() == "yes"
        elif line.startswith("cost:"):
            m = re.search(r"(\d+)\s*/\s*(\d+)", line)
            if m:
                res["cost"] = int(m.group(1))
                res["budget"] = int(m.group(2))
        elif line.startswith("gain:"):
            res["gain"] = float(line.split(":", 1)[1].strip())
        elif line.startswith("risk:"):
            res["risk"] = float(line.split(":", 1)[1].strip())
        elif line.startswith("points:"):
            res["points"] = float(line.split(":", 1)[1].strip())
    return res


def run_one(solver_bin: Path, inst_path: Path, out_dir: Path, time_arg: str, seed: int):
    name = inst_path.stem
    out_path = out_dir / f"{name}.out"
    t0 = time.monotonic()
    cmd = [str(solver_bin)]
    if time_arg is not None:
        cmd.append(time_arg)
        cmd.append(str(seed))
    with open(inst_path, "rb") as fin, open(out_path, "wb") as fout:
        p = subprocess.run(cmd, stdin=fin, stdout=fout, stderr=subprocess.PIPE)
    elapsed = time.monotonic() - t0
    sc = subprocess.run([str(SCORER), str(inst_path), str(out_path)], capture_output=True, text=True)
    parsed = parse_scorer(sc.stdout)
    parsed["elapsed"] = round(elapsed, 3)
    parsed["rc"] = p.returncode
    parsed["name"] = name
    parsed["out_path"] = str(out_path)
    return parsed


def main():
    # Usage: eval.py SOLVER_BIN INST_DIR OUT_JSON OUT_DIR TIME_ARG(or 'none') WORKERS [REF_JSON]
    solver_bin = Path(sys.argv[1])
    inst_dir = Path(sys.argv[2])
    out_json = Path(sys.argv[3])
    out_dir = Path(sys.argv[4])
    time_arg = None if sys.argv[5] == "none" else sys.argv[5]
    workers = min(3, int(sys.argv[6]))
    ref_json = Path(sys.argv[7]) if len(sys.argv) > 7 else V12_SCORES_PATH

    out_dir.mkdir(parents=True, exist_ok=True)
    insts = sorted(inst_dir.glob("*.in"))
    ref = {}
    if ref_json.exists():
        ref = json.loads(ref_json.read_text())

    results = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        futs = {ex.submit(run_one, solver_bin, p, out_dir, time_arg, 42): p for p in insts}
        for fut in concurrent.futures.as_completed(futs):
            r = fut.result()
            name = r["name"]
            results[name] = r
            v12_s = None
            if name in ref:
                v12_s = ref[name].get("v12_4.35s", ref[name].get("points"))
            delta_str = ""
            if v12_s is not None:
                d = r["points"] - v12_s
                flag = " <<<" if d > 0.1 else (" (v12+)" if d < -0.1 else "")
                delta_str = f" v12={v12_s:8.4f} diff={d:+8.4f}{flag}"
            print(
                f"{name:52s} valid={str(r['valid']):5s} pts={r['points']:8.4f}{delta_str} t={r['elapsed']:5.2f}s",
                flush=True,
            )

    out_json.write_text(json.dumps(results, indent=1, sort_keys=True))

    # Summary
    n_valid = sum(1 for r in results.values() if r["valid"])
    total_pts = sum(r["points"] for r in results.values())
    wins = []
    losses = []
    v12_total = 0.0
    matched = 0
    for name, r in sorted(results.items()):
        if name in ref:
            v12_s = ref[name].get("v12_4.35s", ref[name].get("points"))
            if v12_s is not None:
                matched += 1
                v12_total += v12_s
                d = r["points"] - v12_s
                if d > 0.1:
                    wins.append((d, name, v12_s, r["points"]))
                elif d < -0.1:
                    losses.append((d, name, v12_s, r["points"]))

    print(f"\nSUMMARY: {n_valid}/{len(results)} valid, total={total_pts:.4f}", end="")
    if matched:
        print(f", v12_total={v12_total:.4f}, net_diff={total_pts - v12_total:+.4f} (matched={matched})")
        print(f"Big wins (>+0.1): {len(wins)}, Big losses (<-0.1): {len(losses)}")
        for d, name, v12_s, pts in sorted(wins, reverse=True):
            print(f"  WIN  {d:+8.4f}  {name}  (v12={v12_s:.4f} -> ours={pts:.4f})")
    else:
        print()


if __name__ == "__main__":
    main()
