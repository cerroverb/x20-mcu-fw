"""split.py DIS OUTDIR ADDR...: write each function's listing (from ADDR to next jal-target start) to OUTDIR/fn_<addr>.dis."""
import re,sys,bisect,os
ins=[]
for line in open(sys.argv[1]):
    m=re.match(r'\s*([0-9a-f]+):\t',line)
    if m: ins.append((int(m.group(1),16),line.rstrip('\n')))
outdir=sys.argv[2]; os.makedirs(outdir,exist_ok=True)
targets=set()
for line in open(sys.argv[1]):
    m=re.search(r'\tjal\t0x([0-9a-f]+)',line)
    if m: targets.add(int(m.group(1),16))
starts=sorted(targets|{int(a,16) for a in sys.argv[3:]})
addrs=[i[0] for i in ins]
for a in sys.argv[3:]:
    a=int(a,16); j=bisect.bisect_right(starts,a)
    end=starts[j] if j<len(starts) else addrs[-1]+4
    lo,hi=bisect.bisect_left(addrs,a),bisect.bisect_left(addrs,end)
    with open('%s/fn_%05x.dis'%(outdir,a),'w') as f:
        f.write('\n'.join(l for _,l in ins[lo:hi])+'\n')
    print('fn_%05x.dis %d lines'%(a,hi-lo))
