#!/usr/bin/env python3
"""Parallel benchmark evaluation runner for Codeforces 2291A
(ICPC 2026 Online Challenge 2 - Multi-Agent Collaboration Routing).

Usage:
    python3 bench/run.py <binary> [--workers 4] [--timeout 8.0] [--json out.json] [--compare prev.json]
"""

from __future__ import annotations

import argparse
import concurrent.futures
import datetime as dt
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Any

BENCH_DIR = Path(__file__).resolve().parent
ROOT_DIR = BENCH_DIR.parent
MANIFEST_PATH = BENCH_DIR / "manifest.json"
DEFAULT_SCORER = ROOT_DIR / "local_scorer"
SAMPLES_DIR = ROOT_DIR / "samples"

SLOW_WARN_S = 4.6
CONTEST_TL_S = 5.0


def parse_scorer_output(stdout: str, stderr: str, returncode: int) -> dict[str, Any]:
    res: dict[str, Any] = {
        "valid": False,
        "points": 0.0,
        "cost": None,
        "budget": None,
        "gain": None,
        "risk": None,
        "reason": "",
    }
    for raw_line in stdout.splitlines():
        line = raw_line.strip()
        if not line or ":" not in line:
            continue
        key, val = line.split(":", 1)
        key = key.strip().lower()
        val = val.strip()
        if key == "valid":
            res["valid"] = val == "yes"
        elif key == "reason":
            res["reason"] = val
        elif key == "points":
            try:
                res["points"] = float(val)
            except ValueError:
                res["points"] = 0.0
        elif key == "gain":
            try:
                res["gain"] = float(val)
            except ValueError:
                res["gain"] = None
        elif key == "risk":
            try:
                res["risk"] = float(val)
            except ValueError:
                res["risk"] = None
        elif key == "cost" and "/" in val:
            c_s, b_s = val.split("/", 1)
            try:
                res["cost"] = int(c_s.strip())
                res["budget"] = int(b_s.strip())
            except ValueError:
                pass
    if not res["valid"] and not res["reason"]:
        err = (stderr or "").strip().splitlines()
        res["reason"] = err[0][:120] if err else f"scorer exit {returncode}"
    elif returncode != 0 and res["valid"]:
        res["valid"] = False
        res["points"] = 0.0
        res["reason"] = f"scorer exit {returncode}"
    return res


def load_cases(
    manifest_path: Path, name_filter: str | None, holdout_dir: Path | None = None, *, mixed: bool = False
) -> list[dict[str, Any]]:
    if holdout_dir is not None:
        from gen import build_holdout, build_mixed

        data = {"cases": (build_mixed if mixed else build_holdout)(holdout_dir)}
    else:
        if not manifest_path.is_file():
            raise FileNotFoundError(
                f"Manifest not found at {manifest_path}. Run `python3 bench/gen.py` first."
            )
        data = json.loads(manifest_path.read_text(encoding="utf-8"))
    cases: list[dict[str, Any]] = []

    samples = data.get("samples")
    if samples:
        for s in samples:
            in_path = (BENCH_DIR / s["file"]).resolve()
            cases.append({
                "name": s["name"],
                "family": s.get("family", "sample"),
                "is_sample": True,
                "in_path": in_path,
                "N": s["N"],
                "M": s.get("M"),
                "B": s.get("B"),
                "planted_points": s.get("planted_points"),
                "analytic_ub": s.get("analytic_ub"),
            })
    elif holdout_dir is None:
        for idx in (1, 2):
            in_path = SAMPLES_DIR / f"sample{idx}.in"
            if in_path.is_file():
                hdr = in_path.read_text(encoding="ascii").split()[:3]
                cases.append({
                    "name": f"sample{idx}",
                    "family": "sample",
                    "is_sample": True,
                    "in_path": in_path.resolve(),
                    "N": int(hdr[0]),
                    "M": None,
                    "B": int(hdr[2]),
                    "planted_points": None,
                    "analytic_ub": None,
                })

    for c in data.get("cases", []):
        in_path = ((holdout_dir or BENCH_DIR) / c["file"]).resolve()
        cases.append({
            "name": c["name"],
            "family": c.get("family", "bench"),
            "is_sample": False,
            "in_path": in_path,
            "N": c["N"],
            "M": c.get("M"),
            "B": c.get("B"),
            "planted_points": c.get("planted_points"),
            "analytic_ub": c.get("analytic_ub"),
        })

    if name_filter:
        needle = name_filter.lower()
        cases = [c for c in cases if needle in c["name"].lower() or needle in c["family"].lower()]
    return cases


def resolve_binary(raw: str) -> str:
    p = Path(raw)
    if p.exists():
        rp = p.resolve()
        if rp.is_dir():
            raise IsADirectoryError(f"{rp} is a directory, not an executable")
        return str(rp)
    found = shutil.which(raw)
    if found:
        return found
    raise FileNotFoundError(f"Binary not found: {raw}")


def eval_one(
    case: dict[str, Any],
    binary: str,
    scorer: str,
    timeout: float,
    tmp_dir: Path,
) -> dict[str, Any]:
    name = case["name"]
    in_path: Path = case["in_path"]
    out_path = tmp_dir / f"{name}.out"
    result: dict[str, Any] = {
        "name": name,
        "family": case["family"],
        "is_sample": case["is_sample"],
        "N": case["N"],
        "budget": case["B"],
        "planted_points": case["planted_points"],
        "analytic_ub": case["analytic_ub"],
        "valid": False,
        "status": "ERR",
        "points": 0.0,
        "cost": None,
        "gain": None,
        "risk": None,
        "time_s": 0.0,
        "returncode": None,
        "reason": "",
    }

    if not in_path.is_file():
        result["reason"] = f"missing input file: {in_path}"
        return result

    t0 = time.perf_counter()
    try:
        with in_path.open("rb") as fin, out_path.open("wb") as fout:
            proc = subprocess.run(
                [binary],
                stdin=fin,
                stdout=fout,
                stderr=subprocess.PIPE,
                timeout=timeout,
                check=False,
            )
    except subprocess.TimeoutExpired:
        result["time_s"] = time.perf_counter() - t0
        result["status"] = "TLE"
        result["reason"] = f"timeout (>{timeout:.2f}s)"
        return result
    except OSError as exc:
        result["time_s"] = time.perf_counter() - t0
        result["status"] = "RE"
        result["reason"] = f"exec error: {exc}"
        return result

    elapsed = time.perf_counter() - t0
    result["time_s"] = elapsed
    result["returncode"] = proc.returncode

    if proc.returncode != 0:
        err_lines = proc.stderr.decode("utf-8", errors="replace").strip().splitlines()
        detail = f": {err_lines[0][:100]}" if err_lines else ""
        result["status"] = "RE"
        result["reason"] = f"exit {proc.returncode}{detail}"
        return result

    sc = subprocess.run(
        [scorer, str(in_path), str(out_path)],
        capture_output=True,
        text=True,
        check=False,
    )
    parsed = parse_scorer_output(sc.stdout, sc.stderr, sc.returncode)
    result["valid"] = parsed["valid"]
    result["points"] = parsed["points"]
    result["cost"] = parsed["cost"]
    if parsed["budget"] is not None:
        result["budget"] = parsed["budget"]
    result["gain"] = parsed["gain"]
    result["risk"] = parsed["risk"]
    result["reason"] = parsed["reason"]

    if not parsed["valid"]:
        result["status"] = "INV"
        result["points"] = 0.0
    elif elapsed > CONTEST_TL_S:
        result["status"] = ">5s!"
    elif elapsed > SLOW_WARN_S:
        result["status"] = "SLOW"
    else:
        result["status"] = "OK"
    return result


def load_compare(path: Path) -> dict[str, dict[str, Any]]:
    raw = json.loads(path.read_text(encoding="utf-8"))
    items = raw["cases"] if isinstance(raw, dict) and "cases" in raw else raw
    out: dict[str, dict[str, Any]] = {}
    if isinstance(items, dict):
        for k, v in items.items():
            out[str(k)] = v
    elif isinstance(items, list):
        for item in items:
            if isinstance(item, dict) and "name" in item:
                out[str(item["name"])] = item
    return out


def summarize(rows: list[dict[str, Any]], prev_map: dict[str, dict[str, Any]] | None) -> dict[str, Any]:
    total = len(rows)
    valid = sum(1 for r in rows if r["valid"])
    slow = sum(1 for r in rows if r["time_s"] > SLOW_WARN_S)
    over5 = sum(1 for r in rows if r["time_s"] > CONTEST_TL_S)
    pts_sum = sum(r["points"] for r in rows)
    pts_mean = pts_sum / total if total else 0.0
    times = [r["time_s"] for r in rows]
    max_t = max(times) if times else 0.0
    mean_t = sum(times) / total if total else 0.0

    planted_rows = [r for r in rows if r["planted_points"] is not None]
    planted_sum = sum(float(r["planted_points"]) for r in planted_rows)
    planted_delta = sum(r["points"] - float(r["planted_points"]) for r in planted_rows)
    beat_p = sum(1 for r in planted_rows if r["points"] > float(r["planted_points"]) + 1e-7)
    tie_p = sum(1 for r in planted_rows if abs(r["points"] - float(r["planted_points"])) <= 1e-7)
    lose_p = len(planted_rows) - beat_p - tie_p

    ub_rows = [r for r in rows if r["analytic_ub"] is not None]
    ub_sum = sum(float(r["analytic_ub"]) for r in ub_rows) if (total > 0 and len(ub_rows) == total) else None

    s: dict[str, Any] = {
        "count": total,
        "valid": valid,
        "invalid": total - valid,
        "slow_gt_4_6s": slow,
        "over_5_0s": over5,
        "points_sum": pts_sum,
        "points_mean": pts_mean,
        "max_time_s": max_t,
        "mean_time_s": mean_t,
        "planted_sum": planted_sum,
        "vs_planted_sum": planted_delta,
        "vs_planted_wtl": [beat_p, tie_p, lose_p],
        "ub_sum": ub_sum,
    }
    if prev_map is not None:
        matched = [r for r in rows if r["name"] in prev_map]
        prev_sum = sum(float(prev_map[r["name"]].get("points", 0.0)) for r in matched)
        cur_sum = sum(r["points"] for r in matched)
        wins = sum(1 for r in matched if r["points"] > float(prev_map[r["name"]].get("points", 0.0)) + 1e-7)
        ties = sum(1 for r in matched if abs(r["points"] - float(prev_map[r["name"]].get("points", 0.0))) <= 1e-7)
        losses = len(matched) - wins - ties
        s["compare_matched"] = len(matched)
        s["compare_prev_sum"] = prev_sum
        s["compare_delta_sum"] = cur_sum - prev_sum
        s["compare_wtl"] = [wins, ties, losses]
    return s


def fmt_signed(val: float | None, width: int = 9, prec: int = 4) -> str:
    if val is None:
        return f"{'-':>{width}}"
    return f"{val:>+{width}.{prec}f}"


def fmt_opt(val: float | None, width: int = 9, prec: int = 4) -> str:
    if val is None:
        return f"{'-':>{width}}"
    return f"{val:>{width}.{prec}f}"


def main() -> int:
    ap = argparse.ArgumentParser(description="Parallel benchmark runner for CF 2291A.")
    ap.add_argument("binary", help="Path to compiled solver executable.")
    ap.add_argument("--workers", type=int, default=4, help="Parallel worker threads (default: 4).")
    ap.add_argument("--timeout", type=float, default=8.0, help="Per-case wall timeout in seconds (default: 8.0).")
    ap.add_argument("--json", dest="json_out", default=None, help="Write detailed JSON results to path.")
    ap.add_argument("--compare", dest="compare_in", default=None, help="Compare against a prior --json result file.")
    ap.add_argument("--filter", dest="name_filter", default=None, help="Only run cases matching substring.")
    suites = ap.add_mutually_exclusive_group()
    suites.add_argument("--holdout", action="store_true", help="Generate and score 30 extra cases in tmp/ (requires NumPy).")
    suites.add_argument("--mixed", action="store_true", help="Generate and score 25 mixed cases in tmp/ (requires NumPy).")
    ap.add_argument("--scorer", default=str(DEFAULT_SCORER), help="Path to local_scorer binary.")
    args = ap.parse_args()

    try:
        binary = resolve_binary(args.binary)
    except (FileNotFoundError, IsADirectoryError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2

    scorer = Path(args.scorer).resolve()
    if not scorer.is_file():
        print(f"ERROR: local_scorer not found at {scorer}", file=sys.stderr)
        return 2

    prev_map: dict[str, dict[str, Any]] | None = None
    if args.compare_in:
        cp = Path(args.compare_in)
        if not cp.is_file():
            print(f"ERROR: compare file not found: {cp}", file=sys.stderr)
            return 2
        prev_map = load_compare(cp)

    tmp_root = ROOT_DIR / "tmp"
    tmp_root.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="icpc_run_", dir=tmp_root) as td:
        tmp_dir = Path(td)
        try:
            generated = tmp_dir if args.holdout or args.mixed else None
            cases = load_cases(MANIFEST_PATH, args.name_filter, generated, mixed=args.mixed)
        except FileNotFoundError as exc:
            print(f"ERROR: {exc}", file=sys.stderr)
            return 2
        if not cases:
            print("No matching cases to run.", file=sys.stderr)
            return 1
        workers = max(1, min(args.workers, len(cases)))
        t_wall0 = time.perf_counter()
        results_by_idx: list[dict[str, Any] | None] = [None] * len(cases)
        with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
            fut_map = {
                ex.submit(eval_one, c, binary, str(scorer), args.timeout, tmp_dir): i
                for i, c in enumerate(cases)
            }
            for fut in concurrent.futures.as_completed(fut_map):
                idx = fut_map[fut]
                results_by_idx[idx] = fut.result()

    wall_s = time.perf_counter() - t_wall0
    rows: list[dict[str, Any]] = [r for r in results_by_idx if r is not None]

    has_cmp = prev_map is not None
    if has_cmp:
        header = (
            f"{'Case':<30} {'N':>3} {'St':>4} {'Points':>10} {'Planted':>10} "
            f"{'vsPlant':>9} {'Prev':>10} {'Delta':>9} {'UB':>9} {'Cost/B':>7} "
            f"{'Gain':>8} {'Risk':>6} {'Time':>7}"
        )
    else:
        header = (
            f"{'Case':<30} {'N':>3} {'St':>4} {'Points':>10} {'Planted':>10} "
            f"{'vsPlant':>9} {'UB':>9} {'Cost/B':>7} {'Gain':>8} {'Risk':>6} {'Time':>7}"
        )
    sep = "-" * len(header)
    print(f"Binary: {binary}  |  cases={len(rows)}  workers={workers}  timeout={args.timeout:.1f}s  wall={wall_s:.2f}s")
    if has_cmp:
        print(f"Compare: {args.compare_in}")
    print(header)
    print(sep)

    printed_bench_sep = False
    for r in rows:
        if not r["is_sample"] and not printed_bench_sep and any(x["is_sample"] for x in rows):
            print(sep)
            printed_bench_sep = True

        pp = r["planted_points"]
        vp = (r["points"] - float(pp)) if pp is not None else None
        cb_str = f"{r['cost'] / r['budget']:>7.4f}" if (r["cost"] is not None and r["budget"]) else f"{'-':>7}"
        gain_str = fmt_opt(r["gain"], 8, 1)
        risk_str = fmt_opt(r["risk"], 6, 2)
        if r["time_s"] >= 100.0:
            t_str = f"{r['time_s']:>5.1f}s!"
        elif r["time_s"] > SLOW_WARN_S:
            t_str = f"{r['time_s']:>5.2f}s!"
        else:
            t_str = f"{r['time_s']:>6.3f}s"

        if has_cmp:
            pr = prev_map.get(r["name"]) if prev_map else None
            ppts = float(pr["points"]) if pr is not None else None
            delta = (r["points"] - ppts) if ppts is not None else None
            line = (
                f"{r['name']:<30} {r['N']:>3d} {r['status']:>4} {r['points']:>10.4f} "
                f"{fmt_opt(pp, 10, 4)} {fmt_signed(vp, 9, 4)} {fmt_opt(ppts, 10, 4)} "
                f"{fmt_signed(delta, 9, 4)} {fmt_opt(r['analytic_ub'], 9, 3)} {cb_str} "
                f"{gain_str} {risk_str} {t_str}"
            )
        else:
            line = (
                f"{r['name']:<30} {r['N']:>3d} {r['status']:>4} {r['points']:>10.4f} "
                f"{fmt_opt(pp, 10, 4)} {fmt_signed(vp, 9, 4)} {fmt_opt(r['analytic_ub'], 9, 3)} "
                f"{cb_str} {gain_str} {risk_str} {t_str}"
            )
        print(line)

    print(sep)

    all_sum = summarize(rows, prev_map)
    bench_rows = [r for r in rows if not r["is_sample"]]
    bench_sum = summarize(bench_rows, prev_map) if bench_rows else None

    def print_summary_line(label: str, s: dict[str, Any]) -> None:
        wtl = s["vs_planted_wtl"]
        parts = [
            f"{label:<10}",
            f"valid={s['valid']}/{s['count']}",
            f"sum={s['points_sum']:.4f}",
            f"mean={s['points_mean']:.4f}",
            f"vsPlant={s['vs_planted_sum']:+.4f} ({wtl[0]}W/{wtl[1]}T/{wtl[2]}L)",
        ]
        if s["ub_sum"] is not None:
            parts.append(f"UB={s['ub_sum']:.2f}")
        if has_cmp and s.get("compare_matched", 0) > 0:
            cwtl = s["compare_wtl"]
            parts.append(
                f"vsPrev={s['compare_delta_sum']:+.4f} ({cwtl[0]}W/{cwtl[1]}T/{cwtl[2]}L)"
            )
        parts.append(f"maxT={s['max_time_s']:.3f}s")
        parts.append(f"meanT={s['mean_time_s']:.3f}s")
        if s["slow_gt_4_6s"] > 0:
            parts.append(f"SLOW(>4.6s)={s['slow_gt_4_6s']}")
        print(" | ".join(parts))

    print_summary_line(f"ALL ({all_sum['count']})", all_sum)
    if bench_sum is not None and len(bench_rows) != len(rows):
        print_summary_line(f"BENCH ({bench_sum['count']})", bench_sum)

    bad = [r for r in rows if not r["valid"]]
    slow = [r for r in rows if r["valid"] and r["time_s"] > SLOW_WARN_S]
    if bad:
        print(f"\n[INVALID CASES: {len(bad)}]")
        for r in bad:
            print(f"  - {r['name']}: {r['status']} ({r['time_s']:.3f}s) - {r['reason']}")
    if slow:
        print(f"\n[SLOW CASES (>{SLOW_WARN_S:.1f}s): {len(slow)}]")
        for r in slow:
            tag = "EXCEEDS 5.0s TL" if r["time_s"] > CONTEST_TL_S else "near 5.0s TL"
            print(f"  - {r['name']}: {r['time_s']:.3f}s ({tag})")

    if args.json_out:
        out_p = Path(args.json_out)
        out_p.parent.mkdir(parents=True, exist_ok=True)
        payload = {
            "binary": binary,
            "timestamp": dt.datetime.now(dt.timezone.utc).isoformat(),
            "workers": workers,
            "timeout": args.timeout,
            "wall_time_s": wall_s,
            "compare": args.compare_in,
            "summary": {"all": all_sum, "bench": bench_sum},
            "cases": rows,
        }
        out_p.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")

    return 0 if not bad else 1


if __name__ == "__main__":
    raise SystemExit(main())
