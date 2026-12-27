"""Generate a patch in a fresh output file without touching the checkout."""
from pathlib import Path
import sys, json, difflib
root=Path(__file__).resolve().parent
base=Path(sys.argv[1])
board=Path("main/boards/waveshare/esp32-s3-epaper-3.97")
patch=[]
def diff(name,before,after):
    path=str(board/name)
    patch.extend(difflib.unified_diff(before.splitlines(True),after.splitlines(True),'a/'+path if before else '/dev/null','b/'+path))
for name,changes in json.loads((root/'changes.json').read_text()).items():
    before=(base/board/name).read_text()
    after=before
    for a,b in changes:
        if after.count(a)!=1:raise ValueError('Source mismatch: '+name)
        after=after.replace(a,b)
    if name=='custom_lcd_display.cc':
        after+='\n#include "wort_ui.inc"\n'
    diff(name,before,after)
for f in sorted((root/'src').glob('wort_*')):
    if (base/board/f.name).exists():raise ValueError('Already exists: '+f.name)
    diff(f.name,'',f.read_text())
with open(sys.argv[2],'x') as out:out.writelines(patch)
