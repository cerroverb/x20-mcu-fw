"""callgraph.py DIS ROOT...: list functions reachable through jal from the ROOT addresses in an nds32 objdump listing.
Function starts are jal targets and the roots; a function ends at the next start. Prints start, size, callee count."""
import re, sys, bisect
ins = []
for line in open(sys.argv[1]):
    m = re.match(r'\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)\s*\t(\S+)\s*(.*)$', line)
    if m:
        ins.append((int(m.group(1), 16), len(m.group(2).split()), m.group(3), m.group(4)))
roots = [int(a, 16) for a in sys.argv[2:]]
starts = set(roots)
for addr, size, op, args in ins:
    if op == 'jal':
        starts.add(int(args.split()[0], 16))
starts = sorted(starts)
addrs = [i[0] for i in ins]
def body(start):
    end = starts[bisect.bisect_right(starts, start)] if bisect.bisect_right(starts, start) < len(starts) else addrs[-1]
    lo, hi = bisect.bisect_left(addrs, start), bisect.bisect_left(addrs, end)
    return ins[lo:hi], end - start
seen, todo = {}, list(roots)
while todo:
    f = todo.pop()
    if f in seen:
        continue
    code, size = body(f)
    callees = sorted({int(a.split()[0], 16) for _, _, op, a in code if op == 'jal'})
    seen[f] = (size, callees)
    todo.extend(callees)
for f in sorted(seen):
    print('%#07x %5d %2d' % (f, seen[f][0], len(seen[f][1])))
print('functions %d, bytes %d' % (len(seen), sum(s for s, _ in seen.values())), file=sys.stderr)
