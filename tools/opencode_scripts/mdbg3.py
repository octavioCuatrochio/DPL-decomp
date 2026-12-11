import struct
d = open('/home/battlestation/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56','rb').read()
H={}
names=["ilineMax","cbLine","cbLineOffset","idnMax","cbDnOffset","ipdMax","cbPdOffset","isymMax","cbSymOffset","ioptMax","cbOptOffset","iauxMax","cbAuxOffset","issMax","cbSsOffset","issExtMax","cbSsExtOffset","ifdMax","cbFdOffset","crfd","cbRfdOffset","iextMax","cbExtOffset"]
for i,n in enumerate(names): H[n]=struct.unpack_from('<I',d,0x36bbac+4+4*i)[0]
F=72
sums=[0]*18
for i in range(H['ifdMax']):
    vals=struct.unpack_from('<18I',d,H['cbFdOffset']+i*F)
    for j,v in enumerate(vals): sums[j]+=v
print("HDRR:", {k:H[k] for k in ['ilineMax','cbLine','ipdMax','isymMax','iauxMax','issMax','ifdMax','iextMax']})
for j,v in enumerate(sums): print("field",j,"sum",v)
