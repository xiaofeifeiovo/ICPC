import os
from pathlib import Path
T=Path(os.environ['TMPDIR'])
src=Path('solution_readable.cpp').read_text().splitlines()
hook=Path('tmp/v18_plan/frozen/v18_seed.cpp').read_text().splitlines()
assert len(src)==len(hook) and [i+1 for i,(a,b) in enumerate(zip(src,hook)) if a!=b]==[2712]
(T/'base/solution_readable.cpp').write_text('\n'.join(hook)+'\n')
with (T/'tail/solution_readable.cpp').open('w') as f:
 for i,line in enumerate(hook,1):
  if i==2060:
   assert 'bad[rng.ri(min(s, 18))]' in line
   print('''        int slot = rng.ri(min(s, 18)), k = bad[slot];
        if (follow_tail) {
          int p0 = pos[tail18[slot]];
          if (p0 < N) k = p0;
        }
        int x = pi[k]; if (!cand_out_cnt[x]) continue;''',file=f)
  else:
   print(line,file=f)
  if i==2018:
   print('  int tail18[18] = {}; const bool follow_tail = uc && dur > 1.0;',file=f)
  if i==2038:
   print('      if (follow_tail && (i & 16383) == 0) for (int j = 0; j < min(18, vsz(bad)); ++j) tail18[j] = pi[bad[j]];',file=f)
