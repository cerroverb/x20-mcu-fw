"""listall.py BIN INVENTORY OUTDIR: write OUTDIR/fn_<addr>.dis for every function in the Ghidra inventory,
disassembled by the nds32 objdump over each address range of the function body."""
import os
import re
import subprocess
import sys

OBJDUMP = 'tools/build/binutils/objdump'
binf, inventory, outdir = sys.argv[1:4]
os.makedirs(outdir, exist_ok=True)
for line in open(inventory):
    entry = int(line.split()[0].split(':')[-1], 16)
    ranges = re.findall(r'\[ram:([0-9a-f]+),ram:([0-9a-f]+)\]', line.split()[1])
    body = []
    for lo, hi in ranges:
        listing = subprocess.run([OBJDUMP, '-D', '-b', 'binary', '-m', 'n1h_v3', '--start-address=0x' + lo,
                                  '--stop-address=%#x' % (int(hi, 16) + 1), binf],
                                 capture_output=True, text=True, check=True).stdout
        body += [l for l in listing.splitlines() if re.match(r'\s*[0-9a-f]+:\t', l)]
    with open(os.path.join(outdir, 'fn_%05x.dis' % entry), 'w') as f:
        f.write('\n'.join(body) + '\n')
