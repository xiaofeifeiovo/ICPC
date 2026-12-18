import sys
from pathlib import Path
root = Path('/Users/feifeixiao/Desktop/ICPC'); sys.path.insert(0, str(root / 'bench'))
import compress
src = Path(sys.argv[1]) if len(sys.argv) > 1 else root / 'solution_readable.cpp'
dst = Path(sys.argv[2]) if len(sys.argv) > 2 else root / 'tmp/v13/sol_tmp.cpp'
st = compress.compress(src, dst, target_crlf=62800)
print(st); compress.verify_bijection(src, dst)
