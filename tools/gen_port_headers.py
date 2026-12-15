#!/usr/bin/env python3
"""Generate a compilable C++ view of the PS2 debug info, for the PC port.

  port/include/dpl.h   every type, method declaration, global and free-function prototype
  src/<file>           one skeleton per game source file (triage buckets auto/vecmath/manual/
                       broken), with a correct empty definition for each function

Names: C++ can't express everything STABS has (templates without template code, nested types
without their parent), so every *type* name is flattened to one identifier:
  A::B -> A__B,  CAutoPtr<CMenuScreen,int> -> CAutoPtr_CMenuScreen_int_
Free functions in namespaces are flattened the same way. Methods stay methods of their
(flattened) class. Original names are kept in comments.

Usage: gen_port_headers.py [--skeletons [--refresh-autoport-skel]]   (skeletons only overwrite files still marked
                                            '// STATUS: NOT STARTED')
"""
import collections, csv, json, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import physics_layouts as PL  # noqa: E402  (hand-checked physics middleware layouts)

ROOT = os.environ.get("DPL_ROOT") or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT_H = os.path.join(ROOT, "port/include/dpl.h")
GAME_BUCKETS = {"auto", "vecmath", "manual", "broken"}
EXTRA_BUCKETS = {"platform"}    # engine / platform layer: skeletons too (port/extra_files.tsv)

KEYWORDS = set("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char char16_t
char32_t class compl const constexpr const_cast continue decltype default delete do double
dynamic_cast else enum explicit export extern false float for friend goto if inline int long
mutable namespace new noexcept not not_eq nullptr operator or or_eq private protected public
register reinterpret_cast return short signed sizeof static static_assert static_cast struct
switch template this thread_local throw true try typedef typeid typename union unsigned using
virtual void volatile wchar_t while xor xor_eq NULL TRUE FALSE min max abs""".split())

# Names the PC system headers define: the PS2 (newlib) versions are not emitted.
SYS_TYPES = {"_IO_FILE", "_IO_cookie_io_functions_t", "tm", "_G_fpos_t", "daddr_t", "dev_t", "fd_mask",
             "fpos_t", "gid_t", "ino_t", "key_t", "nlink_t", "u_long", "uid_t", "u_int", "u_short", "u_char",
             "caddr_t", "mode_t", "pid_t", "timeval", "timespec", "fd_set", "div_t", "ldiv_t",
             "sigset_t", "clock_t", "suseconds_t"}

STD_NAMES = {"size_t", "ssize_t", "ptrdiff_t", "wchar_t", "va_list", "__gnuc_va_list", "FILE", "off_t",
             "int8_t", "int16_t", "int32_t", "int64_t", "uint8_t", "uint16_t", "uint32_t", "uint64_t",
             "intptr_t", "uintptr_t", "__builtin_va_list", "time_t", "clock_t"}

BUILTIN = {
    "int": "int", "char": "char", "unsigned int": "unsigned int", "short int": "short",
    "short unsigned int": "unsigned short", "unsigned char": "unsigned char", "signed char": "signed char",
    "float": "float", "double": "double", "long double": "double", "long int": "long",
    "long unsigned int": "unsigned long", "bool": "bool", "void": "void", "__wchar_t": "int",
    "complex float": "float", "complex double": "double", "complex long double": "double",
    "__int128_t": "__int128", "__uint128_t": "unsigned __int128",
}


def split_top(s, sep="::"):
    """Split at top-level separators (not inside <> or ())."""
    out, depth, cur, i = [], 0, "", 0
    while i < len(s):
        c = s[i]
        if c in "<(":
            depth += 1
        elif c in ">)":
            depth -= 1
        if depth == 0 and s.startswith(sep, i):
            out.append(cur); cur = ""; i += len(sep); continue
        cur += c; i += 1
    out.append(cur)
    return out


def strip_targs(s):
    """'operator()<X>' -> 'operator()', 'foo<int>' -> 'foo'; leaves 'operator<' alone."""
    if not s.endswith(">") or s.endswith("operator>") or s.endswith("operator>>"):
        return s
    depth = 0
    for i in range(len(s) - 1, -1, -1):
        depth += {">": 1, "<": -1}.get(s[i], 0)
        if depth == 0:
            head = s[:i]
            return head if head and not head.endswith("operator") and not head.endswith("operator<") else s
    return s


GHIDRA_H = os.path.join(os.environ.get("AUTOPORT_ROUND") or os.path.join(ROOT, "work/round8"), "ghidra_export/dpl.h")
GHIDRA_SCALARS = {"float": ("float", 4), "int": ("int", 4), "uint": ("unsigned int", 4), "short": ("short", 2),
                  "ushort": ("unsigned short", 2), "char": ("char", 1), "uchar": ("unsigned char", 1),
                  "byte": ("unsigned char", 1), "bool": ("bool", 1), "undefined": ("uint8_t", 1),
                  "undefined1": ("uint8_t", 1), "undefined2": ("uint16_t", 2), "undefined4": ("uint32_t", 4),
                  "undefined8": ("uint64_t", 8), "longlong": ("long long", 8), "ulonglong": ("unsigned long long", 8),
                  "PHint": ("int", 4), "PHreal": ("float", 4), "MAreal": ("float", 4)}


def ghidra_opaque_layouts(names, struct_cname):
    """Layouts Ghidra inferred for types STABS only forward-declares (the physics middleware: OBobject, DYdynamics,
    ...), from the round 8 whole-program export: {name: (size, [(offset, decl)])}. Field names stay Ghidra's
    ('field_0x1c': the PS2 offset), which is what the decompiled code uses. A pointer to a type dpl.h has no struct
    for becomes 'void *'; a field of any other type is left out (its offset stays unused)."""
    if not os.path.exists(GHIDRA_H):
        return {}
    text = open(GHIDRA_H, errors="replace").read()
    out = {}
    for m in re.finditer(r"^struct (\w+) \{[^\n]*\n(.*?)^\};", text, re.M | re.S):
        n = m.group(1)
        if n not in names:
            continue
        fields, end = [], 0
        for fm in re.finditer(r"^\s+(?:struct )?(\w+)\s*(\**)\s*(field\d*_0x([0-9a-f]+))(\[\d+\])?;", m.group(2), re.M):
            t, stars, fname, off, arr = fm.group(1), fm.group(2), fm.group(3), int(fm.group(4), 16), fm.group(5) or ""
            if stars:
                if t in GHIDRA_SCALARS:
                    decl, size = f"{GHIDRA_SCALARS[t][0]} {stars}{fname}", 4
                elif t in struct_cname:
                    decl, size = f"struct {struct_cname[t]} {stars}{fname}", 4
                else:
                    decl, size = f"void *{fname}", 4
            elif t in GHIDRA_SCALARS:
                decl, size = f"{GHIDRA_SCALARS[t][0]} {fname}", GHIDRA_SCALARS[t][1]
            else:
                continue
            k = int(arr[1:-1]) if arr else 1
            fields.append((off, decl + arr))
            end = max(end, off + size * k)
        # hand-checked pointer slots (physics_layouts.FIELD_FIXES) replace whatever Ghidra put at their bytes
        for off, decl, size in PL.FIELD_FIXES.get(n, []):
            fields = [(o, d) for o, d in fields if not (off <= o < off + size)]
            fields.append((off, decl))
            end = max(end, off + size)
        fields.sort()
        # only a layout with a real typed field: one of filler bytes alone ('undefined field0_0x0' in an enum
        # STABS only forward-declares) says nothing, and such types are used by value as enums
        if any(not d.startswith(("uint8_t ", "uint16_t ", "uint32_t ", "uint64_t ")) for _, d in fields):
            out[n] = (end, fields)
    return out


def flat(s):
    s = s.strip().replace("::", "__")
    s = re.sub(r"[^A-Za-z0-9_]", "_", s)
    if not s or s[0].isdigit():
        s = "_" + s
    return s + "_" if s in KEYWORDS else s


def ident(s):
    s = re.sub(r"[^A-Za-z0-9_]", "_", s or "")
    if not s or s[0].isdigit():
        s = "_" + s
    return s + "_" if s in KEYWORDS else s


# Types STABS only forward-declares but the code uses by value: layouts read off the code that uses them.
# name -> (PS2 size, [(PS2 offset, declaration)]). Pointers to interfaces are forward-declared before use.
OPAQUE_LAYOUTS = {
    # CTaskManager::AddTask / Step (0x2bc410, 0x2bc640): task, its parameter, the parameter word, adopt flag
    "STask": (0x10, [(0x0, "struct ITask *pTask"), (0x4, "struct ITaskParam *pParam"),
                                   (0x8, "uint32_t uParam"), (0xc, "bool bAdopt")]),
    # CSoundChannel::m_PL2Volumes[360] / m_StereoVolumes[181] (ChannelPS2 0x2ace4c: lwc1 0/4 of entry*8)
    # CMusic::QueueRequest 0x2aaeb0: sw cmd 0 / arg1 4 / arg2 8, sb 0 at 0xc and 0xd, copied as 16 bytes
    "REQUEST": (0x10, [(0x0, "uint32_t cmd"), (0x4, "uint32_t arg1"), (0x8, "uint32_t arg2"),
                       (0xc, "bool bIssued"), (0xd, "bool bDone")]),
    "VolumeTable": (0x8, [(0x0, "float left"), (0x4, "float right")]),
}


# Interface virtuals STABS lists without parameters and that no class with a body implements: the
# signature read off the asm of the callers. key -> [(name, 'type name, ...', return type)]
MANUAL_VIRTUALS = {
    # CTargetManager::Draw 0x18e810: vtable slot 4 called with the viewport CAutoPtr in $5
    "ITarget": [("Draw", "struct CAutoPtr_IViewport_Draw_int_ piViewport", "void")],
    # CRuntimeModelModule::Draw 0x2c5c60 passes itself ($5 = this): the implementations are
    # CProjectedMeshManager / CWaterManager::Draw(CAutoPtr<IRuntimeModelModule>) const (their other Draw
    # overloads are not virtual)
    "IDrawToRuntimeModelModule": [("Draw", "struct CAutoPtr_const_IRuntimeModelModule_int_ piModule", "void")],   # const: as the implementations
    # CPS2ModelContainer::Draw(void *) 0x2c6530 passes the model container itself: the implementations are
    # CRuntimeModelModule / CFlareManager / cBlobShadows / cHeadLights ::Draw(CAutoPtr<IModelContainer>) const
    # (their Draw(CAutoPtr<IViewport_Draw>) overloads are not virtual)
    "IDrawToModelContainer": [("Draw", "struct CAutoPtr_IModelContainer_int_ piMC", "void")],
}


# Functions whose pointer parameters STABS types as the wrong same-named nested 'Class' and that take the
# mangled name's qualified types instead (fnptr_params). Only these: elsewhere ported code already casts to
# the STABS types (the return types, which mangled names don't carry, are just as wrong).
NESTED_FROM_MANGLED = {"AI::Atlas::Class::import"}
# nested types STABS never names in full (no qualified name: Ghidra's 'Class__8_15720'), identified by the STABS
# parameter that types them (AI::Road::Class::import's trafficLightArray): qualified name -> dpl.h type key
NESTED_ALIASES = {"AI::TrafficLight::Class": "Class__8_15720"}

# Constructors the PS2 build only has inlined (no symbol): the body read off the inlining site. dpl.h name -> text
HAND_CTORS = {
    # CGameState_VEdit::CGameState_VEdit 0x173238: m_GarageCam (+0xa0) gets its vptr, then Initialise(0) is called
    # before the next member's (COneTimeSound) constructor
    "cGarageCamera": "cGarageCamera() { Initialise((eGarages)0); } // inlined on the PS2 (no symbol): 0x173238",
}

# PS2 game data loaded in place (chunk files): the header's 32-bit offsets are relocated to pointers IN PLACE by
# RegisterData (same 4 bytes). They keep that 4-byte form here (uint32_t); ports go through port/include/ps2_data.h
# (dpl_reloc32 / dpl_ptr32). struct name (or the struct holding the anonymous union) -> fields
PS2_DATA_FIELDS = {
    "SDataHeader": {"m_prop", "m_fragment", "m_break_behaviour", "m_mass_properties"},   # PropData 0x15f6a0
    "SPhysicsDataHeader": {"m_model_list"},                                              # 0x15ecf8
    "SInteriorHeader": {"m_room", "m_instance_indices", "m_portal", "m_camera_box"},     # 0x163888
    "RegionDataHeader": {"m_kd_tree"},                                                   # 0x1634e8
    # world chunks relocated in place (found bringing up the PC build: an 8-byte pointer overruns the next field)
    "SuperRegionDataHeader": {"m_model_attractor"}, "ModelAttractor": {"m_attractor"},   # 0x163708
    "QuadTree": {"m_quad_tree", "m_instance"},                                           # SceneDataModule
    "BPstaticsHeader": {"m_PhysicsBPstatics", "m_NonPhysicsBPstatics"},                  # RegionPhysicsData
    "BPstatics": {"m_pStaticsQuadTree", "m_pStaticInstance"},                            # RegionPhysicsData
    "InstanceDataHeader": {"m_instances"},                                               # InstanceData
    "Header": {"m_anim_data"},                                                           # AnimatedObjectData
    # Cities\\AIExport: the AI road network is a raw PS2 memory image relocated in place (Driver4::Class::import)
    "Driver4::Class": "*", "AI::Atlas::Class": "*", "AI::TrafficLight::Junction::Class": "*",
    "SSpoolDataHeader": {"pRegionData", "pInteriorsMap"},          # city index chunk (CitySpoolLoader)
    "SGadgetLookup": {"m_paGadgetLookupData"},                     # gadget chunk, entries follow at +8
    "AnimLib::CAnimClipIndex": {"m_p_Clip"},
    "THeader": "*", "TTree": "*",                                  # terrain height data, relocated in place (0x270220)
    "PHcollisionModel": {"primitives"},                            # phGetModel returns the PS2 16-byte records                       # anim index file, entries from +4 (0x2a79d8)
    # PS2 renderer: model containers, texture containers (TSC) and DMA chains are built / relocated in place in
    # PS2 memory with 32-bit pointers (DMA tags are 16-byte hardware words). "*" = every pointer field, pointer
    # arrays and pointers inside inline structs / unions included.
    "DmaTag": "*", "Model": "*", "Lod": "*", "LodInstance": "*", "SubModel": "*", "PS2ModelContainerData": "*",
    "ShadowModel": "*", "ParticleModel": "*", "RuntimeModel": "*", "Material": "*", "Substance": "*",
    "Texture": "*", "SubstanceReference": "*", "TextureReference": "*",
    "SGameOverlayText": {"pString"},                               # OVERLAY file records (COverlays::AreYouDoneYet)
    # SIF RPC data shared with the IOP sound module (PS2 layout, IOP addresses): the music status reply and the
    # movie's IOP-to-IOP copy request (CMusic::Step, CMovie::Step)
    "XAStatus": {"pIOPBuffer"}, "RPCMemCopyInfo": {"pSrc", "pDest"},
}

# Types the PS2 compiler aligned past their fields' alignment (an __attribute__((aligned)) STABS drops), where the
# PS2 size matters on PC: arrays of them read from files. alignas restores the PS2 sizeof.
PS2_ALIGN = {
    "SGameOverlaySpec": 16,                                        # 0x68 of fields, 0x70 per OVERLAY file record
}

# element type of a converted pointer array: unsigned int (STABS builtin of file 674)
PS2_U32_ELEMENT = {"descriptor": "type_name", "source": "reference", "type_name": "unsigned int",
                   "referenced_file_index": 674, "referenced_stabs_type_number": 4}

# First-use guards func_statics() can't pair (the static is a GLOBAL '<func>.0$name' symbol, the guard a
# LOCAL '_$tmp_<k>.<N>' with an unrelated number): (dpl.h name, PS2 address, comment)
HAND_STATIC_GUARDS = [
    # ri_detail::crc2<void> 0x3b0478 builds its CrcTable s_table on first use (lw/sw 0x475458)
    ("_Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui_0_s_table__guard", 0x475458,
     "first-use guard of ri_detail::crc2<void>'s s_table (ELF _$tmp_1.7546)"),
]


def gcc2_class_mangle(q):
    """GCC 2 mangled name of a (qualified, template) class whose template arguments are class types:
    'fuz_detail::event::list_entry<SReleaseStateEvent>' -> 'Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent'.
    None when something else is in it."""
    def comp(c):
        c = c.strip()
        if "<" not in c:
            return f"{len(c)}{c}" if re.fullmatch(r"[A-Za-z_]\w*", c) else None
        if not c.endswith(">"):
            return None
        base, args = c[:c.index("<")], split_top(c[c.index("<") + 1:-1], ",")
        if not re.fullmatch(r"[A-Za-z_]\w*", base):
            return None
        out = f"t{len(base)}{base}{len(args)}"
        for a in args:
            m = name(a.strip())
            if m is None:
                return None
            out += "Z" + m
        return out

    def name(n):
        parts = split_top(n)
        cs = [comp(c) for c in parts]
        if any(c is None for c in cs):
            return None
        return cs[0] if len(cs) == 1 else f"Q{len(cs)}" + "".join(cs) if len(cs) < 10 else None
    return name(q.strip())


class Gen:
    def __init__(self):
        d = json.load(open(os.path.join(ROOT, "work/stabs_fixed.json")))
        self.files, self.T = d["files"], d["deduplicated_types"]
        self.maps = [{int(k): v for k, v in f["stabs_type_number_to_deduplicated_type_index"].items()}
                     for f in self.files]
        self.log = []
        self.load_functions()
        self.pick_types()
        self.dm = self.demangled()
        self.unmangle_names()
        self.type_container_storage()
        self.ps2_inplace_fields()

    def ps2_inplace_fields(self):
        """PS2_DATA_FIELDS: the pointer becomes a 32-bit unsigned field in the type table itself (dpl.h and the
        tester's layouts agree: a 4-byte integer, the PS2 value); 'ps2_inplace' keeps the pointer type for the comment."""
        def wanted(f, owner):
            return PS2_DATA_FIELDS[owner] == "*" or f.get("name") in PS2_DATA_FIELDS[owner]

        def walk(t, owner):
            for f in t.get("fields", []):
                if f.get("descriptor") in ("struct", "union"):     # inline anonymous union / struct
                    walk(f, owner)
                elif f.get("descriptor") == "array" and f.get("storage_class") != "static" and wanted(f, owner):
                    e = f.get("element_type", {})
                    if e.get("descriptor") in ("struct", "union"):          # array of an inline struct
                        walk(e, owner)
                    elif e.get("descriptor") == "pointer":                  # array of pointers -> of 32-bit words
                        txt = self.decl(dict(e), "", None, False).strip()
                        f["element_type"] = dict(PS2_U32_ELEMENT)
                        self.log.append(f"ps2 in-place array: {owner}::{f.get('name')} ({txt}[])")
                elif wanted(f, owner) and f.get("descriptor") == "pointer" \
                        and f.get("size_bits", 32) == 32 and f.get("storage_class") != "static":
                    keep = {k: f[k] for k in ("name", "relative_offset_bytes", "absolute_offset_bytes") if k in f}
                    txt = self.decl(dict(f), "", None, False).strip()
                    f.clear()
                    f.update(keep, descriptor="builtin", name=keep["name"], size_bits=32,
                             **{"class": "32-bit unsigned integer"}, ps2_inplace=txt)
                    self.log.append(f"ps2 in-place field: {owner}::{keep['name']} ({txt})")
        for owner in PS2_DATA_FIELDS:
            # owner: STABS name, or the dpl.h key of a nested type ('Driver4::Class' -> Driver4__Class)
            for i in [i for i, t in enumerate(self.T) if t.get("descriptor") == "struct" and
                      (t.get("name") == owner or self.key_of.get(i) in (owner, flat(owner)))]:
                walk(self.T[i], owner)

    MANGLED = re.compile(r"^[~\w]+__(?:\d|Q\d|C\d|F|H\d)")

    def unmangle_names(self):
        """Ghidra left some names mangled (GCC 2.95 forms its demangler could not read, like the multi-digit
        repeat 'N210_'): 'Initialise__23CLifeInstance_Character7EPlayer...'. Such a method was declared under
        that name with only its named parameters. Take the qualified name from tools/bin/demangle instead
        (work/demangled.json), so it is declared as Class::method with every parameter."""
        for F in self.funcs:
            n = F["name"]
            # template instances: Ghidra puts the return type in the name ("void ParticleEffectData::
            # CreateParticleEffects<fuz::fixed_vector<...> >", "fuz::fixed_list_iterator<...> __upper_bound<...>"):
            # keep what follows the last space outside <...> (not for "operator new" & co.)
            # Only for runtime-bucket files (STL / sce/unknown headers): those were never declared, while ported
            # code already calls the game-file ones by their old flat names (void_FragmentManager...).
            if "<" in n and "operator" not in n and "(" not in n and self.bucket.get(F["file"]) == "runtime":
                depth, cut = 0, -1
                for j, ch in enumerate(n):
                    depth += {"<": 1, ">": -1}.get(ch, 0)
                    if ch == " " and depth == 0:
                        cut = j
                if cut > 0 and n[cut + 1:]:
                    self.log.append(f"return type dropped from name: {n[:80]} -> {n[cut + 1:][:80]}")
                    F["name"] = n = n[cut + 1:]
            if "(" in n or not self.MANGLED.match(n):
                continue
            d = re.sub(r"\s*\[clone.*\]$", "", self.dm.get(F["fn"]["name"]) or "").rstrip()
            if d.endswith(" const"):
                d = d[:-6]
            if not d.endswith(")"):
                continue
            depth = 0
            for j in range(len(d) - 1, -1, -1):
                depth += {")": 1, "(": -1}.get(d[j], 0)
                if depth == 0:
                    break
            q = d[:j].strip()
            if q and "(" not in q:
                self.log.append(f"unmangled name: {n} -> {q}")
                F["name"] = q

    # ---- container storage ------------------------------------------------------------------------
    PS2_SCALAR = {"int": 4, "unsigned int": 4, "long int": 4, "long unsigned int": 4, "short int": 2,
                  "short unsigned int": 2, "char": 1, "unsigned char": 1, "signed char": 1, "bool": 1,
                  "float": 4, "double": 8, "long long": 8, "unsigned long long": 8, "size_t": 4}
    CONTAINERS = ("fixed_vector<", "fuz::fixed_vector<", "fixed_node_allocator<", "fuz::fixed_node_allocator<")

    def ps2_size(self, node):
        """PS2 size in bytes of a type node from dm_node() (None: unknown)."""
        if node.get("descriptor") in ("pointer", "reference"):
            return 4
        n = node.get("type_name") or ""
        if n.split("::")[-1] in OPAQUE_LAYOUTS and n.split("::")[-1] not in self.by_name:
            return OPAQUE_LAYOUTS[n.split("::")[-1]][0]
        if node.get("dm_byval"):
            return None                                  # guessed size: don't build a layout on it
        if n in self.PS2_SCALAR:
            return self.PS2_SCALAR[n]
        k = self.key(node)
        if k in self.by_name:
            t = self.T[self.by_name[k]]
            if t["descriptor"] == "enum":
                return 4
            return t.get("size_bits", 0) // 8 or None
        return None

    def type_container_storage(self):
        """fuz fixed_vector / fixed_node_allocator keep their elements in raw PS2-sized storage: STABS
        says `a4 m_array[K]` (K 4-byte cells = N elements x PS2 element size). On the PC the elements are
        bigger (8-byte pointers), so that storage overflows and can't hold a host pointer. Retype it as N
        real elements (list nodes for the allocator) held in dpl_raw_array<T, N>: PC-sized, never
        constructed or destroyed by the container (like the PS2 storage), and described to the tester
        element by element. Only when N x PS2 element size gives back exactly the STABS byte count;
        otherwise the a4 storage is kept and logged."""
        nodes = {}
        for key in sorted(self.struct_names):
            t = self.T[self.by_name[key]]
            orig = t.get("name") or ""
            if not orig.startswith(self.CONTAINERS) or not orig.endswith(">"):
                continue
            f = next((f for f in t.get("fields", []) if f.get("name") == "m_array" and f.get("descriptor") == "array"
                      and (f["element_type"].get("type_name") in ("a4", "a8", "a16"))), None)
            if f is None:
                continue
            cell = int(f["element_type"]["type_name"][1:])   # storage cell = the element's alignment
            args = [a.strip() for a in split_top(orig[orig.index("<") + 1:-1], ",")]
            try:
                n = int(args[1])
            except (IndexError, ValueError):
                self.log.append(f"container storage kept (no count): {orig}"); continue
            total = f["element_count"] * cell
            elem = self.dm_node(args[0])
            if elem.get("descriptor") == "type_name" and not elem.get("dm_byval"):
                short = split_top(re.sub(r"^const\s+", "", args[0]))[-1]
                cands = [i for i in self.by_name.values() if self.T[i].get("name") == short]
                full = re.sub(r"^const\s+", "", args[0]).strip()
                snode = self.by_name.get(f"fixed_node<{full},fuz::fixed_list_node_pointers>")
                sval = next((x for x in self.T[snode].get("fields", []) if x.get("name") == "value"), None) \
                    if snode is not None else None
                if len(cands) > 1 and full in self.by_name and self.by_name[full] in cands:
                    elem = {"descriptor": "type_name", "type_name": self.key_of[self.by_name[full]]}
                elif len(cands) > 1 and sval is not None and self.key(sval) in self.by_name:
                    # the STABS node type names the element by its type number: no ambiguity
                    elem = {"descriptor": "type_name", "type_name": self.key(sval)}
                elif len(cands) > 1:
                    # nested types share short names ('Element', 'type'...): take the one defined
                    # in the same source files as the container
                    mine = set(t.get("files", []))
                    ranked = sorted(cands, key=lambda i: -len(mine & set(self.T[i].get("files", []))))
                    best = len(mine & set(self.T[ranked[0]].get("files", [])))
                    if not best or best == len(mine & set(self.T[ranked[1]].get("files", []))):
                        self.log.append(f"container storage kept (element type ambiguous): {orig}"); continue
                    elem = {"descriptor": "type_name", "type_name": self.key_of[ranked[0]]}
            es = self.ps2_size(elem)
            if es is None:
                # the element through a typedef (ECharacterType for d4::assets::character::type) or a nested
                # type the demangler can't name: the STABS fixed_node<X,...>::value field names and sizes it
                full = re.sub(r"^const\s+", "", args[0]).strip()
                snode = self.by_name.get(f"fixed_node<{full},fuz::fixed_list_node_pointers>")
                sval = next((x for x in self.T[snode].get("fields", []) if x.get("name") == "value"), None) \
                    if snode is not None else None
                if sval is not None and self.key(sval) in self.by_name and sval.get("size_bits", 0) % 8 == 0 \
                        and sval.get("size_bits", 0):
                    elem = {"descriptor": "type_name", "type_name": self.key(sval)}
                    es = sval["size_bits"] // 8
            if es is None:
                self.log.append(f"container storage kept (element size unknown): {orig}"); continue
            if "allocator" in orig:
                # the game's own node type when STABS has it (the port casts m_next_free to it)
                stabs_node = f"fixed_node<{elem.get('type_name') or args[0]},fuz::fixed_list_node_pointers>"
                nkey = f"fixed_list_node<{elem.get('type_name') or args[0]}>"
                if cell != 4 and stabs_node in self.by_name and self.T[self.by_name[stabs_node]].get("size_bits", 0) // 8 * n == total:
                    nkey = stabs_node
                elif nkey not in nodes and cell != 4:
                    voff = (8 + cell - 1) // cell * cell
                    size = (voff + es + cell - 1) // cell * cell
                    if size * n != total:
                        self.log.append(f"container storage kept (node {size} x {n} != {total}): {orig}"); continue
                    nodes[nkey] = self.add_struct(nkey, size, [
                        {"descriptor": "type_name", "name": "pointers", "relative_offset_bytes": 0,
                         "size_bits": 64, "type_name": self.name_key["fixed_list_node_pointers"]},
                        dict(elem, name="value", relative_offset_bytes=voff, size_bits=es * 8)])
                if nkey not in nodes and nkey not in self.by_name:
                    psz = self.by_name.get(self.name_key.get("fixed_list_node_pointers", ""))
                    if psz is None:
                        self.log.append(f"container storage kept (no fixed_list_node_pointers): {orig}"); continue
                    size = 8 + (es + 3) // 4 * 4
                    if size * n != total:
                        self.log.append(f"container storage kept (node {size} x {n} != {total}): {orig}"); continue
                    nodes[nkey] = self.add_struct(nkey, size, [
                        {"descriptor": "type_name", "name": "pointers", "relative_offset_bytes": 0,
                         "size_bits": 64, "type_name": self.name_key["fixed_list_node_pointers"]},
                        dict(elem, name="value", relative_offset_bytes=8, size_bits=es * 8)])
                size = self.T[self.by_name[nkey]]["size_bits"] // 8
                if size * n != total:
                    self.log.append(f"container storage kept (node {size} x {n} != {total}): {orig}"); continue
                elem = {"descriptor": "type_name", "type_name": nkey}
            elif es * n != total:
                self.log.append(f"container storage kept ({es} x {n} != {total}): {orig}"); continue
            f.clear()
            f.update({"descriptor": "array", "name": "m_array", "relative_offset_bytes": 0,
                      "absolute_offset_bytes": 0, "size_bits": total * 8, "element_type": elem,
                      "element_count": n, "pc_raw": True})
            self.log.append(f"container storage typed: {orig}: {n} x {elem.get('type_name') or args[0]}")

    def add_struct(self, key, size, fields):
        """A struct STABS doesn't have (a template's inner type), visible to dpl.h and the tester like any other."""
        self.T.append({"descriptor": "struct", "name": key, "size_bits": size * 8, "base_classes": [],
                       "fields": fields, "member_functions": []})
        i = len(self.T) - 1
        self.key_of[i] = key
        self.by_name[key] = i
        self.name_key.setdefault(key, key)
        self.cname[key] = flat(key)
        self.struct_names.add(key)
        return i

    # ---- type table -------------------------------------------------------------------------
    def this_index(self, fn):
        for p in fn["type"].get("parameters", []):
            if p.get("name") == "this" and p["type"].get("descriptor") == "pointer":
                vt = p["type"]["value_type"]
                fi, num = vt.get("referenced_file_index"), vt.get("referenced_stabs_type_number")
                if fi is not None:
                    return self.maps[fi].get(num)
        return None

    def pick_types(self):
        """Give every named type entry a key. STABS names nested/namespaced types by their short
        name only (several different 'Class', 'Type', 'Enum'...), so:
          - a struct whose methods we have gets its qualified name from them (AI::Civilian::Journey::Class);
          - other entries sharing a name: the richest keeps the name, the rest get Ghidra's
            'Name__<file>_<stabs type number>' (the same name Ghidra's output uses)."""
        quals = collections.defaultdict(collections.Counter)
        for F in self.funcs:
            idx = self.this_index(F["fn"])
            if idx is not None:
                parts = split_top(re.sub(r"\s*\[clone.*\]$", "", F["name"]))
                if len(parts) > 1:
                    quals[idx]["::".join(parts[:-1])] += 1
        groups = collections.defaultdict(list)
        for i, t in enumerate(self.T):
            k = t["descriptor"]
            if k == "builtin" or not t.get("name") or t["name"] in SYS_TYPES or t["name"] in STD_NAMES:
                continue
            groups[t["name"]].append(i)

        def score(i):
            t = self.T[i]
            return (t["descriptor"] in ("struct", "union", "enum"), len(t.get("fields", [])) * 4 +
                    len(t.get("constants", [])) + len(t.get("member_functions", [])))
        self.key_of, self.name_key, used = {}, {}, set()
        self.name_variants = {}
        for n, idxs in groups.items():
            idxs.sort(key=score, reverse=True)
            for i in idxs:
                q = quals[i].most_common(1)[0][0] if quals.get(i) else None
                if q and q.split("<")[0].endswith(n.split("<")[0]) and q not in used:
                    key = q
                elif n not in used:
                    key = n
                else:
                    t = self.T[i]
                    key = f"{n}__{t.get('files', [0])[0]}_{t.get('stabs_type_number', i)}"
                used.add(key)
                self.key_of[i] = key
                self.name_key.setdefault(n, key)
                self.name_variants.setdefault(n, []).append((key, i))
        self.by_name = {k: i for i, k in self.key_of.items()}
        self.cname, cused = {}, {}
        for n in sorted(self.by_name):
            c = flat(n) if n not in BUILTIN else BUILTIN[n]
            if c in cused and cused[c] != n:
                c2 = c + "_%d" % self.by_name[n]
                self.log.append(f"name clash {n!r} vs {cused[c]!r} -> {c2}")
                c = c2
            cused[c] = n
            self.cname[n] = c
        self.struct_names = {n for n, i in self.by_name.items() if self.T[i]["descriptor"] in ("struct", "union")}
        self.enum_names = {n for n, i in self.by_name.items() if self.T[i]["descriptor"] == "enum"}
        self.typedef_names = {n for n, i in self.by_name.items()
                              if self.T[i]["descriptor"] not in ("struct", "union", "enum")}
        renamed = [(self.T[i]["name"], k) for i, k in self.key_of.items() if k != self.T[i]["name"]]
        self.log += [f"renamed {a!r} -> {b!r}" for a, b in sorted(renamed)]

    def key(self, node):
        """Key of the type a type_name node refers to (None if unknown)."""
        fi, num = node.get("referenced_file_index"), node.get("referenced_stabs_type_number")
        if fi is not None and num is not None:
            idx = self.maps[fi].get(num)
            if idx in self.key_of:
                k = self.key_of[idx]
                # a cross-reference to a nested type by its short name resolves to whichever same-named class
                # the file saw first: inside a template instance whose arguments pick another variant, use that
                base = self.T[idx].get("name") or ""
                if base in getattr(self, "name_variants", {}):
                    hits = self.variant_in_context(base, all_hits=True)
                    # only when STABS' pick is not tied to the owner and exactly one other variant is
                    # and only between instances of one nested template type (same field names: Node / Node__14_*)
                    fn = lambda ix: [f.get("name") for f in self.T[ix].get("fields", [])]
                    if hits and k not in hits and len(hits) == 1 and fn(self.by_name[hits[0]]) == fn(idx):
                        return hits[0]
                return k
        n = node.get("type_name") or ""
        if n in self.by_name and "referenced_file_index" not in node:
            return n
        return self.variant_in_context(n) or self.name_key.get(n)

    def variant_in_context(self, n, all_hits=False):
        """A by-name reference to a nested type several classes define (AISearchAStarClass<Map,State>::Node):
        the variant whose own fields use a type the enclosing struct's name mentions (its template arguments:
        AISearchRouteFinderStateClass picks the RouteFinder Node, not the PathFinder one)."""
        vs = getattr(self, "name_variants", {}).get(n)
        owner = getattr(self, "_body_owner", None)
        if not vs or len(vs) < 2 or not owner or "<" not in owner:
            return None
        def names(t, depth=0):
            out = set()
            if not isinstance(t, dict) or depth > 3:
                return out
            if t.get("type_name"):
                out.add(t["type_name"])
                # follow a reference one class down (FSA_ELEMENT::UserType -> its Node -> its State class)
                fi, num = t.get("referenced_file_index"), t.get("referenced_stabs_type_number")
                ri = self.maps[fi].get(num) if fi is not None and num is not None else None
                if ri is not None and depth < 2 and ri != i:
                    for f2 in self.T[ri].get("fields", []):
                        out |= names(f2, depth + 2)
            for k in ("value_type", "element_type", "type"):
                if k in t:
                    out |= names(t[k], depth + 1)
            return out
        words = set(re.findall(r"[A-Za-z_]\w*", owner))
        hits = []
        for key, i in vs:
            used = set()
            for f in self.T[i].get("fields", []):
                used |= names(f)
            used.discard(n)
            if used & words:
                hits.append((key, used & words))
        if all_hits:
            return [k for k, _ in hits]
        # the one variant tied to the owner's arguments (a name only it uses)
        if len(hits) == 1:
            return hits[0][0]
        if len(hits) > 1:
            excl = [k for k, w in hits if all(not (w <= w2) for k2, w2 in hits if k2 != k)]
            if len(excl) == 1:
                return excl[0]
        return None

    # ---- parameters STABS dropped (unnamed in the source) -------------------------------------------
    DM_BUILTIN = {"long": "long int", "unsigned long": "long unsigned int", "short": "short int",
                  "unsigned short": "short unsigned int", "long long": "long int",
                  "unsigned long long": "long unsigned int", "wchar_t": "__wchar_t", "signed char": "signed char"}

    def demangled(self):
        """Mangled name -> demangled text, cached in work/demangled.json (tools/bin/demangle)."""
        path = os.path.join(ROOT, "work/demangled.json")
        cache = json.load(open(path)) if os.path.exists(path) else {}
        # tools/bin/demangle misreads GCC 2.95's multi-digit repeat 'N<count><index>_' (e.g. N210_: twice type 10)
        # and gives nothing: retry those as the equivalent 'T<index>_' x count
        rep = lambda n: re.sub(r"N(\d)(\d{2,})_", lambda m: ("T" + m.group(2) + "_") * int(m.group(1)), n)
        todo = [F["fn"]["name"] for F in self.funcs if F["fn"]["name"] not in cache
                or (not cache[F["fn"]["name"]] and rep(F["fn"]["name"]) != F["fn"]["name"])]
        if todo:
            import subprocess
            from concurrent.futures import ThreadPoolExecutor
            tool = os.path.join(ROOT, "tools/bin/demangle")
            def run(n):
                out = subprocess.run([tool, n], capture_output=True, text=True).stdout.strip()
                if not out and rep(n) != n:
                    out = subprocess.run([tool, rep(n)], capture_output=True, text=True).stdout.strip()
                return n, out
            with ThreadPoolExecutor(16) as ex:
                for n, out in ex.map(run, todo):
                    cache[n] = out
            json.dump(cache, open(path, "w"))
        return {n: self.const_template_args(n, t) for n, t in cache.items()}

    @staticmethod
    def const_template_args(mangled, text):
        """tools/bin/demangle drops the const of a template argument ('t8CAutoPtr2ZC8IVehicleZi' ->
        'CAutoPtr<IVehicle, int>'): put it back as STABS spells it ('CAutoPtr<const IVehicle, int>'), so an
        unnamed CAutoPtr<const T> parameter types as CAutoPtr_const_T_int_ like the overriding methods
        (IVehicle::VehicleIsInsideTrailer / CATrailer)."""
        if not text:
            return text
        for m in re.finditer(r"ZC(\d+)", mangled):
            ln = int(m.group(1))
            name = mangled[m.end():m.end() + ln]
            if len(name) != ln or not re.fullmatch(r"[A-Za-z_]\w*", name):
                continue
            text = re.sub(r"(?<=[<,] )" + re.escape(name) + r"(?=[,>])|(?<=<)" + re.escape(name) + r"(?=[,>])",
                          "const " + name, text)
        return text

    @staticmethod
    def dm_args(text):
        """'A::f(int, B<C, D> &)' -> ['int', 'B<C, D> &'] (None: can't parse)."""
        text = re.sub(r"\s*\[clone.*\]$", "", text).rstrip()
        if text.endswith(" const"):
            text = text[:-6]
        if not text.endswith(")"):
            return None
        depth = 0
        for j in range(len(text) - 1, -1, -1):
            c = text[j]
            if c == ")":
                depth += 1
            elif c == "(":
                depth -= 1
                if depth == 0:
                    break
        else:
            return None
        inner = text[j + 1:-1].strip()
        if inner in ("", "void"):
            return []
        args = [a.strip() for a in split_top(inner, ",")]
        return [a for a in args if a != "..."]

    def dm_node(self, t):
        """Demangled C++ type text -> a type node decl()/tref() understand."""
        t = t.strip()
        if "(" in t or "[" in t:                         # function pointer / array: keep the bits
            return {"descriptor": "pointer", "value_type": {"descriptor": "type_name", "type_name": "void"}}
        t = re.sub(r"^const\s+", "", t)
        t = re.sub(r"\s+const$", "", t)
        if t.endswith("&"):
            return {"descriptor": "reference", "value_type": self.dm_node(t[:-1])}
        if t.endswith("*"):
            return {"descriptor": "pointer", "value_type": self.dm_node(t[:-1])}
        if t in BUILTIN or t in self.DM_BUILTIN:
            return {"descriptor": "type_name", "type_name": self.DM_BUILTIN.get(t, t)}
        if t in ("unsigned", "signed"):
            return {"descriptor": "type_name", "type_name": "unsigned int" if t == "unsigned" else "int"}
        parts = split_top(t)
        for i in range(len(parts)):                      # most qualified name that is a known key
            for c in ("::".join(parts[i:]),):
                for v in (c, c.replace(", ", ","), c.replace(", ", ",").replace("> >", ">>")):
                    if i == len(parts) - 1 and v in self.name_key and len(parts) > 1 and "<" in parts[-2]:
                        # a nested type of a template instance (AISearchAStarClass<Map,State>::Node): the
                        # variant tied to that instance's arguments, when the short name has several
                        prev = getattr(self, "_body_owner", None)
                        self._body_owner = "::".join(parts[:-1])
                        try:
                            alt = self.variant_in_context(v)
                        finally:
                            self._body_owner = prev
                        if alt:
                            return {"descriptor": "type_name", "type_name": alt}
                    if v in self.by_name:
                        return {"descriptor": "type_name", "type_name": v}
                    if i == len(parts) - 1 and v in self.name_key:
                        if False:
                            prev = getattr(self, "_body_owner", None)
                            self._body_owner = "::".join(parts[:-1])
                            try:
                                alt = self.variant_in_context(v)
                            finally:
                                self._body_owner = prev
                            if alt:
                                return {"descriptor": "type_name", "type_name": alt}
                        return {"descriptor": "type_name", "type_name": self.name_key[v]}
        # a template instance on a const argument STABS never defined (CAutoPtr<const IViewport,int>): the
        # instance on the plain type has the same layout
        if "const " in t:
            return self.dm_node(t.replace("const ", ""))
        # not in STABS (never defined in a file with debug info). Passed by value, so give it its PS2 size:
        # another instance of the same template, or an enum (E...) / 4 bytes.
        name = t.replace(", ", ",")
        if re.match(r"^E[A-Z]", parts[-1]) and "<" not in t:
            return {"descriptor": "type_name", "type_name": "int"}
        size = 4
        if "<" in parts[-1]:
            base = parts[-1].split("<")[0] + "<"
            for k, i in self.by_name.items():
                if split_top(k)[-1].startswith(base) and self.T[i].get("size_bits"):
                    size = self.T[i]["size_bits"] // 8
                    break
        return {"descriptor": "type_name", "type_name": name, "size_bits": size * 8, "dm_byval": True}

    def full_params(self, F, real):
        """STABS lists only named parameters; the mangled name has them all. Returns the complete list,
        the missing ones as {'name': None, 'type': node} at their place."""
        args = self.dm_args(self.dm.get(F["fn"]["name"], ""))
        if args is None or len(args) <= len(real):
            return real
        nodes = [self.dm_node(a) for a in args]
        dstr = [self.decl(n, "", None, False) for n in nodes]
        sstr = [self.decl(p["type"], "", None, False) for p in real]

        SCAL = {"float", "int", "unsignedint", "bool", "char", "unsignedchar", "short", "unsignedshort", "long",
                "unsignedlong", "double", "signedchar"}

        def score(i, j):
            a, b = dstr[i].replace(" ", ""), sstr[j].replace(" ", "")
            if a == b:
                return 3
            base = lambda x: re.sub(r"^(struct|union)", "", x.rstrip("*&")).replace("_const_", "_")
            if base(a) == base(b):
                return 2              # CAutoPtr<const T> (STABS) / CAutoPtr<T> (demangled: const dropped)
            ca, cb = self.canon_ptypes((dstr[i],))[0].replace(" ", ""), self.canon_ptypes((sstr[j],))[0].replace(" ", "")
            if ca == cb:
                return 2
            if (ca in SCAL) != (cb in SCAL):
                return 0              # a float is never a struct (C3rdPersonCamera::Initialise)
            if a.count("*") + a.count("&") == b.count("*") + b.count("&"):
                return 1
            return 0
        m, n = len(args), len(real)
        NEG = -10 ** 9
        best = [[NEG] * (n + 1) for _ in range(m + 1)]      # best[i][j]: first i args, first j stabs params
        best[0][0] = 0
        for i in range(1, m + 1):
            for j in range(0, min(i, n) + 1):
                v = best[i - 1][j]                         # arg i-1 is a dropped parameter
                if j and best[i - 1][j - 1] > NEG:
                    v = max(v, best[i - 1][j - 1] + score(i - 1, j - 1))
                best[i][j] = v
        out, i, j = [], m, n
        while i:
            if j and best[i - 1][j - 1] > NEG and best[i][j] == best[i - 1][j - 1] + score(i - 1, j - 1):
                out.append(real[j - 1]); j -= 1
            else:
                out.append({"descriptor": "variable", "name": None, "type": nodes[i - 1]})
            i -= 1
        out.reverse()
        self.log.append(f"params from mangled name: {F['name']} ({n} -> {m})")
        return out

    def is_bare_fnptr(self, node):
        """STABS function-pointer type with its parameter list lost ('bool (*)()'), directly or via a typedef:
        -> 'direct' / typedef key / None."""
        if node.get("descriptor") == "pointer" and node["value_type"].get("descriptor") == "function_type" \
                and not node["value_type"].get("parameters"):
            return "direct"
        k = self.key(node) if node.get("descriptor") in ("type_name", None) else None
        if k in self.typedef_names:
            t = self.T[self.by_name[k]]
            if t.get("descriptor") == "pointer" and t.get("value_type", {}).get("descriptor") == "function_type" \
                    and not t["value_type"].get("parameters"):
                return k
        return None

    def fnptr_params(self, F, real):
        """STABS writes every function-pointer parameter as 'R (*)()'; the mangled name has the parameter
        types ('bool (*)(AI::Road::Class &)'). Take them from there (a typedef'd one fixes the typedef)."""
        args = self.dm_args(self.dm.get(F["fn"]["name"], "") or "")
        if not args or len(args) != len(real):
            return real
        out = []
        for p, a in zip(real, args):
            # a scalar the mangled name has where STABS has a non-scalar (CFlareManager::DrawFlare's third
            # float, STABS: MAv4ref): the mangled name is what callers pass
            sa = self.canon_ptypes((self.decl(p["type"], "", None, False),))[0]
            if a.strip() == "float" and sa.endswith("&"):
                self.log.append(f"scalar parameter from mangled name: {F['name']}: {sa} -> {a}")
                p = dict(p, type=self.dm_node(a))
            # nested types share short names ('Class'): a STABS pointer/reference to the wrong one
            # (AI::Atlas::Class::import's arrays all typed AI::Road::Class *) -> the mangled name's type
            st, dn = p["type"], self.dm_node(a) if "(" not in a else None
            depth = 0
            while st.get("descriptor") in ("pointer", "reference") and dn and dn.get("descriptor") == st["descriptor"]:
                st, dn, depth = st["value_type"], dn["value_type"], depth + 1
            if F["name"] in NESTED_FROM_MANGLED and depth and dn and dn.get("descriptor") == "type_name" and not dn.get("dm_byval") \
                    and st.get("descriptor") in ("type_name", None):
                sk, dk = self.key(st), dn.get("type_name")
                qa = " ".join(re.sub(r"\bconst\b|[*&]", " ", a).split())
                if qa in NESTED_ALIASES and sk != NESTED_ALIASES[qa] and NESTED_ALIASES[qa] in self.struct_names:
                    dk = qa
                    self.log.append(f"nested type from mangled name: {F['name']}: {sk} -> {dk} ({NESTED_ALIASES[dk]})")
                    node = self.dm_node(a)
                    inner = node
                    while inner.get("descriptor") in ("pointer", "reference"):
                        inner = inner["value_type"]
                    inner["type_name"] = NESTED_ALIASES[dk]
                    p = dict(p, type=node)
                elif sk and dk and sk != dk and dk in self.struct_names and sk in self.struct_names \
                        and split_top(sk)[-1].split("<")[0] == split_top(dk)[-1].split("<")[0] \
                        and "::" in dk:
                    self.log.append(f"nested type from mangled name: {F['name']}: {sk} -> {dk}")
                    p = dict(p, type=self.dm_node(a))
            kind = self.is_bare_fnptr(p["type"]) if "(*)" in a else None
            node = self.dm_type(a) if kind else None
            if node is not None and node["value_type"].get("parameters"):
                if kind == "direct":
                    p = dict(p, type=node)
                    self.log.append(f"function pointer parameter from mangled name: {F['name']}: {a}")
                elif kind not in self.fnptr_typedefs:
                    self.fnptr_typedefs[kind] = node
                    self.log.append(f"function pointer typedef from mangled name: {kind} = {a}")
            out.append(p)
        return out

    def resolve(self, node):
        """type_name node -> dedup type entry (or None)."""
        fi, num = node.get("referenced_file_index"), node.get("referenced_stabs_type_number")
        if fi is None or num is None:
            return None
        idx = self.maps[fi].get(num)
        return self.T[idx] if idx is not None else None

    def tname(self, node):
        """Name a type_name node refers to, as C++."""
        t = self.resolve(node)
        n = node.get("type_name") or ""
        if t is not None and t["descriptor"] == "builtin":
            cls = t.get("class", "")
            if cls.startswith("128-bit"):
                return "unsigned __int128" if "unsigned" in cls or "unsigned" in n else "__int128"
            if cls.startswith("64-bit") and "integer" in cls:
                return "unsigned long long" if "unsigned" in cls else "long long"
            return BUILTIN.get(t["name"], "int")
        if n in SYS_TYPES or n in STD_NAMES:
            return n
        k = self.key(node)
        if k in self.cname:
            return self.cname[k]
        if n in BUILTIN:
            return BUILTIN[n]
        if n not in self.opaque:
            self.opaque[n] = flat(n)
        return self.opaque[n]

    # ---- declarators -----------------------------------------------------------------------
    def decl(self, node, name="", deps=None, byval=True):
        """Render `type name`. deps collects (kind, original-name) needed complete before use."""
        k = node.get("descriptor")
        if k in ("type_name", None) or "type_name" in node and k not in (
                "pointer", "reference", "array", "function_type", "struct", "union", "enum", "bitfield"):
            n = node.get("type_name", "")
            c = self.tname(node)
            n = self.key(node) or n
            if deps is not None and n in self.by_name:
                deps.append((byval, n))
            if (byval or node.get("dm_byval")) and n in self.opaque and node.get("size_bits"):
                self.opaque_size[n] = max(self.opaque_size.get(n, 0), node["size_bits"] // 8)
            if n in self.struct_names and c == self.cname.get(n):
                c = f"{self.T[self.by_name[n]]['descriptor']} {c}"
            return f"{c} {name}".strip()
        if k == "pointer":
            return self.decl(node["value_type"], self.ptr("*", name, node["value_type"]), deps, False)
        if k == "reference":
            vt = node["value_type"]
            if vt.get("descriptor") == "reference":
                vt = vt["value_type"]
            return self.decl(vt, self.ptr("&", name, vt), deps, False)
        if k == "array":
            cnt = node.get("element_count", 0)
            return self.decl(node["element_type"], f"{name}[{cnt if cnt else 1}]", deps, byval)
        if k == "function_type":
            ps = ", ".join(self.decl(p, "", deps, False) for p in node.get("parameters", [])
                           if p.get("descriptor") != "variable" or p.get("name") not in ("this", "__in_chrg"))
            return self.decl(node["return_type"], f"{name}({ps})", deps, False)
        if k == "bitfield":
            return self.decl(node["underlying_type"], name, deps, byval)
        if k in ("struct", "union"):
            body = self.struct_body(node, None, deps)
            if deps is None or not byval:      # parameter/return/pointer: needs a named type
                key = (k, body)
                if key not in self.anon:
                    an = f"dpl_anon_{len(self.anon)}"
                    self.anon[key] = an
                    self.anon_items.append(f"{k} {an} {{\n{body}}};\n")
                return f"{self.anon[key]} {name}".strip()
            return f"{k} {{\n{body}}} {name}".strip()
        if k == "enum":
            return f"int {name}".strip()
        if k == "builtin":
            return f"{BUILTIN.get(node.get('name'), 'int')} {name}".strip()
        self.log.append(f"unknown descriptor {k}")
        return f"int {name}".strip()

    @staticmethod
    def ptr(op, name, inner):
        if inner.get("descriptor") in ("array", "function_type"):
            return f"({op}{name})"
        return f"{op}{name}"

    # ---- structs ---------------------------------------------------------------------------
    def struct_body(self, t, cname, deps, key=None):
        prev = getattr(self, "_body_owner", None)
        self._body_owner = t.get("name") or prev         # an anonymous union: the struct holding it
        try:
            return self._struct_body(t, cname, deps, key)
        finally:
            self._body_owner = prev

    def _struct_body(self, t, cname, deps, key=None):
        owner = self._body_owner
        lines, seen = [], set()
        for f in t.get("fields", []):
            nm = ident(f.get("name") or "")
            if f.get("name") is None or nm == "_":
                nm = f"_anon{f.get('relative_offset_bytes', 0)}"
            if nm.startswith("_vptr"):
                continue
            while nm in seen:
                nm += "_"
            seen.add(nm)
            static = f.get("storage_class") == "static"
            fdeps = []
            d = self.decl(f, nm, fdeps, True)
            sg = self.static_global(key, t, f, nm) if static and cname is not None else None
            if sg:                  # a reference to the PS2 global that holds it (static_member_refs)
                gt = self.global_idents()[sg]          # the global's own type (STABS may size the member [1])
                d = self.decl(gt, f"(&{nm})", None, False)
                self.static_refs.append(f"inline {self.decl(gt, f'(&{cname}::{nm})', None, False)} = {sg};\n")
            if f.get("pc_raw"):                                 # see type_container_storage
                d = f"dpl_raw_array<{self.decl(f['element_type'], '', None, False).strip()}, {f['element_count']}> {nm}"
            if not static and f.get("ps2_inplace"):           # see ps2_inplace_fields
                d = f"uint32_t {nm} /* PS2 in-place {f['ps2_inplace']} (32 bits): ps2_data.h dpl_ptr32 */"
                fdeps = []
            if not static and key and (True, key) in fdeps:
                sz = max(f.get("size_bits", 32) // 8, 1)      # same-name type clash: keep the size
                d = {1: "uint8_t", 2: "uint16_t", 4: "uint32_t", 8: "uint64_t"}.get(sz, f"unsigned char") + f" {nm}" \
                    + ("" if sz in (1, 2, 4, 8) else f"[{sz}]") + " /* type lost: same name as parent */"
                fdeps = []
            if deps is not None and not static:
                deps += fdeps
            if cname is not None and t.get("name") == "type" and len(t.get("fields", [])) == 1 and nm == "a" \
                    and t.get("size_bits", 0) // 8 > 1 and d == "char a":
                # ri type_with_alignment<N>::type: one char aligned to N (GCC attribute STABS drops), the cell
                # of buffer<type, bytes> raw storage (allocator blocks, singleton objects, list iterators).
                # Those hold PC objects (8-byte pointers): a 4-byte cell becomes 8 (storage x2, pointer-aligned)
                n_al = t["size_bits"] // 8
                d = f"alignas({8 if n_al == 4 else n_al}) char a"
                if n_al == 16:
                    # 16-aligned cells: storage x2 too (alignas(16) char a[17] -> 32-byte cell), or a PC object
                    # outgrows its PS2-sized buffer: CContainedNonHamsterObject<CVehicleChaseCamera> is 320
                    # bytes, the PC CVehicleChaseCamera 336, and placement-new overwrote the host's next field
                    d = "alignas(16) char a[17]"
            if cname is not None and nm == "x" and t.get("size_bits", 0) == 32 and len(t.get("fields", [])) == 1 \
                    and re.match(r"buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type, ?4>$", t.get("name") or ""):
                # buffer<impl<4>::type,4> (IterStorage): one 4-byte cell that holds a fuz::fixed_list iterator
                # (the node pointer) on the PS2: a real pointer on the PC, so it is 8 bytes and the tester maps it
                d = "void *x[1]"
            if not static and f.get("descriptor") == "array" and not f.get("element_count") \
                    and f.get("relative_offset_bytes", 0) >= t.get("size_bits", 0) // 8:
                # a zero-length tail (`Lod lod_m[0]`, variable-length header): STABS sizes the struct without it.
                # [0] keeps the PC sizeof equal to the PS2 one (arrays of the struct, sizeof-based offsets)
                d = d.replace(f"{nm}[1]", f"{nm}[0]", 1)
            bits = f" : {f['size_bits']}" if f.get("descriptor") == "bitfield" else ""
            off = f"/* 0x{f.get('relative_offset_bytes', 0):x} */ "
            lines.append(f"\t{off}{'static ' if static else ''}{d}{bits};")
        size = t.get("size_bits", 0) // 8
        if cname is not None and not lines and not t.get("base_classes") and size > 1:
            # STABS has no fields but the PS2 type has a size (e.g. aligned storage cells 'a4'):
            # keep the bytes, or containers built on it lose their storage.
            lines.append(f"\t/* 0x0 */ unsigned char _storage[{size}]; // no fields in STABS")
        if cname is not None:
            ms = self.methods.get(cname, [])
            if cname in HAND_CTORS and not any(m["ctor"] and m["nparams"] == 0 for m in ms):
                lines.append(f"\t{HAND_CTORS[cname]}")
            elif any(m["ctor"] for m in ms) and not any(m["ctor"] and m["nparams"] == 0 for m in ms):
                lines.append(f"\t{cname}() = default; // not in the PS2 build; lets members/derived classes default-construct")
            for m in ms:
                if m["short"] in seen:
                    self.clashed.add((cname, m["short"]))
                    lines.append(f"\t// method clashes with field: {m['proto']}")
                    continue
                lines.append("\t" + m["proto"] + ";")
        return "".join(l + "\n" for l in lines)

    def static_global(self, key, t, f, nm):
        """Static data member X::m: the PS2 keeps it in the global GCC 2 names '_<len>X.m' (dpl.h:
        _<len>X_m, the one the tester knows). Declared as a reference to that global, so X::m works and
        needs no definition. Not for one a ported file defines itself."""
        short = (t.get("name") or "").split("<")[0]
        if "<" in (t.get("name") or "") or "::" in short:
            m = gcc2_class_mangle(key or t.get("name") or "")      # fuz_detail::event::list_entry<X>::end
            g = f"_{m}_{ident(f.get('name') or '')}" if m else None
            if not g or g not in self.global_idents() or f"{self.cname.get(key, '')}::{nm}" in self.src_static_defs():
                return None
            return g
        if not short or not re.fullmatch(r"\w+", short):
            return None
        g = f"_{len(short)}{short}_{ident(f.get('name') or '')}"
        if g not in self.global_idents() or f"{self.cname.get(key, '')}::{nm}" in self.src_static_defs():
            return None
        return g

    def global_idents(self):
        if getattr(self, "_gidents", None) is None:
            from triage import rel_path
            self._gidents = {}
            for f in self.files:
                rp = rel_path(f["relative_path"])
                if self.bucket.get(rp) == "runtime" or rp.startswith("sce/"):
                    continue
                for g in f.get("globals", []):
                    nm = g.get("name", "")
                    if "::" in nm or nm.startswith("_vt$") or nm.startswith("__vt") or "virtual table" in nm:
                        continue
                    self._gidents.setdefault(ident(nm), g["type"])
        return self._gidents

    def src_static_defs(self):
        """'X::m' static data members a src/ file defines at file scope."""
        if getattr(self, "_src_defs", None) is None:
            self._src_defs = set()
            rx = re.compile(r"^[A-Za-z_][\w\s\*&]*?\b(\w+::\w+)\s*(?:\[[^\]]*\]\s*)*(?:=|;|\{)", re.M)
            for dp, _dn, fns in os.walk(os.path.join(ROOT, "src")):
                for fn in fns:
                    try:
                        txt = open(os.path.join(dp, fn), errors="replace").read()
                    except OSError:
                        continue
                    self._src_defs.update(m.group(1) for m in rx.finditer(txt))
        return self._src_defs

    # ---- functions -------------------------------------------------------------------------
    def load_functions(self):
        self.bucket = {r["file"]: r["bucket"] for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_files.csv")))}
        meta = {int(r["address"], 16): r for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_functions.csv")))}
        self.funcs = []
        for fi, f in enumerate(self.files):
            # Functions of a class local to a function body (IVehicle::Draw's sDrawShadowOnly...): the
            # addressed definition is named '<mangled>.<number>' and has an empty type; STABS keeps the
            # real signature on an unaddressed twin named '<mangled>'. Borrow the twin's type.
            twins = {fn["name"]: fn for fn in f["functions"]
                     if not fn.get("address_range") and fn.get("type", {}).get("return_type")}
            for fn in f["functions"]:
                ar = fn.get("address_range")
                if not ar or ar["low"] not in meta:
                    continue
                tw = re.match(r"^(.*)\.\d+$", fn.get("name", ""))
                if (tw and tw.group(1) in twins and not fn["type"].get("parameters")
                        and not fn["type"].get("return_type")):
                    fn = dict(fn, type=twins[tw.group(1)]["type"])
                m = meta[ar["low"]]
                self.funcs.append(dict(addr=ar["low"], name=m["name"], file=m["file"], fn=fn, fi=fi))

    GAME_HEADER = re.compile(r"sce/unknown/(?!src/|include/)[^/]+/")

    def runtime_free(self, F):
        """A free function of the C library / Sony SDK (not declared: the port uses the PC's own). A game file
        STABS filed under sce/unknown/<dir>/ (Network/D4RemoveNetwork.cpp, InitialisationData/vvarslist.cpp)
        and template instances from STL headers are game code."""
        return self.bucket.get(F["file"]) == "runtime" and "<" not in (F.get("name") or "") \
            and not self.GAME_HEADER.match(F["file"] or "")

    def has_virtual_dtor(self, key):
        """STABS names a destructor like the class (no '~'): the virtual member with the class's own name
        (constructors are never virtual). GCC 2 puts it at vtable slot 1 of the class that introduces it."""
        t = self.T[self.by_name[key]]
        short = (t.get("name") or split_top(key)[-1]).split("<")[0]
        short = split_top(short)[-1]
        return any(m.get("modifier") == "virtual" and (m.get("name") or "").split("<")[0] in (short, "~" + short)
                   for m in t.get("member_functions", []))

    def virtual_names(self, sname):  # sname = key
        t = self.T[self.by_name[sname]]
        return {m["name"] for m in t.get("member_functions", []) if m.get("modifier") == "virtual"}

    def bases_of(self, key, seen=None):
        """All base class keys of struct `key`, transitively."""
        seen = set() if seen is None else seen
        for b in self.T[self.by_name[key]].get("base_classes", []):
            bn = self.key(b)
            if bn in self.struct_names and bn != key and bn not in seen:
                seen.add(bn)
                self.bases_of(bn, seen)
        return seen

    STD_CANON = {"uint32_t": "unsigned int", "int32_t": "int", "uint16_t": "unsigned short", "int16_t": "short",
                 "uint8_t": "unsigned char", "int8_t": "signed char", "uint64_t": "unsigned long",
                 "int64_t": "long", "size_t": "unsigned long", "va_list": "char *"}

    def canon_ptypes(self, ptypes):
        """Parameter types with scalar typedefs spelled out (uint32 -> unsigned int): one overload whatever
        typedef its declaration used."""
        if getattr(self, "_td_canon", None) is None:
            self._td_canon = dict(self.STD_CANON)
            for n in self.typedef_names:
                t = self.T[self.by_name[n]]
                if t["descriptor"] == "type_name" and t.get("type_name") != n:
                    try:
                        self._td_canon[self.cname[n]] = self.decl(t, "", None, False)
                    except Exception:
                        pass

        def one(x):
            x = re.sub(r"\b(struct|union|const)\s+", "", x)
            for _ in range(6):
                y = re.sub(r"\b\w+\b", lambda m: self._td_canon.get(m.group(0), m.group(0)), x)
                if y == x:
                    break
                x = y
            return " ".join(x.replace("*", " * ").replace("&", " & ").split())
        return tuple(one(x) for x in ptypes)

    def add_interface_virtuals(self):
        """Declare the virtual methods a class has on the PS2 but no body of its own (pure virtual in an
        interface: IPlayer::GetCharacter, IDataObserver::OnDataEvent...). Methods are otherwise declared
        from function bodies only, so calls through an interface pointer could not be written. STABS keeps
        the method's name, return type and vtable slot but not its parameters: the signature is copied from
        a derived class that implements it (from its mangled name), so the override matches exactly.
        Nothing implements it: not declared (logged). Each gets a weak trapping definition in the tester's
        mocks (PS2: __pure_virtual)."""
        derived = collections.defaultdict(list)
        for k in self.struct_names:
            for b in self.bases_of(k):
                derived[b].append(k)
        self.extra_virtuals = []
        for key in sorted(self.struct_names):
            t, cc = self.T[self.by_name[key]], self.cname[key]
            short_cls = split_top(key)[-1].split("<")[0]
            # by name and parameter count: typedef spellings differ (uint8 / unsigned char) for one type
            have = {(m.get("sname"), m.get("nparams")) for m in self.methods.get(cc, [])}
            have_names = {m.get("sname") for m in self.methods.get(cc, [])}
            have_pt = {(m.get("sname"), self.canon_ptypes(m.get("ptypes") or ())) for m in self.methods.get(cc, [])}
            done = set()
            # hand-checked signatures for slots STABS lost the parameters of and nothing implements
            for sname, ps, rt in MANUAL_VIRTUALS.get(key, []):
                if sname in have_names:
                    continue
                nps = [x for x in ps.split(", ") if x] if ps else []
                proto, qual = f"virtual {rt} {sname}({ps})", f"{rt} {cc}::{sname}({ps})"
                ptypes = tuple(" ".join(x.split()[:-1]) for x in nps)
                have.add((sname, len(nps))); have_names.add(sname); have_pt.add((sname, self.canon_ptypes(ptypes)))
                self.methods[cc].append(dict(proto=proto, short=sname, ctor=False, nparams=len(nps), rtype=rt,
                                             ptypes=ptypes, qual=qual, sname=sname))
                self.extra_virtuals.append(dict(cls=cc, qual=qual, rtype=rt))
                self.log.append(f"interface virtual declared by hand: {qual}")
            # overloaded slots (IGameFont::Print x3, IRegisterInputMap::RegisterInputAction x4): one per slot
            nslots = collections.Counter(mf.get("name") for mf in t.get("member_functions", [])
                                         if mf.get("modifier") == "virtual" and mf.get("vtable_index", -1) >= 1)
            # a virtual destructor with no PS2 body (an interface's: inlined everywhere) is still virtual
            if self.has_virtual_dtor(key) and not any("~" in m["proto"] for m in self.methods.get(cc, [])):
                self.methods[cc].append(dict(proto=f"virtual ~{cc}() {{}}", short="~" + cc, ctor=False, nparams=0,
                                             rtype="", ptypes=(), qual=f"{cc}::~{cc}()", sname=None))
                self.log.append(f"virtual destructor declared inline: {cc}")
            for mf in t.get("member_functions", []):
                nm = mf.get("name") or ""
                if mf.get("modifier") != "virtual" or mf.get("vtable_index", -1) < 1 or nm.startswith("~") \
                        or nm == short_cls or nm.startswith("operator") or (nm, mf.get("vtable_index")) in done:
                    continue
                done.add((nm, mf.get("vtable_index")))
                rtype = self.decl(mf.get("return_type", {"type_name": "void"}), "", None, False)
                impl = impl_cc = None
                # the derived class with the most overloads of this name first: one class spells its
                # parameter types one way (uint8 / unsigned char are one type: never declare both)
                n_over = lambda d: -sum(1 for m in self.methods.get(self.cname[d], []) if m["short"] == ident(nm)
                                        and m["proto"].startswith("virtual "))
                n_have = sum(1 for m in self.methods.get(cc, []) if m.get("sname") == ident(nm))
                if n_have >= nslots[nm]:
                    continue                    # every slot of this name has its declaration
                for d in sorted(derived.get(key, []), key=lambda d: (n_over(d), d)):
                    for m in self.methods.get(self.cname[d], []):
                        # overloads (position(float) / position(float, ...)): each slot takes an implementation not yet declared
                        if m.get("sname") and m["short"] == ident(nm) and m["rtype"] == rtype \
                                and m["proto"].startswith("virtual ") \
                                and (m["sname"], self.canon_ptypes(m["ptypes"])) not in have_pt:
                            impl, impl_cc = m, self.cname[d]; break
                    if impl:
                        break
                if impl is None:
                    if nm in have_names or not re.fullmatch(r"\w+", nm):
                        continue
                    # a base class already declares this virtual (IChunkDataManager::DeleteModule(CAutoPtr &)):
                    # the slot is that override, so it takes the base's signature. STABS often lost the
                    # parameters (DeleteModule() would hide the base virtual instead of overriding it).
                    base_m = base_cc = None
                    for b in self.bases_of(key):
                        for m in self.methods.get(self.cname.get(b, ""), []):
                            if m.get("sname") == ident(nm) and m["rtype"] == rtype and m["proto"].startswith("virtual "):
                                base_m, base_cc = m, self.cname[b]; break
                        if base_m:
                            break
                    if base_m and (base_m["sname"], self.canon_ptypes(base_m["ptypes"])) not in have_pt:
                        have.add((base_m["sname"], base_m["nparams"])); have_names.add(nm)
                        have_pt.add((base_m["sname"], self.canon_ptypes(base_m["ptypes"])))
                        qual = base_m["qual"].replace(f"{base_cc}::", f"{cc}::", 1)
                        self.methods[cc].append(dict(proto=base_m["proto"], short=base_m["short"], ctor=False,
                                                     nparams=base_m["nparams"], rtype=base_m["rtype"],
                                                     ptypes=base_m["ptypes"], qual=qual, sname=base_m["sname"]))
                        self.extra_virtuals.append(dict(cls=cc, qual=qual, rtype=base_m["rtype"]))
                        self.log.append(f"interface virtual declared from base {base_cc}: {qual} [{mf.get('vtable_index')}]")
                        continue
                    # nothing implements it: declared from the STABS parameter types (no names: p1..pN; the
                    # first parameter is 'this')
                    ps_t = [p for p in (mf.get("parameters") or [])[1:]]
                    if ps_t and self.decl(ps_t[-1], "", None, False) == "void":
                        ps_t = ps_t[:-1]                     # STABS end-of-list marker
                    if (ident(nm), len(ps_t)) in have:
                        continue
                    ps = ", ".join(self.decl(p, f"p{j + 1}", None, False) for j, p in enumerate(ps_t))
                    sname = ident(nm)
                    proto = "virtual " + self.decl(mf.get("return_type", {"type_name": "void"}), f"{sname}({ps})", None, False)
                    qual = self.decl(mf.get("return_type", {"type_name": "void"}), f"{cc}::{sname}({ps})", None, False)
                    have.add((sname, len(ps_t))); have_names.add(nm)
                    self.methods[cc].append(dict(proto=proto, short=sname, ctor=False, nparams=len(ps_t), rtype=rtype,
                                                 ptypes=tuple(self.decl(p, "", None, False) for p in ps_t), qual=qual, sname=sname))
                    self.extra_virtuals.append(dict(cls=cc, qual=qual, rtype=rtype))
                    self.log.append(f"interface virtual declared from STABS types: {qual} [{mf.get('vtable_index')}]")
                    continue
                if (impl["sname"], self.canon_ptypes(impl["ptypes"])) in have_pt:
                    continue
                have.add((impl["sname"], impl["nparams"])); have_names.add(nm)
                have_pt.add((impl["sname"], self.canon_ptypes(impl["ptypes"])))
                proto = impl["proto"]
                qual = impl["qual"].replace(f"{impl_cc}::", f"{cc}::", 1)
                self.methods[cc].append(dict(proto=proto, short=impl["short"], ctor=False, nparams=impl["nparams"],
                                             rtype=impl["rtype"], ptypes=impl["ptypes"], qual=qual, sname=impl["sname"]))
                self.extra_virtuals.append(dict(cls=cc, qual=qual, rtype=impl["rtype"]))
                self.log.append(f"interface virtual declared: {qual} [{mf.get('vtable_index')}]")

    def build_functions(self):
        self.methods = collections.defaultdict(list)   # struct cname -> [decl]
        self.fnptr_typedefs = {}                         # typedef key -> function pointer node (fnptr_params)
        self.free = {}                                   # proto -> decl
        self.defs = collections.defaultdict(list)       # triage file -> [definition dicts]
        seen_sig = {}
        self.finfo = {}                                  # address -> call info (for the tester)
        for F in self.funcs:
            ty = F["fn"]["type"]
            params = ty.get("parameters", [])
            has_this = any(p.get("name") == "this" for p in params)
            parts = split_top(re.sub(r"\s*\[clone.*\]$", "", F["name"]))
            short = strip_targs(parts[-1])
            cls = self.key_of.get(self.this_index(F["fn"]))
            if cls not in self.struct_names:
                cls = None
            for i in range(len(parts) - 1 if cls is None else 0):   # static methods: longest suffix that names a struct
                cand = "::".join(parts[i:-1])
                if cand in self.struct_names:
                    cls = cand; break
            real = [p for p in params if p.get("name") not in ("this", "__in_chrg", "__vtt_parm")]
            real = self.full_params(F, real)
            real = self.fnptr_params(F, real)
            pnames, plist = set(), []
            for j, p in enumerate(real):
                nm = ident(p.get("name") or f"unused{j}")
                while nm in pnames:
                    nm += "_"
                pnames.add(nm)
                plist.append(self.decl(p["type"], nm, None, False))
            # varargs: STABS lists the named parameters only; the mangled name ends in `e` (demangled `,...)`)
            if (self.dm.get(F["fn"]["name"]) or "").rstrip().rstrip(" const").endswith("...)"):
                plist.append("...")
            ps = ", ".join(plist)
            ret = ty.get("return_type", {"type_name": "void"})
            if cls:
                cc = self.cname[cls]
                ctor = short == split_top(cls)[-1].split("<")[0] or short == strip_targs(parts[-2]) if len(parts) > 1 else False
                dtor = short.startswith("~")
                conv = short.startswith("operator ") and not re.match(r"operator\s*(new|delete)", short)
                if ctor:
                    proto, qual = f"{cc}({ps})", f"{cc}::{cc}({ps})"
                elif dtor:
                    proto, qual = f"~{cc}()", f"{cc}::~{cc}()"
                    ps = ""
                elif conv:
                    rt = self.decl(ret, "", None, False)
                    proto, qual = f"operator {rt}()", f"{cc}::operator {rt}()"
                else:
                    sname = short if short.startswith("operator") else ident(short)
                    proto = self.decl(ret, f"{sname}({ps})", None, False)
                    qual = self.decl(ret, f"{cc}::{sname}({ps})", None, False)
                ptypes = tuple(self.decl(p["type"], "", None, False) for p in real)
                rtype = self.decl(ret, "", None, False)
                key = (cc, proto.split("(")[0].split()[-1] if not (ctor or dtor or conv) else proto.split("(")[0], ptypes)
                if key in seen_sig and seen_sig[key]["rtype"] != rtype and not (ctor or dtor or conv) \
                        and not sname.startswith("operator"):
                    sname2 = sname + "__c"   # const overload (STABS has no const): renamed
                    proto = self.decl(ret, f"{sname2}({ps})", None, False)
                    qual = self.decl(ret, f"{cc}::{sname2}({ps})", None, False)
                    key = key + ("c",)
                F["rtype"] = rtype
                pre = ""
                if not has_this and not (ctor or dtor or conv):
                    pre = "static "
                elif not dtor and not ctor and short in self.virtual_names(cls):
                    pre = "virtual "
                elif dtor and ("~" + split_top(cls)[-1] in self.virtual_names(cls)
                               or self.has_virtual_dtor(cls)):
                    pre = "virtual "
                kind = "ctor" if ctor else "dtor" if dtor else "conv" if conv else \
                    "static" if pre == "static " else "method"
                self.finfo[F["addr"]] = dict(kind=kind, cls=cc, clskey=cls, qual=qual, real=real, ret=ret,
                                             name=qual.split("::")[-1].split("(")[0].split()[-1] if kind in ("method", "static") else None,
                                             virtual=pre == "virtual ",
                                             canon=seen_sig[key]["addr"] if key in seen_sig else F["addr"])
                if key not in seen_sig:
                    seen_sig[key] = F
                    self.methods[cc].append(dict(proto=pre + proto, short=ident(short), ctor=ctor, nparams=len(real),
                                                 rtype=rtype, ptypes=ptypes, qual=qual,
                                                 sname=None if (ctor or dtor or conv) else (sname2 if key[-1] == "c" else sname)))
                    self.defs[F["file"]].append(dict(F=F, text=qual))
                else:
                    self.defs[F["file"]].append(dict(F=F, text=None, same=seen_sig[key]))
            else:
                fname = flat(F["name"])
                if re.match(r"__(is|has)_", fname):
                    fname += "_"
                proto = self.decl(ret, f"{fname}({ps})", None, False)
                key = ("", fname, tuple(self.decl(p["type"], "", None, False) for p in real))
                if key in seen_sig and seen_sig[key].get("rtype") not in (None, self.decl(ret, "", None, False)):
                    # const overload (STABS has no const: hamster::addr<T>(CAutoObject<T> const &) returning
                    # CAutoPtr<const T>): same parameters, other return type -> renamed like methods
                    fname += "__c"
                    proto = self.decl(ret, f"{fname}({ps})", None, False)
                    key = ("", fname) + key[2:]
                F["rtype"] = self.decl(ret, "", None, False)
                if self.runtime_free(F):
                    continue          # C library / Sony SDK: the port uses the PC's own
                # (a template instance from an STL header, __introsort_loop<SAttractor *...>, is game code the
                # compiler emitted out of line: declared, so a port can call it; the tester mocks it)
                self.finfo[F["addr"]] = dict(kind="free", cls=None, clskey=None, qual=proto, real=real, ret=ret,
                                             name=fname, virtual=False,
                                             canon=seen_sig[key]["addr"] if key in seen_sig else F["addr"])
                if key not in seen_sig and fname not in self.cname.values():
                    seen_sig[key] = F
                    self.free[proto] = F
                    self.defs[F["file"]].append(dict(F=F, text=proto))
                else:
                    self.defs[F["file"]].append(dict(F=F, text=None, same=seen_sig.get(key, F)))

    # ---- output -----------------------------------------------------------------------------
    # ---- functions STABS has no record of (the physics middleware was built without debug info) --------
    NOFILE_ROOT = "z:/projects/physics/"
    DM_SCALAR = {"unsigned int": "unsigned int", "int": "int", "float": "float", "double": "double", "bool": "bool",
                 "char": "char", "signed char": "signed char", "unsigned char": "unsigned char", "short": "short int",
                 "unsigned short": "short unsigned int", "long": "long int", "unsigned long": "long unsigned int",
                 "void": "void", "uint": "unsigned int", "ushort": "short unsigned int", "uchar": "unsigned char",
                 "byte": "unsigned char", "ulong": "long unsigned int", "undefined4": "unsigned int",
                 "undefined2": "short unsigned int", "undefined1": "unsigned char", "undefined": "unsigned char"}

    def dm_type(self, s):
        """A type node from a demangled (or Ghidra) type spelling: 'PHengine *', 'MAv4 const &', 'unsigned int'.
        None when it is not a plain (possibly const) name with pointer/reference suffixes."""
        fm = re.fullmatch(r"\s*(.+?)\s*\(\s*\*\s*\)\s*\((.*)\)\s*", s)
        if fm:                                   # function pointer 'int (*)(PHbaseObj *, ...)'
            rt = self.dm_type(fm.group(1))
            ps = [x.strip() for x in split_top(fm.group(2), ",") if x.strip() and x.strip() != "void"]
            pn = [self.dm_type(x) for x in ps]
            if rt is None or any(x is None for x in pn):
                return None
            return {"descriptor": "pointer", "value_type": {"descriptor": "function_type", "return_type": rt,
                                                            "parameters": pn}}
        s = " ".join(s.replace("*", " * ").replace("&", " & ").split())
        toks = s.split()
        suf = []
        while toks and toks[-1] in ("*", "&", "const"):
            t = toks.pop()
            if t != "const":
                suf.append(t)
        base = " ".join(t for t in toks if t != "const")
        if not base or not re.fullmatch(r"[A-Za-z_][\w:]*(?: [A-Za-z_]\w*)*", base):
            return None
        if base in self.DM_SCALAR:
            node = {"descriptor": "type_name", "type_name": self.DM_SCALAR[base]}
        elif base in self.by_name or base in self.name_key:
            node = {"descriptor": "type_name", "type_name": base}
        elif "::" in base and base.split("::")[-1] in self.name_key and self.short_count()[base.split("::")[-1]] == 1:
            node = {"descriptor": "type_name", "type_name": self.name_key[base.split("::")[-1]]}   # static_inst::InstanceState
        elif suf and "::" not in base and " " not in base:
            node = {"descriptor": "type_name", "type_name": base}    # opaque (physics types: no STABS), by pointer
        elif base in PL.EXTRA_TYPES:
            node = {"descriptor": "type_name", "type_name": base}    # a physics record laid out by hand, by value
        else:
            return None
        for t in reversed(suf):
            node = {"descriptor": "pointer" if t == "*" else "reference", "value_type": node}
        return node

    def short_count(self):
        if getattr(self, "_short_count", None) is None:
            self._short_count = collections.Counter(self.T[i].get("name") for i in self.by_name.values())
        return self._short_count

    def nofile_functions(self):
        """Physics middleware functions: no STABS function record, so build_functions never sees them. Ghidra's
        comment gives the source path and the demangled signature. Methods are declared from the class's
        STABS member list (parameter types, no names); free functions from the demangled parameter types and
        Ghidra's return type. Skeletons go to Projects/Physics/... (bucket 'physics')."""
        self.nofile_files = set()
        body = {}
        cur = None
        for line in open(os.path.join(ROOT, "work/round8/FUNCTIONS.txt"), errors="replace"):
            if line.startswith("@function "):
                cur = int(line.split()[1], 16); body[cur] = []
            elif cur is not None and len(body[cur]) < 12:
                body[cur].append(line)
        n_ok = 0
        for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_functions.csv"))):
            if r["file"] != "(no file)":
                continue
            a = int(r["address"], 16)
            b = "".join(body.get(a, []))
            m = re.search(r"/\* ([A-Za-z]:\S+)\s+(.*?)\*/\s*(.*?)\(", b, re.S)
            if not m or not m.group(1).replace("\\", "/").lower().startswith(self.NOFILE_ROOT):
                continue
            path = "Projects/" + m.group(1).replace("\\", "/")[len("z:/projects/"):]
            sig = " ".join(m.group(2).split())
            sm = re.fullmatch(r"(.+?)\((.*)\)( const)?", sig)
            if not sm:
                self.log.append(f"nofile: unparsed signature 0x{a:x} {sig}"); continue
            qn, pstr = sm.group(1), sm.group(2)
            parts = []
            depth, cur_p = 0, ""
            for ch in pstr:
                depth += ch in "<(" ; depth -= ch in ">)"
                if ch == "," and depth == 0:
                    parts.append(cur_p.strip()); cur_p = ""
                else:
                    cur_p += ch
            if cur_p.strip() and cur_p.strip() != "void":
                parts.append(cur_p.strip())
            F = dict(addr=a, name=qn, file=path, fn={"locals": []}, fi=None)
            cls, meth = (qn.rsplit("::", 1) + [None])[:2] if "::" in qn else (None, None)
            if cls is not None and cls in self.struct_names:
                cc = self.cname[cls]
                t = self.T[self.by_name[cls]]
                mfs = [mf for mf in t.get("member_functions", []) if mf.get("name") == meth]
                mf = None
                for x in mfs:
                    ps_t = (x.get("parameters") or [])
                    if ps_t and self.decl(ps_t[-1], "", None, False) == "void":
                        ps_t = ps_t[:-1]
                    has_this = bool(ps_t) and ps_t[0].get("descriptor") == "pointer" and \
                        self.key(ps_t[0]["value_type"]) == cls
                    if len(ps_t) - has_this == len(parts):
                        mf, real_t = x, ps_t[1:] if has_this else ps_t
                        break
                if mf is None:
                    self.log.append(f"nofile: no STABS member for 0x{a:x} {sig}"); continue
                ctor = meth == split_top(cls)[-1]
                dtor = meth.startswith("~")
                real = [dict(name=f"p{j + 1}", type=x) for j, x in enumerate(real_t)]
                ps = ", ".join(self.decl(x["type"], x["name"], None, False) for x in real)
                ret = mf.get("return_type", {"type_name": "void"})
                if ctor:
                    proto, qual = f"{cc}({ps})", f"{cc}::{cc}({ps})"
                elif dtor:
                    proto, qual, real = f"~{cc}()", f"{cc}::~{cc}()", []
                else:
                    proto = self.decl(ret, f"{ident(meth)}({ps})", None, False)
                    qual = self.decl(ret, f"{cc}::{ident(meth)}({ps})", None, False)
                rtype = self.decl(ret, "", None, False)
                ptypes = tuple(self.decl(x["type"], "", None, False) for x in real)
                have = {(m2.get("sname"), m2.get("nparams")) for m2 in self.methods.get(cc, [])}
                have_q = {m2.get("qual") for m2 in self.methods.get(cc, [])}
                static = mf.get("modifier") == "static"
                if qual not in have_q and (ident(meth), len(real)) not in have:
                    pre = "static " if static else "virtual " if mf.get("modifier") == "virtual" else ""
                    self.methods[cc].append(dict(proto=pre + proto, short=ident(meth), ctor=ctor, nparams=len(real),
                                                 rtype=rtype, ptypes=ptypes, qual=qual,
                                                 sname=None if (ctor or dtor) else ident(meth)))
                kind = "ctor" if ctor else "dtor" if dtor else "static" if static else "method"
                self.finfo[a] = dict(kind=kind, cls=cc, clskey=cls, qual=qual, real=real, ret=ret,
                                     name=ident(meth) if kind in ("method", "static") else None,
                                     virtual=mf.get("modifier") == "virtual", canon=a)
                self.defs[path].append(dict(F=F, text=qual))
            elif cls is None:
                parts = [PL.PARAMS.get(qn, {}).get(j, x) for j, x in enumerate(parts)]   # int stand-ins for pointers
                nodes = [self.dm_type(x) for x in parts]
                rs = re.sub(r"\b(__stdcall|__cdecl|__thiscall|__vec128)\b", "", m.group(3))
                rs = " ".join(rs.split()[:-1]) if rs.split() else "void"
                rs = PL.RETURNS.get(qn, rs)        # Ghidra's 32-bit stand-ins for pointers (physics_layouts)
                if rs == "undefined8" and qn == "phCylinderCollisionWithWorld":
                    rs = "int"                     # the collision count (tested against zero by the callers)
                ret = self.dm_type(rs or "void")
                if ret is None or any(x is None for x in nodes):
                    self.log.append(f"nofile: unparsed types 0x{a:x} {sig} -> {rs}"); continue
                fname = flat(qn)
                real = [dict(name=f"p{j + 1}", type=x) for j, x in enumerate(nodes)]
                ps = ", ".join(self.decl(x["type"], x["name"], None, False) for x in real)
                proto = self.decl(ret, f"{fname}({ps})", None, False)
                if fname in self.cname.values() or proto in self.free:      # an overload with other parameters is fine
                    self.log.append(f"nofile: name clash 0x{a:x} {qn}"); continue
                self.free[proto] = F
                self.finfo[a] = dict(kind="free", cls=None, clskey=None, qual=proto, real=real, ret=ret,
                                     name=fname, virtual=False, canon=a)
                self.defs[path].append(dict(F=F, text=proto))
            elif cls is not None and "::" not in cls and not meth.startswith("~") and meth != cls:
                # a physics middleware class with no STABS body (BPBroadphase, BPDynamics...): the method is
                # declared from Ghidra's types, on the opaque struct dpl.h already emits for the class
                nodes = [self.dm_type(x) for x in parts]
                rs = re.sub(r"\b(__stdcall|__cdecl|__thiscall|__vec128)\b", "", m.group(3))
                rs = " ".join(rs.split()[:-1]) if rs.split() else "void"
                if rs.startswith("undefined"):
                    rs = {"undefined8": "int", "undefined4": "unsigned int"}.get(rs, "void")
                rs = PL.RETURNS.get(qn, rs)
                ret = self.dm_type(rs or "void")
                cc = flat(cls)
                if cls not in self.opaque and cc not in self.cname.values():
                    self.opaque[cls] = cc
                if ret is None or any(x is None for x in nodes):
                    self.log.append(f"nofile: unparsed types 0x{a:x} {sig} -> {rs}"); continue
                real = [dict(name=f"p{j + 1}", type=x) for j, x in enumerate(nodes)]
                ps = ", ".join(self.decl(x["type"], x["name"], None, False) for x in real)
                proto = self.decl(ret, f"{ident(meth)}({ps})", None, False)
                qual = self.decl(ret, f"{cc}::{ident(meth)}({ps})", None, False)
                if any(m2.get("qual") == qual for m2 in self.methods.get(cc, [])):
                    self.log.append(f"nofile: duplicate 0x{a:x} {sig}"); continue
                static = qn in PL.STATIC_METHODS        # GCC 2 mangles static and instance methods alike
                self.methods[cc].append(dict(proto=("static " if static else "") + proto, short=ident(meth),
                                             ctor=False, nparams=len(real),
                                             rtype=self.decl(ret, "", None, False),
                                             ptypes=tuple(self.decl(x["type"], "", None, False) for x in real),
                                             qual=qual, sname=ident(meth)))
                self.finfo[a] = dict(kind="static" if static else "method", cls=cc, clskey=cls, qual=qual, real=real, ret=ret,
                                     name=ident(meth), virtual=False, canon=a)
                self.defs[path].append(dict(F=F, text=qual))
            else:
                self.log.append(f"nofile: unknown class 0x{a:x} {sig}"); continue
            self.nofile_files.add(path)
            n_ok += 1
        self.log.append(f"nofile: {n_ok} physics functions declared")

    def run(self):
        self.opaque, self.opaque_size, self.anon, self.anon_items = {}, {}, {}, []
        self.static_refs = []
        self.clashed = set()
        self.build_functions()
        self.add_interface_virtuals()
        self.nofile_functions()
        items, deps_of = {}, {}
        for n, i in self.by_name.items():
            t = self.T[i]
            deps = []
            if t["descriptor"] in ("struct", "union"):
                c = self.cname[n]
                bases = []
                for b in t.get("base_classes", []):
                    bn = self.key(b)
                    if bn in self.struct_names and bn != n:
                        bases.append("public " + self.cname[bn]); deps.append((True, bn))
                body = self.struct_body(t, c, deps, n)
                kw = t["descriptor"] + (f" alignas({PS2_ALIGN[n]})" if n in PS2_ALIGN else "")
                items[n] = f"{kw} {c}{' : ' + ', '.join(bases) if bases else ''} {{ // {n}, 0x{t.get('size_bits', 0) // 8:x}\n{body}}};\n"
            elif t["descriptor"] == "enum":
                items[n] = self.enum_text(n, t)
            else:
                c = self.cname[n]
                under = t if t["descriptor"] != "type_name" else t
                if t["descriptor"] == "type_name" and t.get("type_name") == n:
                    continue
                if n in STD_NAMES:
                    continue
                if n in self.fnptr_typedefs:
                    under = self.fnptr_typedefs[n]
                d = self.decl(dict(under, name=None) if under["descriptor"] != "type_name" else under, c, deps, True)
                if d.split()[0] == c and len(d.split()) == 2:
                    continue
                items[n] = f"typedef {d}; // {n}\n"
            deps_of[n] = deps
        self.globals_text()
        early = {n for n in items if n in self.typedef_names and self.T[self.by_name[n]]["descriptor"] != "array"}
        out = [HEADER]
        # forward declarations first: the opaque types below carry methods whose signatures name them
        out.append("\n// ---- forward declarations ----\n")
        for n in sorted(self.struct_names):
            out.append(f"{self.T[self.by_name[n]]['descriptor']} {self.cname[n]};\n")
        for n in sorted(self.enum_names):
            out.append(f"enum {self.cname[n]} : {self.enum_under(self.T[self.by_name[n]])};\n")
        out.append("// ---- opaque types (forward-declared only in STABS) ----\n")
        laid = set()
        self.opaque_enums = set()
        # Ghidra's inferred layouts for the opaque types with none written here (the physics middleware)
        struct_cname = {n: self.cname[n] for n in self.struct_names if n in self.cname}
        # the physics records Ghidra has no struct for (physics_layouts.EXTRA_TYPES)
        for n, v in PL.EXTRA_TYPES.items():
            OPAQUE_LAYOUTS[n] = v
            self.opaque.setdefault(n, flat(n))
        want = {n.split("::")[-1] for n in self.opaque} - set(OPAQUE_LAYOUTS)
        # an opaque type stays an enum / byte blob unless it gets a layout: only those can be 'struct X *'
        laid_out = set(ghidra_opaque_layouts(want, struct_cname)) | set(OPAQUE_LAYOUTS)
        struct_cname.update({n.split("::")[-1]: flat(n.split("::")[-1]) for n in self.opaque
                             if n.split("::")[-1] in laid_out})
        for n, v in ghidra_opaque_layouts(want, struct_cname).items():
            OPAQUE_LAYOUTS[n] = v
        for n, c in sorted(self.opaque.items(), key=lambda x: x[1]):
            # (the methods of an opaque type name other opaque types: declare them all first)
            short = n.split("::")[-1]
            if c in self.cname.values():
                continue
            if short in OPAQUE_LAYOUTS:
                out.append(f"struct {flat(short)};\n")
            elif self.opaque_size.get(n) == 4 and not self.methods.get(c):
                out.append(f"enum {c} : int;\n")
            else:
                out.append(f"struct {c};\n")
        # a layout that holds another one by value comes after it
        order, seen_o = [], set()

        def visit(n):
            if n in seen_o:
                return
            seen_o.add(n)
            for _, d in OPAQUE_LAYOUTS[n][1]:
                m = re.match(r"struct (\w+) (\w+)", d)
                if m and m.group(1) in OPAQUE_LAYOUTS and m.group(1) != n:
                    visit(m.group(1))
            order.append(n)
        for n in sorted({n.split("::")[-1] for n in self.opaque} & set(OPAQUE_LAYOUTS)):
            visit(n)
        self.opaque_laid = order              # (gen_test_tables: these get tester layouts too)
        # a layout holding a STABS struct by value (BPOverlapTable::m_pair, a BPObjectPair) goes after the STABS
        # structs, and so does every layout that holds such a layout by value
        stabs_flat = set(self.cname.values())
        late = set()
        for n in order:
            for _, d in OPAQUE_LAYOUTS[n][1]:
                m = re.match(r"struct (\w+) \w+", d)
                if m and ((m.group(1) in stabs_flat and m.group(1) not in OPAQUE_LAYOUTS) or m.group(1) in late):
                    late.add(n)
        late_out = []
        for n in order:
            psz, fields = OPAQUE_LAYOUTS[n]
            body = "".join(f"\t/* 0x{o:x} */ {PL.align16(n, o, d)};\n" for o, d in fields)
            # the methods Ghidra's signatures give a class that has no STABS body (nofile_functions)
            body += "".join(f"\t{m['proto']};\n" for m in self.methods.get(flat(n), []))
            # the size last, like every other struct: autoport reads '// name, 0xSIZE' to find layouts
            (late_out if n in late else out).append(
                f"struct {flat(n)} {{ // {n} (layout from the code: forward-declared only in STABS), 0x{psz:x}\n{body}}};\n")
            laid.add(n)
        for n, c in sorted(self.opaque.items(), key=lambda x: x[1]):
            if c in self.cname.values():
                continue
            sz = self.opaque_size.get(n)
            if n.split("::")[-1] in laid:
                if c != flat(n.split("::")[-1]):
                    out.append(f"typedef struct {flat(n.split('::')[-1])} {c}; // {n}\n")
                continue
            if sz == 4 and not self.methods.get(c):     # (a class with methods stays a class: BPNodeStore)
                self.opaque_enums.add(c)          # (its methods, if any, are not declared: no mocks either)
                out.append(f"enum {c} : int {{}}; // {n}: only forward-declared in STABS, used by value (4 bytes)\n")
            elif sz:
                meths = "".join(f" {m['proto']};" for m in self.methods.get(c, []))
                out.append(f"struct {c} {{ unsigned char _opaque[{sz}];{meths} }}; // {n}: layout unknown\n")
            elif self.methods.get(c):
                meths = "".join(f"\n\t{m['proto']};" for m in self.methods[c])
                out.append(f"struct {c} {{{meths}\n}}; // {n}: only its methods are known\n")
            else:
                out.append(f"struct {c}; // {n}\n")
        done, state = set(), {}
        out.append("\n// ---- typedefs ----\n")
        tstate = {}

        def emit_td(n):
            if n in done or n not in early or tstate.get(n):
                return
            tstate[n] = 1
            for _, dn in deps_of.get(n, []):
                emit_td(dn)
            done.add(n); out.append(items[n])
        for n in sorted(early):
            emit_td(n)
        anon_at = len(out)
        out.append("\n// ---- enums, structs (dependency order) ----\n")

        def emit(n):
            if n in done or n not in items:
                return
            if state.get(n) == 1:
                self.log.append(f"cycle at {n}"); return
            state[n] = 1
            for byval, dn in deps_of.get(n, []):
                if byval:
                    need_complete(dn, set())
                elif dn in self.typedef_names or dn in self.enum_names:
                    emit(dn)
            done.add(n); out.append(items[n])

        def need_complete(dn, seen_td):
            if dn in self.struct_names or dn in self.enum_names:
                emit(dn)
            elif dn in self.typedef_names and dn not in seen_td:
                seen_td.add(dn)
                emit(dn)
                for b, x in deps_of.get(dn, []):
                    if b:
                        need_complete(x, seen_td)
        for n in sorted(items):
            emit(n)
        if late_out:
            out.append("\n// ---- layouts from the code that hold STABS structs by value ----\n")
            out += late_out
        out[anon_at:anon_at] = ["\n// ---- anonymous types used in signatures ----\n"] + \
            [a.split(" {")[0] + ";\n" for a in self.anon_items]
        out.append("\n// ---- anonymous type definitions ----\n")
        out += self.anon_items
        out.append("\n// ---- globals ----\n")
        out += self.globals_lines
        out.append("\n// ---- static data members: references to the PS2 globals that hold them ----\n")
        out += self.static_refs
        out.append("\n// ---- free functions ----\n")
        for proto, F in self.free.items():
            if F["name"] != proto:
                out.append(f"{proto}; // {F['name']} 0x{F['addr']:x}\n")
        out.append("\n#endif\n")
        os.makedirs(os.path.dirname(OUT_H), exist_ok=True)
        open(OUT_H, "w").write("".join(out))
        print(f"wrote {OUT_H}: {len(items)} types, {sum(len(v) for v in self.methods.values())} methods, "
              f"{len(self.free)} free functions, {len(self.opaque)} opaque", file=sys.stderr)

    def globals_text(self):
        self.globals_lines = []
        seen = set(self.cname.values())
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        from triage import rel_path
        for f in self.files:
            if self.bucket.get(rel_path(f["relative_path"])) == "runtime" or rel_path(f["relative_path"]).startswith("sce/"):
                continue
            for g in f.get("globals", []):
                nm = g.get("name", "")
                if "::" in nm or nm.startswith("_vt$") or nm.startswith("__vt") or "virtual table" in nm:
                    continue
                c = ident(nm)
                if c in seen:
                    continue
                seen.add(c)
                self.globals_lines.append(f"extern {self.decl(g['type'], c, None, False)};\n")
        # the physics engine's globals (no STABS), typed by hand: physics_layouts.GLOBALS
        for c, a, d in PL.GLOBALS:
            if c not in seen:
                seen.add(c)
                self.globals_lines.append(f"extern {d}; // 0x{a:x}\n")
        # function-local statics, so a port and the tester share them with the PS2 code
        for c, a, d, _t, what in self.func_statics():
            if c not in seen:
                seen.add(c)
                self.globals_lines.append(f"extern {d}; // 0x{a:x} {what}\n")

    def func_statics(self):
        """Function-local statics: STABS locals of storage class static (one fixed PS2 address), as globals
        named <function>__<local> (A::f's x -> A__f__x; a function with two statics of one name gets
        '_<addr>' on each), and the guard GCC 2 keeps for a static it constructs on first use: the ELF
        names the static '<local>.<N>' and its guard '_$tmp_<k>.<N+1>' (int; 0 until built) ->
        <function>__<local>__guard. -> [(cname, PS2 address, declaration, STABS type or None, comment)]"""
        if getattr(self, "_func_statics", None) is not None:
            return self._func_statics
        import subprocess
        elf = os.path.expanduser("~/Desktop/DPL/Driver - Parallel Lines (Feb 6, 2006 20/"
                                 "Driver Parallel Lines (PS2 Review Code February 2006 DONGLED)/SLES_535.56")
        sym_at, guard_of = {}, {}
        txt = subprocess.run(["readelf", "-sW", elf], capture_output=True, text=True).stdout if os.path.exists(elf) else ""
        for line in txt.splitlines():
            p = line.split()
            if len(p) < 8 or p[4] != "LOCAL":
                continue
            m = re.fullmatch(r"(.+)\.(\d+)", p[7])
            if not m:
                continue
            if m.group(1).startswith("_$tmp_"):
                guard_of.setdefault(int(m.group(2)), []).append(int(p[1], 16))
            else:
                sym_at[int(p[1], 16)] = int(m.group(2))
        by_func, done = collections.OrderedDict(), set()
        for F in sorted(self.funcs, key=lambda x: x["addr"]):
            for v in F["fn"].get("locals", []) or []:
                st = v.get("storage") or {}
                if v.get("storage_class") != "static" or st.get("type") != "global" or not v.get("name"):
                    continue
                a = st.get("global_address", 0)
                if not a or a in done:
                    continue
                done.add(a)
                by_func.setdefault(ident(F["name"].replace("::", "__")), []).append((v, a, F["name"]))
        out = []
        for fc, vs in by_func.items():
            names = collections.Counter(v["name"] for v, _a, _q in vs)
            for v, a, qn in vs:
                c = f"{fc}__{ident(v['name'])}" + (f"_{a:x}" if names[v["name"]] > 1 else "")
                out.append((c, a, self.decl(v["type"], c, None, False), v["type"], f"static local of {qn}"))
                n = sym_at.get(a)
                near = sorted(g_ for g_ in guard_of.get(n + 1, []) if abs(g_ - a) < 0x10000) if n is not None else []
                if near:                       # the label counter is per translation unit: take the nearest
                    g_ = min(near, key=lambda x: abs(x - a))
                    out.append((c + "__guard", g_, f"int {c}__guard", None,
                                f"first-use guard of {qn}'s {v['name']}"))
        for c, a, what in HAND_STATIC_GUARDS:
            out.append((c, a, f"int {c}", None, what))
        self._func_statics = out
        return out

    def enum_under(self, t):
        vals = [c["value"] for c in t.get("constants", [])] or [0]
        if min(vals) < -2**31 or max(vals) > 2**32 - 1:
            return "long long"
        return "unsigned int" if max(vals) > 2**31 - 1 else "int"

    def enum_text(self, n, t):
        c = self.cname[n]
        lines = []
        for k in t.get("constants", []):
            nm = ident(k["name"])
            if nm in self.enum_consts or nm in self.cname.values():
                nm = f"{c}__{nm}"
            self.enum_consts.add(nm)
            lines.append(f"\t{nm} = {k['value']},\n")
        return f"enum {c} : {self.enum_under(t)} {{ // {n}\n{''.join(lines)}}};\n"

    enum_consts = set()

    # ---- skeletons -------------------------------------------------------------------------
    def skeletons(self):
        tf = {r["file"]: r for r in csv.DictReader(open(os.path.join(ROOT, "work/round8/triage_files.csv")))}
        merged = collections.defaultdict(list)       # 'a/x/../b.h' and 'a/b.h' are one file
        bucket_of = {}
        for file, defs in self.defs.items():
            r = tf.get(file)
            if r and r["bucket"] in GAME_BUCKETS | EXTRA_BUCKETS:
                merged[os.path.normpath(file)] += defs
                bucket_of.setdefault(os.path.normpath(file), r["bucket"])
        # game headers STABS names by a relative path (filed under sce/unknown/): the project directory that ends
        # with the same directories (case-insensitive) when there is exactly one, else Projects/Driver4/<path>
        dirs = collections.defaultdict(set)
        for f in self.defs:
            if f.startswith("Projects/"):
                d = os.path.dirname(os.path.normpath(f))
                dirs[d.lower()].add(d)
        for file in sorted(getattr(self, "nofile_files", ())):
            merged[file] += self.defs[file]
            bucket_of.setdefault(file, "physics")
        for file, defs in self.defs.items():
            if not file.startswith("sce/unknown/") or file.startswith(("sce/unknown/src/", "sce/unknown/include/")):
                continue
            p = os.path.normpath(file[len("sce/unknown/"):])
            dp = os.path.dirname(p).lower()
            hits = sorted(d for k, ds in dirs.items() if dp and k.endswith("/" + dp) for d in ds)
            to = os.path.join(hits[0], os.path.basename(p)) if len(hits) == 1 else os.path.join("Projects/Driver4", p)
            merged[to] += defs
            bucket_of.setdefault(to, "header")
        with open(os.path.join(ROOT, "port/extra_files.tsv"), "w") as fh:   # skeletons outside the triage buckets
            fh.write("file\tbucket\n")
            for f in sorted(merged):
                if bucket_of[f] not in GAME_BUCKETS:
                    fh.write(f"{f}\t{bucket_of[f]}\n")
        n = 0
        refresh = "--refresh-autoport-skel" in sys.argv
        for file, defs in merged.items():
            r = {"bucket": bucket_of[file]}
            path = os.path.join(ROOT, "src", file)
            if os.path.exists(path) and "NOT STARTED" not in open(path).readline():
                # autoport rebuilds src/ from its saved pristine skeleton: refresh that copy instead, so the
                # signatures follow dpl.h (a hand-ported file is never touched)
                if not (refresh and open(path).readline().startswith("// STATUS: AUTO")):
                    continue
                path = os.path.join(ROOT, "work/autoport/skel", file)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            out = [f"// STATUS: NOT STARTED\n// bucket: {r['bucket']}   PS2 file: {file}\n"
                   f"// Bodies: python3 -I tools/agent.py body {file}\n#include \"dpl.h\"\n\n"]
            for dd in sorted(defs, key=lambda x: x["F"]["addr"]):
                F = dd["F"]
                out.append(f"// 0x{F['addr']:x} {F['name']}\n")
                if dd["text"] is None:
                    s = dd["same"]
                    out.append(f"// same signature as 0x{s['addr']:x} ({s['name']}): GCC emits several copies "
                               f"of ctors/dtors; port it once there.\n\n")
                    continue
                loc = []
                for v in F["fn"].get("locals", []):
                    if v.get("class") in ("local", "static", "register") and v.get("name") not in (None, "this"):
                        ln = "\t// " + self.decl(v["type"], ident(v["name"]), None, False) + ";\n"
                        if ln not in loc:
                            loc.append(ln)
                if loc:
                    loc.insert(0, "\t// locals in the PS2 build (incl. inlined callees):\n")
                out.append(dd["text"] + " {\n" + "".join(loc) + "}\n\n")
            open(path, "w").write("".join(out)); n += 1
        print(f"wrote {n} skeletons", file=sys.stderr)


HEADER = """// Generated by tools/gen_port_headers.py from the PS2 STABS -- do not edit by hand;
// fix the generator and rerun. Layout comments (/* 0xNN */) are PS2 offsets (4-byte pointers).
#ifndef DPL_H
#define DPL_H
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <time.h>
#include <sys/types.h>

// Element storage of fixed_vector / fixed_node_allocator (PS2: raw 'a4' cells sized for PS2 elements).
// N PC-sized elements that the container never constructs or destroys, like the PS2 storage: construct
// one in place (::new (&m_array[i]) T(...)) and destroy it explicitly, as the PS2 code does.
template <class T, unsigned N> union dpl_raw_array {
	T e[N];
	dpl_raw_array() {}
	~dpl_raw_array() {}
	dpl_raw_array(const dpl_raw_array &o) { __builtin_memcpy((void *)this, (const void *)&o, sizeof *this); }
	dpl_raw_array &operator=(const dpl_raw_array &o) { __builtin_memcpy((void *)this, (const void *)&o, sizeof *this); return *this; }
	T &operator[](size_t i) { return e[i]; }
	const T &operator[](size_t i) const { return e[i]; }
	operator T *() { return e; }
	operator const T *() const { return e; }
};
"""

if __name__ == "__main__":
    g = Gen()
    g.run()
    with open(os.path.join(ROOT, "port/ghidra_names.tsv"), "w") as f:   # Ghidra's Name__<file>_<num> -> port name
        f.write("ghidra\tport\toriginal\n")
        for i, k in sorted(g.key_of.items()):
            t = g.T[i]
            for fi in t.get("files", [])[:1]:
                f.write(f"{t['name']}__{fi}_{t.get('stabs_type_number')}\t{g.cname[k]}\t{k}\n")
    # members physics_layouts gave a C++ type unlike Ghidra's (an 'int' that is a pointer, a byte run that is an
    # array): Ghidra's byte arithmetic on them would silently scale in C++, so autoport stubs what it can't resolve
    with open(os.path.join(ROOT, "port/retyped_fields.tsv"), "w") as f:
        f.write("type\tfield\n")
        rows = {(n, PL.decl_parts(d)[2]) for n, fx in PL.FIELD_FIXES.items() for _, d, _ in fx}
        rows |= {(n, PL.decl_parts(d)[2]) for n, (_, fx) in PL.EXTRA_TYPES.items() for _, d in fx}
        for n, fld in sorted(rows):
            f.write(f"{flat(n)}\t{fld}\n")
    if "--skeletons" in sys.argv:
        g.skeletons()
    open(os.path.join(ROOT, "port/gen_port_headers.log"), "w").write("\n".join(g.log) + "\n")
