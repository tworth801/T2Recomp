# dis.sh addr [lines]
a=$1; cp tr.txt /tmp/tr_d.txt; echo $a >> /tmp/tr_d.txt; ./t2recomp roms /tmp/tr_d.txt /tmp/gd >/dev/null
cat /tmp/gd/t2_code*.cpp | grep -v '^$\|case' | python3 -c "
import sys,re
a=int('$a',16);n=int('${2:-60}');o=0
for l in sys.stdin:
    m=re.search(r'\t[ISJ]\(0x(\w+)u|m_pc = 0x(\w+)u; r\.r_|^L_(\w+):',l)
    if m:
        v=int(next(x for x in m.groups() if x),16)
        if v>=a and not o: o=1
    if o:
        l=re.sub(r'r.m_icount -= \d; |YIELD\(\w+\) ?|if \(r.m_icount <= 0\) return; ?|\{ r.m_pc = \w+; return; \}|r.m_pc = \w+; r\.','',l.rstrip()).replace('ull','').strip()
        if l.startswith('L_'): print(l,end=' '); continue
        print('   ',l); o+=1
        if o>n: break
"
