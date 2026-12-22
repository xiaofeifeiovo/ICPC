import os,sys,json,pathlib,random,subprocess,concurrent.futures
from pathlib import Path
T=Path(os.environ['TMPDIR'])
sys.path.insert(0,'tmp/v18_plan')
import harness
cases=json.load(open('tmp/v18_plan/data/dev50/manifest.json'))['cases']
random.Random(57).shuffle(cases)
def job(c):
 f=T/c['case']
 out=f.with_suffix('.out')
 rc,to,wall,cpu,mem,err=harness.run_child_with_rusage([str(T/'probe')],c['path'],out,{**os.environ,'FILE18':str(f.with_suffix('.txt'))},10)
 s=subprocess.run(['./local_scorer',c['path'],str(out)],capture_output=True,text=True)
 assert rc==0 and not to and not err and 'valid: yes' in s.stdout
 return dict(case=c['case'],group=c['stratum'],pos=c['pos'],run=f.with_suffix('.txt').exists(),wall=wall,cpu=cpu,score=s.stdout)
subprocess.run([str(T/'probe')],stdin=open(harness.WARMUP_IN),stdout=subprocess.DEVNULL,check=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=2) as ex, (T/'health.jsonl').open('w') as log:
 for j,d in enumerate(ex.map(job,cases)):
  print(json.dumps(d),file=log,flush=True)
  if (j+1)%10==0:print(j+1,flush=True)
