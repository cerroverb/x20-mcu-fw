"""tiers.py INVENTORY DONE_C...: order every function by relevance. Each tier is everything reachable through
calls from its root set that an earlier tier has not claimed. Prints tier, entry, size, status (DONE when the
entry, or a range a-b holding it, appears on a line starting with '/*' in one of the C files, or on a ' *'
continuation line of the C file whose batch lists it), sorted by tier
then address."""
import os
import re
import sys

TIERS = [
    ('boot', lambda a: a < 0x1000),
    ('loader', lambda a: 0x1e000 <= a < 0x20000),
    ('ec-link-i2c', lambda a: a in (0xad1a, 0x4c4e)),
    ('flash-settings', lambda a: a in (0x63ba,)),
    ('interrupts', lambda a: 0x3000 <= a < 0x3b70),
    ('init', lambda a: a in (0x6758, 0x685e)),
    ('main-loop', lambda a: a == 0x248c),
    ('ev6-input-timers', lambda a: a == 0x9302),
    ('ev5-buttons', lambda a: a == 0x881e),
    ('ev0-usb', lambda a: a == 0xd3c6),
    ('ev1-scheduler', lambda a: a == 0x95c4),
    ('ev3', lambda a: a == 0xa298),
    ('keyboard-handlers', lambda a: a in (0xa3f4, 0xa952, 0xa418, 0xa4d2, 0xab22, 0xa51e, 0xabd8, 0xa3e4, 0xc656)),
    ('other-events', lambda a: a in (0x9222, 0x8704, 0x73a0)),
    ('table-targets', lambda a: a in SEEDS),
    ('unreferenced', lambda a: True),
]
inventory = sys.argv[1]
SEEDS = {int(l, 16) for l in open(os.path.join(os.path.dirname(inventory), 'seeds.txt')) if l.strip()}
named, ranges = set(), []
for path in sys.argv[2:]:
    # Grouped stubs are listed on ' *' continuation lines. Those count only for functions of the file's own batch,
    # so a callee merely mentioned in a comment is not marked DONE.
    batch_path = os.path.join(os.path.dirname(inventory), 'batches', os.path.basename(path)[:-2] + '.txt')
    batch = {int(l, 16) for l in open(batch_path) if l.strip()} if os.path.exists(batch_path) else set()
    for line in open(path):
        if line.startswith(' *'):
            named |= {int(a, 16) for a in re.findall(r'0x([0-9a-f]+)', line)} & batch
            continue
        if not line.startswith('/*'):
            continue
        for lo, hi in re.findall(r'0x([0-9a-f]+)-0x([0-9a-f]+)', line):
            ranges.append((int(lo, 16), int(hi, 16)))
        named |= {int(a, 16) for a in re.findall(r'0x([0-9a-f]+)', line)}
size, callees = {}, {}
for line in open(inventory):
    entry = int(line.split()[0].split(':')[-1], 16)
    size[entry] = int(re.search(r'size=(\d+)', line)[1])
    callees[entry] = [int(c, 16) for c in re.findall(r'ram:([0-9a-f]+)', re.search(r'callees=\[(.*?)\]', line)[1])]
done = {a for a in size if a in named or any(lo <= a <= hi for lo, hi in ranges)}
tier_of = {}
for name, is_root in TIERS:
    todo = [a for a in size if is_root(a) and a not in tier_of]
    while todo:
        a = todo.pop()
        if a in tier_of or a not in size:
            continue
        tier_of[a] = name
        todo += callees[a]
order = {name: i for i, (name, _) in enumerate(TIERS)}
for a in sorted(size, key=lambda a: (order[tier_of[a]], a)):
    print('%-17s %#07x %5d %s' % (tier_of[a], a, size[a], 'DONE' if a in done else 'todo'))
