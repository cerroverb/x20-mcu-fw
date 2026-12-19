"""flashrefs.py LISTDIR LO HI: list flash data addresses in [LO, HI) loaded by movi, or built by sethi rX, #hi and
a following addi/ori/load/store with base rX in the same function listing. Prints address, access, function."""
import collections
import glob
import os
import re
import sys

listdir, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
refs = collections.defaultdict(set)
for path in sorted(glob.glob(os.path.join(listdir, 'fn_*.dis'))):
    fn = os.path.basename(path)[3:8]
    base = {}
    for line in open(path):
        parts = line.split('\t')
        if len(parts) < 4:
            continue
        op, args = parts[2].strip(), parts[3].strip()
        m = re.match(r'\$r(\d+), #0x([0-9a-f]+)$', args)
        if op == 'movi' and m and lo <= int(m[2], 16) < hi:
            refs[int(m[2], 16)].add('movi@%s' % fn)
        if op == 'sethi' and m:
            base[m[1]] = int(m[2], 16) << 12
            continue
        m = re.match(r'\$r(\d+), \$r(\d+), #(-?0x[0-9a-f]+|-?\d+)', args)
        if op in ('addi', 'ori') and m and m[2] in base:
            addr = base[m[2]] + int(m[3], 0) if op == 'addi' else base[m[2]] | int(m[3], 0)
            if lo <= addr < hi:
                refs[addr].add('%s@%s' % (op, fn))
        m = re.match(r'\$r\d+, \[\$r(\d+) \+ #(-?0x[0-9a-f]+|-?\d+)\]', args)
        if m and m[1] in base:
            addr = base[m[1]] + int(m[2], 0)
            if lo <= addr < hi:
                refs[addr].add('%s@%s' % (op, fn))
        m = re.match(r'\$r(\d+),', args)
        if m and m[1] in base and op != 'sethi' and not op.startswith('s'):
            del base[m[1]]
for addr in sorted(refs):
    print('%#07x %s' % (addr, ' '.join(sorted(refs[addr]))))
