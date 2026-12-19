#!/usr/bin/env python3
"""Run headroom sweep: v13 4.35s (2 seeds), v13 30s (2 seeds), neon2 30s (1 seed).

Strictly enforces max 2 concurrent solver processes.
Verifies every output with /home/feifeishomeserver/ICPC/local_scorer.
Supports incremental resume by writing JSONL and summarizing to sweep_results.json.
"""
import concurrent.futures as cf
import json
import os
import random
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path("/home/feifeishomeserver/ICPC")
WORK = ROOT / "tmp/v14/gemini_headroom"
POOL = WORK / "pool"
OUTS = WORK / "outs"
SCORER = ROOT / "local_scorer"
JSONL = WORK / "sweep_events.jsonl"
SUMMARY = WORK / "sweep_results.json"

CFGS = [
    ("v13_435", [str(WORK / "bin/v13_435")], [1, 2], "env", 20),
    ("v13_30s", [str(WORK / "bin/v13_30s")], [1, 2], "env", 60),
    ("neon2_30s", [str(WORK / "bin/neon2"), "30"], [42], "arg", 60),
]


def parse_scorer(text: str):
    res = {"valid": False, "points": 0.0, "cost": None, "budget": None, "gain": None, "risk": None}
    for line in text.splitlines():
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


def run_job(job):
    inst_path, cfg_name, base_cmd, seed, seed_mode, timeout_s = job
    stem = inst_path.stem
    out_path = OUTS / f"{stem}__{cfg_name}__s{seed}.out"
    cmd = list(base_cmd)
    env = dict(os.environ)
    if seed_mode == "env":
        env["SEED"] = str(seed)
    else:
        cmd.append(str(seed))

    t0 = time.perf_counter()
    rc = -999
    try:
        with open(inst_path, "rb") as fin, open(out_path, "wb") as fout:
            p = subprocess.run(cmd, stdin=fin, stdout=fout, stderr=subprocess.DEVNULL, env=env, timeout=timeout_s)
            rc = p.returncode
    except subprocess.TimeoutExpired:
        rc = -1
    elapsed = time.perf_counter() - t0

    sc = subprocess.run([str(SCORER), str(inst_path), str(out_path)], capture_output=True, text=True)
    parsed = parse_scorer(sc.stdout)
    rec = {
        "inst": stem,
        "cfg": cfg_name,
        "seed": seed,
        "rc": rc,
        "elapsed": round(elapsed, 4),
        "out_file": str(out_path.relative_to(WORK)),
        **parsed,
    }
    if not rec["valid"]:
        rec["raw_scorer"] = sc.stdout.strip()[:300]
    return rec


def main():
    max_workers = int(sys.argv[1]) if len(sys.argv) > 1 else 2
    assert 1 <= max_workers <= 2, "Must not exceed 2 concurrent solver processes"
    OUTS.mkdir(parents=True, exist_ok=True)

    # Warm up binaries on tiny sample
    sample = ROOT / "bench/cases/01_edge_n1_q0.in"
    for cfg_name, base_cmd, seeds, seed_mode, _ in CFGS:
        cmd = list(base_cmd)
        if seed_mode == "arg":
            cmd = [base_cmd[0], "0.05", "1"]
        with open(sample, "rb") as fin:
            subprocess.run(cmd, stdin=fin, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=10)

    # Load already finished jobs if resuming
    done = set()
    records = []
    if JSONL.exists():
        for line in JSONL.read_text().splitlines():
            if not line.strip():
                continue
            r = json.loads(line)
            done.add((r["inst"], r["cfg"], r["seed"]))
            records.append(r)

    insts = sorted(POOL.glob("*.in"))
    jobs = []
    for inst_path in insts:
        for cfg_name, base_cmd, seeds, seed_mode, timeout_s in CFGS:
            for seed in seeds:
                if (inst_path.stem, cfg_name, seed) not in done:
                    jobs.append((inst_path, cfg_name, base_cmd, seed, seed_mode, timeout_s))

    rng = random.Random(20261219)
    rng.shuffle(jobs)
    print(f"Total instances: {len(insts)}, already done: {len(done)}, queued: {len(jobs)}, workers: {max_workers}", flush=True)

    t_start = time.perf_counter()
    completed = 0
    with open(JSONL, "a") as jf, cf.ThreadPoolExecutor(max_workers=max_workers) as ex:
        futs = [ex.submit(run_job, j) for j in jobs]
        for fut in cf.as_completed(futs):
            rec = fut.result()
            records.append(rec)
            jf.write(json.dumps(rec) + "\n")
            jf.flush()
            completed += 1
            if completed % 10 == 0 or completed == len(jobs) or not rec["valid"]:
                dt = time.perf_counter() - t_start
                print(
                    f"[{completed:3d}/{len(jobs)}] ({dt:6.1f}s) {rec['inst'][:36]:36s} "
                    f"{rec['cfg']:9s} s{rec['seed']} valid={rec['valid']} pts={rec['points']:.4f} t={rec['elapsed']:.2f}s",
                    flush=True,
                )

    # Aggregate into sweep_results.json
    by_inst = {}
    for r in records:
        by_inst.setdefault(r["inst"], {}).setdefault(r["cfg"], []).append(r)

    summary = {}
    for inst_name, cfg_map in sorted(by_inst.items()):
        v4 = cfg_map.get("v13_435", [])
        v30 = cfg_map.get("v13_30s", [])
        n30 = cfg_map.get("neon2_30s", [])
        valid_v4 = [x["points"] for x in v4 if x["valid"]]
        v4_mean = sum(valid_v4) / len(valid_v4) if len(valid_v4) == len(v4) and v4 else 0.0
        v4_max = max(valid_v4) if valid_v4 else 0.0
        ref_cands = []
        for cname, lst in (("v13_30s", v30), ("neon2_30s", n30)):
            for x in lst:
                if x["valid"]:
                    ref_cands.append((x["points"], f"{cname}_s{x['seed']}", x["out_file"]))
        ref_cands.sort(reverse=True)
        ref_pts, ref_src, ref_out = ref_cands[0] if ref_cands else (0.0, "none", "")
        summary[inst_name] = {
            "v13_435_mean": v4_mean,
            "v13_435_max": v4_max,
            "v13_435_runs": v4,
            "v13_30s_runs": v30,
            "neon2_30s_runs": n30,
            "ref_pts": ref_pts,
            "ref_src": ref_src,
            "ref_out": ref_out,
            "gap_ref_minus_v4mean": ref_pts - v4_mean,
            "gap_ref_minus_v4max": ref_pts - v4_max,
        }

    SUMMARY.write_text(json.dumps(summary, indent=2, sort_keys=True))
    n_tot = len(records)
    n_inv = sum(1 for r in records if not r["valid"])
    print(f"\nDONE: {n_tot} runs, {n_inv} invalid. Saved {SUMMARY}", flush=True)


if __name__ == "__main__":
    main()
