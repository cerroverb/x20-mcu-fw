"""xref.py DIS ADDR...: list instructions that touch a RAM address through a sethi base register."""
import re, sys

INSN = re.compile(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(.*)')
MEM = re.compile(r'(\S+)\s+(\$\w+), \[(\$\w+) \+ #(0x[0-9a-f]+|-?\d+)\]')
ADDI = re.compile(r'(addi)\s+(\$\w+), (\$\w+), #(0x[0-9a-f]+|-?\d+)')

insns = []
for line in open(sys.argv[1]):
    m = INSN.match(line)
    if m:
        insns.append((int(m.group(1), 16), m.group(2).strip()))
for target in [int(a, 16) for a in sys.argv[2:]]:
    print('==', hex(target))
    for i, (addr, text) in enumerate(insns):
        m = MEM.match(text) or ADDI.match(text)
        if not m or int(m.group(4), 0) != (target & 0xfff if target & 0xfff < 0x800 else None) and int(m.group(4), 0) != target - (target >> 12 << 12):
            continue
        base = m.group(3)
        for j in range(i - 1, max(0, i - 60), -1):
            prev = insns[j][1]
            if re.match(r'sethi\s+' + re.escape(base) + r', #' + hex(target >> 12) + '$', prev):
                print(hex(addr), text)
                break
            if re.match(r'(sethi|movi\w*|mov55|lwi\S*|lbi\S*|addi\S*)\s+' + re.escape(base) + r',', prev):
                break
