"""compare.py ROUTINE EMU_OUT: compare emulated firmware results with the Python model. Prints mismatches and step stats."""
import re, sys
sys.path.insert(0, '/home/builder/projects/x20-mcu-fw/decomp/model')
import routines
fn = getattr(routines, sys.argv[1])
bad = 0; steps = []
for line in open(sys.argv[2]):
    m = re.match(r'IN (.*) OUT r0=(\d+) steps=(\d+)', line)
    if not m:
        continue
    args = [int(x, 0) for x in m.group(1).split()]
    got = int(m.group(2)); steps.append(int(m.group(3)))
    want = fn(*args) & 0xffffffff
    if got != want:
        bad += 1
        if bad <= 10:
            print('MISMATCH', args, 'firmware', got, 'model', want)
print('%s: %d calls, %d mismatches, steps min %d max %d mean %.1f' % (sys.argv[1], len(steps), bad, min(steps), max(steps), sum(steps) / len(steps)))
