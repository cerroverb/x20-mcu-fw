"""Average EmuSession PROF lines over all profiled passes. Args: one or more .out files."""
import collections
import re
import sys

for path in sys.argv[1:]:
    lines = open(path).read().splitlines()
    passes = [int(re.search(r'steps=(\d+)', l)[1]) for l in lines if l.startswith('CALL profile')]
    per_callee = collections.defaultdict(lambda: [0, 0])
    for l in lines:
        m = re.match(r'PROF (\S+) from (\S+) \| steps=(\d+) div=(\d+)', l)
        if m:
            per_callee[(m[1], m[2])][0] += int(m[3])
            per_callee[(m[1], m[2])][1] += int(m[4])
    n = len(passes)
    print(f'{path}: {n} passes, mean {sum(passes) / n:.0f} steps, min {min(passes)}, max {max(passes)}')
    for (callee, site), (steps, divs) in sorted(per_callee.items(), key=lambda kv: -kv[1][0]):
        print(f'  {callee} from {site}: {steps / n:.0f} steps, {divs / n:.1f} div')
