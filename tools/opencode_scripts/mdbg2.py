import struct, collections, sys

f = open('/home/battlestation/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56','rb')
d = f.read()
H = {}
names = ["ilineMax","cbLine","cbLineOffset","idnMax","cbDnOffset","ipdMax","cbPdOffset",
         "isymMax","cbSymOffset","ioptMax","cbOptOffset","iauxMax","cbAuxOffset",
         "issMax","cbSsOffset","issExtMax","cbSsExtOffset","ifdMax","cbFdOffset",
         "crfd","cbRfdOffset","iextMax","cbExtOffset"]
for i,n in enumerate(names):
    H[n] = struct.unpack_from('<I', d, 0x36bbac+4+4*i)[0]
print({k:H[k] for k in names})

def s(off):
    e = d.index(b'\0', off)
    return d[off:e].decode('latin1')

# try FDR size 72
for fsz in (72,76):
    ok=0
    for i in range(min(H['ifdMax'],20)):
        o = H['cbFdOffset']+i*fsz
        adr,rss,iss,ivsn,flags,cbLine,cbLineOffset,cbPd,cbPdOffset = struct.unpack_from('<9I', d, o)
        if 0x100000 <= adr <= 0x500000 and cbLine < 0x1000000:
            ok+=1
    print("fdr size",fsz,"plausible",ok)

fsz=72
tot_line=0
files=[]
for i in range(H['ifdMax']):
    o = H['cbFdOffset']+i*fsz
    adr,rss,iss,ivsn,flags,cbLine,cbLineOffset,cbPd,cbPdOffset,cbSym,cbSymOffset,cbOpt,cbOptOffset,cbAux,cbAuxOffset,cbSs,cbSsOffset,cbSsExt = struct.unpack_from('<18I', d, o)
    nm = s(H['cbSsOffset']+iss)
    files.append((nm,adr,rss,cbLine,cbLineOffset,cbPd,cbPdOffset,cbSym,cbSymOffset,cbAux,cbAuxOffset,cbSs,cbSsOffset,cbSsExt))
    tot_line += cbLine
print("total per-FDR cbLine bytes:",tot_line, "entries approx:", tot_line//2)
print("FDR count",len(files))
for x in files[:15]: print(x[0], hex(x[1]), x[2], "cbLine",x[3])
print("...")
import os
os.makedirs('/tmp/opencode',exist_ok=True)
with open('/tmp/opencode/files.txt','w') as g:
    for x in files: g.write(x[0]+"\n")
