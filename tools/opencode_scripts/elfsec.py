import struct, sys, os

path = sys.argv[1]
data = open(path,'rb').read()
assert data[:4] == b'\x7fELF'
is64 = data[4] == 2
e_shoff = struct.unpack_from('<I', data, 0x20)[0]
e_shentsize = struct.unpack_from('<H', data, 0x2e)[0]
e_shnum = struct.unpack_from('<H', data, 0x30)[0]
e_shstrndx = struct.unpack_from('<H', data, 0x32)[0]
secs = []
for i in range(e_shnum):
    off = e_shoff + i*e_shentsize
    name, typ, flags, addr, offset, size, link, info, align, entsize = struct.unpack_from('<IIIIIIIIII', data, off)
    secs.append(dict(name_off=name, type=typ, flags=flags, addr=addr, offset=offset, size=size, link=link, info=info, entsize=entsize))
shstr = secs[e_shstrndx]
def sname(s):
    o = shstr['offset'] + s['name_off']
    e = data.index(b'\0', o)
    return data[o:e].decode('latin1')
for s in secs:
    s['name'] = sname(s)
os.makedirs('/tmp/opencode/sec', exist_ok=True)
for s in secs:
    if s['type'] == 8:  # NOBITS
        continue
    if not s['name']:
        continue
    out = '/tmp/opencode/sec/' + s['name'].replace('/','_')
    open(out,'wb').write(data[s['offset']:s['offset']+s['size']])
    print(f"{s['name']:24s} addr={s['addr']:08x} off={s['offset']:08x} size={s['size']:9d} -> {out}")
