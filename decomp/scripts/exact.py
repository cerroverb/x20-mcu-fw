"""exact.py BIN OBJDUMP OUTDIR SLICEDIR: re-disassemble every function in SLICEDIR (fn_<addr>.dis) from its exact
start address up to the slice end, write OUTDIR/fn_<addr>.dis, and report functions whose instruction stream differs."""
import os, re, subprocess, sys
binf, od, outdir, slicedir = sys.argv[1:5]
os.makedirs(outdir, exist_ok=True)
diff = []
for name in sorted(os.listdir(slicedir)):
    m = re.match(r'fn_([0-9a-f]{5})\.dis$', name)
    if not m:
        continue
    start = int(m.group(1), 16)
    old = [l for l in open(os.path.join(slicedir, name)) if re.match(r'\s*[0-9a-f]+:\t', l)]
    if not old:
        continue
    last = int(old[-1].split(':')[0], 16)
    stop = last + 4
    out = subprocess.run([od, '-b', 'binary', '-m', 'nds32', '-EL', '-D', '--start-address=%#x' % start,
                          '--stop-address=%#x' % stop, binf], capture_output=True, text=True).stdout
    new = [l for l in out.splitlines() if re.match(r'\s*[0-9a-f]+:\t', l)]
    open(os.path.join(outdir, name), 'w').write('\n'.join(new) + '\n')
    oa = [l.split(':')[0].strip() for l in old]
    na = [l.split(':')[0].strip() for l in new]
    if oa[:len(na)] != na[:len(oa)] or (old and old[0].split(':')[0].strip() != '%x' % start):
        diff.append(name)
print('functions with a different instruction stream:', ' '.join(diff) if diff else 'none')
