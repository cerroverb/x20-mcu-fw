"""gaps.py BIN INVENTORY: print image areas of 16 bytes or more that are not 0xff and lie in no function body."""
import re
import sys

binf, inventory = sys.argv[1:3]
covered = set()
for line in open(inventory):
    for lo, hi in re.findall(r'\[ram:([0-9a-f]+),ram:([0-9a-f]+)\]', line.split()[1]):
        covered.update(range(int(lo, 16), int(hi, 16) + 1))
image = open(binf, 'rb').read()
start = None
total = 0
for a in range(len(image) + 1):
    inside = a < len(image) and a not in covered and image[a] != 0xff
    if inside and start is None:
        start = a
    elif not inside and start is not None:
        if a - start >= 16:
            print('%#07x %#07x %d' % (start, a, a - start))
            total += a - start
        start = None
print('total', total)
