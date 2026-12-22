from pathlib import Path
p=Path(__file__).parent
s=Path('solution_readable.cpp').read_text().splitlines(True)
assert len(s)==2793
def between(a,b): return ''.join(s[a-1:b])
code=between(1,552)+(p/'spatial.inc').read_text()+between(553,562)+'''        double w = e_val(u, v, alpha) - cp * cmix[u][v];
'''+between(564,577)+'''      double w = e_val(a, b, alpha) - cp * cmix[a][b];
      tv.emplace_back(-(usk ? (w - (d ? sdu[a] : sdv[b])) : w), v);
      if (!d) vs.push_back(e_val(a, b, alpha) - cp * meet_cost[a][b]);
'''+between(580,2591)+'''  if (em && has_best && elapsed_sec()<TL*0.65) prepare_mix(cap_add(TL*0.68,0.065));
'''+between(2592,2793)
(p/'solution_readable.cpp').write_text(code)
