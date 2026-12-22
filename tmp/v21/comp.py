import sys; sys.path.insert(0,"bench"); sys.dont_write_bytecode=True
from pathlib import Path
import compress as c
src,dst=Path(sys.argv[1]),Path(sys.argv[2])
print(c.compress(src,dst,target_crlf=int(sys.argv[3]) if len(sys.argv)>3 else 62800)); c.verify_bijection(src,dst)
