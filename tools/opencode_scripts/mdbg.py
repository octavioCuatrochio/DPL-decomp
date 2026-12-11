import struct, sys, collections

d = open('/tmp/opencode/sec/.mdebug','rb').read()
print("size", len(d))
magic, vstamp = struct.unpack_from('<HH', d, 0)
print("magic %#x vstamp %#x" % (magic, vstamp))
names = ["ilineMax","cbLine","cbLineOffset","idnMax","cbDnOffset","ipdMax","cbPdOffset",
         "isymMax","cbSymOffset","ioptMax","cbOptOffset","iauxMax","cbAuxOffset",
         "issMax","cbSsOffset","issExtMax","cbSsExtOffset","ifdMax","cbFdOffset",
         "crfd","cbRfdOffset","iextMax","cbExtOffset"]
h = {}
for i,n in enumerate(names):
    h[n] = struct.unpack_from('<I', d, 4+4*i)[0]
for n in names:
    print(f"  {n:14s} {h[n]:10d} ({h[n]:#x})")
print("FDR size =", h['cbFd']//max(1,h['ifdMax']))
print("PD size  =", h['cbPd']//max(1,h['ipdMax']))
print("SYM size =", h['cbSym']//max(1,h['isymMax']))
print("AUX size =", h['cbAux']//max(1,h['iauxMax']))
print("EXT size =", h['cbExt']//max(1,h['iextMax']))
print("RFD size =", h['cbRfd']//max(1,h['crfd']))
print("first 64 bytes:", d[:64].hex())
