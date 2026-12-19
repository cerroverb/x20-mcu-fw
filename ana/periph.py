"""Count peripheral register addresses built by sethi + offset in an objdump listing."""
import collections, re, sys

SETHI = re.compile(r'sethi\s+\$(r\d+|fp|gp|lp|sp|ta), #0x([0-9a-f]+)')
USE = re.compile(r'\[\$(r\d+|fp|gp|ta) \+ #(-?(?:0x[0-9a-f]+|\d+))\]|(?:ori|addi|addi\.gp)\s+\$\w+, \$(r\d+|fp|gp|ta), #(-?(?:0x)?[0-9a-f]+)')

lines = open(sys.argv[1]).read().splitlines()
hits = collections.Counter()
sites = collections.defaultdict(list)
for i, line in enumerate(lines):
    m = SETHI.search(line)
    if not m:
        continue
    reg, base = m.group(1), int(m.group(2), 16) << 12
    if base < 0xF00000 or base > 0xF0FFFF:
        continue
    for nxt in lines[i + 1:i + 8]:
        for u in USE.finditer(nxt):
            r = u.group(1) or u.group(3)
            off = u.group(2) or u.group(4)
            if r == reg:
                addr = base + int(off, 0)
                hits[addr] += 1
                sites[addr].append(line.split(':')[0].strip())
blocks = collections.Counter()
for a, n in hits.items():
    blocks[a & ~0xFF] += n
for b, n in sorted(blocks.items()):
    print('%08x %4d  %s' % (b, n, ' '.join('%02x' % (a & 0xFF) for a in sorted(x for x in hits if x & ~0xFF == b))))
