import struct, collections, re, json
p='/home/battlestation/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56'
d=open(p,'rb').read()
base=0x36bbac
H={}
names=["ilineMax","cbLine","cbLineOffset","idnMax","cbDnOffset","ipdMax","cbPdOffset","isymMax","cbSymOffset","ioptMax","cbOptOffset","iauxMax","cbAuxOffset","issMax","cbSsOffset","issExtMax","cbSsExtOffset","ifdMax","cbFdOffset","crfd","cbRfdOffset","iextMax","cbExtOffset"]
for i,n in enumerate(names): H[n]=struct.unpack_from('<I',d,base+4+4*i)[0]
ss=H['cbSsOffset']
def s(off):
    e=d.index(b'\0',off); return d[off:e].decode('latin1')
N=H['isymMax']
hist=collections.Counter(); schist=collections.Counter()
funcs=[]; texts=[]; other=[]
for i in range(N):
    o=H['cbSymOffset']+i*12
    iss,val,st,sc,res,idx=struct.unpack_from('<IIBBBB',d,o)
    hist[st]+=1; schist[(st,sc)]+=1
    if iss>=H['issMax']:
        continue
    nm=s(ss+iss)
    if st==0 and nm:
        texts.append((i,val,nm))
    elif 0x100000<=val<0x3e0000 and nm:
        funcs.append((i,val,st,sc,idx,nm))
    elif nm and st:
        other.append((i,val,st,sc,idx,nm))
print("isymMax",N)
print("st hist:",hist.most_common(20))
print("text-chunk symbols:",len(texts),"func-ish:",len(funcs),"other named:",len(other))
print("\n-- text chunk samples around function-looking entries --")
for t in texts[:3]: print(t[0],repr(t[2])[:120])
# find entries containing ':F' (function type) or 'f(' 
fn=[t for t in texts if re.search(r':[Ff]\(', t[2])]
print("function-type strings:",len(fn))
for t in fn[:10]: print(t[0],repr(t[2])[:160])
print("\n-- func-ish named symbols with st != 0 --")
for f in funcs[:15]: print(f[0],hex(f[1]),hex(f[2]),hex(f[3]),f[4],repr(f[5])[:100])
print("\n-- other --")
for f in other[:15]: print(f[0],hex(f[1]),hex(f[2]),hex(f[3]),f[4],repr(f[5])[:100])
json.dump({'H':H},open('/tmp/opencode/hdr.json','w'))
