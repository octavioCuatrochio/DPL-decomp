"""Hand-checked layouts for the physics middleware (no STABS: the engine shipped as a library).

gen_port_headers.py takes Ghidra's inferred layouts for these types (ghidra_opaque_layouts). Ghidra types every
4-byte slot from how the code uses it, so a pointer the code only adds offsets to comes out as 'int' or 'float':
fine for a 32-bit build, useless for the 64-bit port. Each entry below was read off the PS2 asm (the address of the
function that shows it is noted) and is applied over Ghidra's layout:

  FIELD_FIXES   type -> [(PS2 offset, declaration, PS2 size)]: replaces whatever Ghidra put at those bytes
  EXTRA_TYPES   types Ghidra has no struct for (the record a pointer above points to): name -> (PS2 size, fields)
  GLOBALS       the engine's globals, typed: (name, PS2 address, declaration)
  STATIC_METHODS  methods that take no 'this' (GCC 2 mangles them like instance methods)
  RETURNS       functions whose Ghidra return type is a 32-bit pointer/int stand-in: qualified name -> type
  PARAMS        free functions whose mangled parameter is an 'int' holding a pointer: name -> {index: type}

Field names stay Ghidra's ('field_0x1d8': the PS2 offset) so autoport keeps resolving them. Declarations are
'TYPE [*...]NAME[[N]]' with TYPE a scalar, 'struct X' or a function pointer typedef from dpl.h.
"""

# PS2 sizes of the scalar types used below
SCALAR_SIZE = {"int": 4, "unsigned int": 4, "float": 4, "uint32_t": 4, "uint16_t": 2, "uint8_t": 1, "short": 2,
               "unsigned short": 2, "char": 1, "unsigned char": 1, "bool": 1}

FIELD_FIXES = {
    # 0x33f460 phObjectGetMultiBase, 0x34a040 obLinkCreate: the multibody link record of an object (0 = none)
    # 0x33eda0 phObjectModelSet: the collision model
    # 0x33c1b8 phLineCollisionMultiple: +0x8 -> the BPDynamicObject, whose +0x1c is its static overlap cache
    # 0x33edf0 / 0x33edf8 phObject{Pre,Post}CollisionCallBackDataSet, 0x33eed0 / 0x33eed8 ...Data: the game's
    # user data words (a pointer: IPostCollisionCallbackHandle *, the runtime prop / fragment; or a small tag)
    # 0x354bb8 BPDynamics::AddObject: +0x8 = the object's BPDynamicObject record, bounds min / max at 0x50 / 0x60
    # (x at +0, z at +8); 0x355aa0 / 0x355e80 (dyNoCollisionsBetween(obj + 0x80, ...)): the DYdynamics at +0x80
    # 0x358bf8 obCreateObject: +0x4 = obHash(...) (the sort key, compared sltu by obSortObjectList 0x357d78)
    # 0x34a308 obLinkPosition: 0x10..0x4c is the 4x4 transform (0x44 = translation y, a float: lqc2/sqc2 rows)
    "OBobject": [(0x4, "unsigned int field_0x4", 4), (0x44, "float field_0x44", 4), (0x8, "struct BPDynamicObject *field_0x8", 4), (0xc, "struct PHcollisionModel *field_0xc", 4),
                 (0x50, "float m_boundsMin[4]", 16), (0x60, "float m_boundsMax[4]", 16),
                 (0x74, "void *field_0x74", 4), (0x78, "void *field_0x78", 4),
                 (0x80, "struct DYdynamics m_dynamics", 0x148),
                 (0x1d8, "struct OBlink *field_0x1d8", 4)],
    "PHbaseObj": [(0x4, "unsigned int field_0x4", 4), (0x8, "struct BPDynamicObject *field_0x8", 4), (0x50, "float m_boundsMin[4]", 16),
                  (0x60, "float m_boundsMax[4]", 16), (0x74, "void *field_0x74", 4),
                  (0x78, "void *field_0x78", 4), (0x80, "struct DYdynamics m_dynamics", 0x148),
                  # the same object as OBobject (code casts between them): its 0x1d4 list pointer keeps the PC
                  # offsets of both views equal
                  (0x1d4, "struct OBlist *field_0x1d4", 4),
                  (0x1d8, "struct OBlink *field_0x1d8", 4)],
    # 0x33b070 phEngineCreateEx (allocates 0x710 bytes and initialises every field below)
    "PHengine": [
        (0x0, "float field_0x0[4]", 16),                                    # gravity
        (0x10, "struct OBobject field_0x10", 0x1dc),                        # terrain dummy object
        # the callbacks keep their STABS function type names (empty structs in dpl.h): cast to call
        (0x204, "struct _func_int_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr *field_0x204", 4),
        (0x208, "struct _func_void_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr_MAv3_ptr *field_0x208", 4),
        (0x20c, "struct BPBroadphase *field_0x20c", 4),
        (0x210, "struct _func_void_MAv3_ptr_PHterrainData_ptr *field_0x210", 4),
        (0x214, "void *field_0x214", 4),
        (0x21c, "unsigned int field_0x21c[256]", 0x400),                    # collision groups [16][16]
        (0x61c, "struct PHmatrixCache *field_0x61c", 4),
        # 0x620: the line pseudo-object handed to the broadphase (PHbaseObj header: type, -, -, model,
        # transform, bounds); 0x6a0: its one box primitive; 0x700: its collision model
        (0x620, "int field_0x620", 4),
        (0x62c, "struct PHcollisionModel *field_0x62c", 4),
        (0x630, "float field_0x630[16]", 0x40),
        (0x690, "int field_0x690", 4),
        # 0x6a0: the proxy's box primitive and 0x700 its collision model, held by value (the proxy's model pointer
        # 0x62c = engine + 0x700; model.primitives = engine + 0x6a0): typed, so the PC layout matches what reads them
        (0x6a0, "struct PHprimitive field_0x6a0", 0x60),
        (0x700, "struct PHcollisionModel field_0x700", 0x10),
    ],
    # 0x3557e8 BPDynamics::InitialiseInPlace: g_ThePhysicsEngine->field_0x1fc (the object list) +0xc = the maximum
    # object count (lw)
    # 0x357a18 obCreateObjectList: 0x4 the n objects (0x1e0 apart), 0x8 the allocation stack of their pointers
    "OBlist": [(0x4, "struct OBobject *field_0x4", 4), (0x8, "struct UTallocationStack *field_0x8", 4),
               (0xc, "int field_0xc", 4)],
}

# The broadphase lives in memory carved from a UTmemoryBlock (BPBroadphase::SizeOf, utMemAllocate(n * 0x20), ...).
# USER DECISION (2026-12-11): the PC build uses PC-native layouts for these records (real pointer members, natural
# alignment) and carves PC-sized blocks: the code computes sizes with sizeof() of the PC types and the asm's rounding
# (utMemAlign 16). The comments keep the PS2 offsets / strides for reference; the tester maps typed records field by
# field. A SizeOf result / carved offset / raw block byte that differs only because of the PC sizes is intended.

EXTRA_TYPES = {
    # ---- multibody (articulated bodies, Featherstone) ----
    # 0x3469f8 obMultiListCreate carves the link records 0x3b0 apart and their four per-child arrays (p5 qwords
    # each at 0x340..0x34c, p5 words at 0x33c); 0x34a040 obLinkCreate / 0x34a180 obLinkBase initialise 0x320..0x394.
    # 0x000..0x31f: VU0 quadwords only (lqc2 / sqc2 / lq / sq, 0x34a308 obLinkPosition, 0x34aac0 obLinkInit,
    # 0x34b098 obLinkIterateDown, 0x34e670 dyLinkIaDown): 0xc0 / 0xd0 / 0xe0 rotation rows, 0x100..0x13c the 4x4
    # local transform, 0x160..0x21f the 6x6 articulated inertia (6 spatial columns), 0x220 / 0x240 / 0x280 spatial
    # vectors. 0x320.. words: 0x32c the parent object (0 = base), 0x330 the joint kind (0 free, 1 revolute,
    # 2 prismatic: 0x34a8e0 obLinkVelocity), 0x334 the parent's child slot, 0x338 / 0x33c the children,
    # 0x36c / 0x380 ints (lw / sw only), the others floats (lwc1 / swc1).
    "OBlink": (0x3b0, [(o, f"float field_0x{o:x}[4]") for o in range(0, 0x320, 0x10)] + [
        (0x320, "struct OBmultilist *field_0x320"), (0x324, "struct OBmulti *field_0x324"),
        (0x328, "int field_0x328"), (0x32c, "struct OBobject *field_0x32c"), (0x330, "int field_0x330"),
        (0x334, "int field_0x334"), (0x338, "int field_0x338"), (0x33c, "struct OBobject **field_0x33c"),
        (0x340, "struct MAv3 *field_0x340"), (0x344, "struct MAv3 *field_0x344"),
        (0x348, "struct MAv3 *field_0x348"), (0x34c, "struct MAv3 *field_0x34c")] +
        [(o, f"float field_0x{o:x}") for o in range(0x350, 0x36c, 4)] + [(0x36c, "int field_0x36c")] +
        [(o, f"float field_0x{o:x}") for o in range(0x370, 0x380, 4)] + [(0x380, "int field_0x380")] +
        [(o, f"float field_0x{o:x}") for o in range(0x384, 0x3b0, 4)]),
    # 0x3469f8 obMultiListCreate (PS2 0x30 apart): 0x0 the link count, 0x4 the owning list, 0x8 awake flag
    # (0x34d840 obMultiWakeUp), 0x20 / 0x24 the joint positions / velocities (floats), 0x28 the links (OBobject *),
    # one per link (p4 words each); 0x34a2b0 obLinkSetJointPos indexes 0x20 by the link's 0x328; 0x10: a
    # quadword (0x347290 obLinkGround: lq / sq of its p6 there)
    "OBmulti": (0x30, [(0x0, "int field_0x0"), (0x4, "struct OBmultilist *field_0x4"), (0x8, "int field_0x8"),
                       (0xc, "int field_0xc"), (0x10, "float field_0x10[4]"),
                       (0x20, "float *field_0x20"), (0x24, "float *field_0x24"),
                       (0x28, "struct OBobject **field_0x28"), (0x2c, "int field_0x2c")]),
    # 0x3469f8 obMultiListCreate (allocates 0x20): block, the p3 multis and their allocation stack, the p3 * p4
    # links and theirs, then p3 (max multis), p4 (links per multi), p5 (children per link)
    "OBmultilist": (0x20, [(0x0, "struct UTmemoryBlock *field_0x0"), (0x4, "struct OBmulti *field_0x4"),
                           (0x8, "struct UTallocationStack *field_0x8"), (0xc, "struct OBlink *field_0xc"),
                           (0x10, "struct UTallocationStack *field_0x10"), (0x14, "int field_0x14"),
                           (0x18, "int field_0x18"), (0x1c, "int field_0x1c")]),
    # spatial vector (0x34e0e0 dyLinkImpulseResponse, 0x34e1e0 dyMultiImpulseResponse): linear, angular quadwords
    "MAvs": (0x20, [(0x0, "float field_0x0[4]"), (0x10, "float field_0x10[4]")]),
    # spatial 6x6 matrix: 6 spatial columns (0x34d888 dyLinkCollisionMatrix copies 0xc0 bytes, 0x20 per column)
    "MAms": (0xc0, [(0x0, "struct MAvs field_0x0[6]")]),
    # BPBroadphase + 0xc (0x33ebc8); its BPDynamicObjectList at +0x8 (0x33e718). 0x3557e8 InitialiseInPlace
    # (owner, block, the object list, the x / z coordinate lists, the overlap table), 0x354bb8 AddObject (object
    # count at 0x2f68), 0x355330 GetSingleObjectCollisionList / 0x3da5f0 GetNextSOCLPair (50 result pairs)
    "BPDynamics": (0x3294, [
        (0x0, "struct BPBroadphase *m_broadphase"), (0x4, "struct UTmemoryBlock *m_block"),
        (0x8, "struct BPDynamicObjectList field_0x8"),
        (0x24, "struct BPCoordList m_xCoords"), (0x40, "struct BPCoordList m_zCoords"),
        (0x5c, "struct BPOverlapTable m_overlapTable"),
        (0x2f68, "int m_numObjects"), (0x2f6c, "int m_soclIndex"), (0x2f70, "int m_soclCount"),
        (0x2f74, "struct BPObjectPair m_soclPairs[50]")]),
    # 0x354960 BPDynamicObjectList::InitialiseInPlace / 0x354a08 Reset: n objects (0x20 apart) and n
    # BPStaticOverlaps (0x818 apart) carved from the block; active / free lists of objects
    "BPDynamicObjectList": (0x1c, [
        (0x0, "struct UTmemoryBlock *m_block"), (0x4, "int m_maxObjects"), (0x8, "uint8_t m_coordsToAdd"),
        (0xc, "struct BPDynamicObject *m_objects"), (0x10, "struct BPDynamicObject *m_activeHead"),
        (0x14, "struct BPDynamicObject *m_freeHead"), (0x18, "struct BPStaticOverlaps *m_staticOverlaps")]),
    # one element of BPDynamicObjectList.m_objects: the object, its 4 BPCoords (x min / max, z min / max),
    # list links, its BPStaticOverlaps
    "BPDynamicObject": (0x20, [
        (0x0, "struct OBobject *m_object"), (0x4, "struct BPCoord *m_coords[4]"),
        (0x14, "struct BPDynamicObject *m_next"), (0x18, "struct BPDynamicObject *m_prev"),
        (0x1c, "struct BPStaticOverlaps *m_staticOverlaps")]),
    # 0x35c3f8 BPCoordList::InitialiseInPlace / 0x35c468 Reset (n coords 0x18 apart), 0x35bcd8 RestoreCoherence,
    # 0x35bec8 BPCoord::Update: free list, coordinates still to add, the sorted list (head, tail)
    "BPCoordList": (0x1c, [
        (0x0, "struct UTmemoryBlock *m_block"), (0x4, "int m_maxCoords"), (0x8, "struct BPCoord *m_coords"),
        (0xc, "struct BPCoord *m_freeHead"), (0x10, "struct BPCoord *m_toAddHead"), (0x14, "struct BPCoord *m_head"),
        (0x18, "struct BPCoord *m_tail")]),
    # 0x35bec8 BPCoord::Update, 0x354bb8 AddObject: value, owner index in the object list, kind (bit 0: max),
    # 'still to add' flag, sorted-list links
    "BPCoord": (0x18, [
        (0x0, "float m_value"), (0x4, "uint8_t m_object"), (0x8, "int m_kind"), (0xc, "uint8_t m_toAdd"),
        (0x10, "struct BPCoord *m_next"), (0x14, "struct BPCoord *m_prev")]),
    # 0x355fa0 BPOverlapTable::InitialiseInPlace, 0x3559d8 Reset (2000 overlaps 6 bytes apart, 0 = none),
    # 0x355e80 AddOverlapToList, 0x3561b8 RemoveOverlapFromList, 0x356110 GetNextPair (the pair it hands out)
    "BPOverlapTable": (0x2f0c, [
        (0x0, "struct UTmemoryBlock *m_block"), (0x4, "struct BPDynamicObjectList *m_objectList"),
        (0x8, "int m_maxObjects"), (0xc, "uint16_t *m_table"), (0x10, "struct BPOverlap m_overlaps[2000]"), (0x2ef0, "unsigned int m_iterator"),
        (0x2ef4, "uint16_t m_freeHead"), (0x2ef6, "uint16_t m_usedHead"), (0x2ef8, "int m_numOverlaps"),
        (0x2efc, "struct BPObjectPair m_pair")]),
    "BPOverlap": (0x6, [(0x0, "uint8_t m_objA"), (0x1, "uint8_t m_objB"), (0x2, "uint16_t m_next"),
                        (0x4, "uint16_t m_prev")]),
    # 0x340950 _utStackInitialise: block, capacity, count, the item array (n pointers right after the record)
    "UTstack": (0x10, [(0x0, "struct UTmemoryBlock *m_block"), (0x4, "unsigned int m_maxItems"),
                       (0x8, "int m_numItems"), (0xc, "char **m_items")]),
    # 0x3da508 _utASinitialise, 0x357a18 obCreateObjectList, 0x357e70 obFreeObject, 0x358b68: an array of n + 1
    # item pointers (begin .. end = begin + n), a 'used' reference growing from begin (index, slot) and a 'free'
    # reference (index counts down from n, slot = begin + index); the iterators (8 bytes apart on the PS2) are
    # pushed on a UTstack and moved when an item is removed
    "_UTitemReference": (0x8, [(0x0, "int m_index"), (0x4, "char **m_item")]),
    # 0x3580c0 obEvolveAll: an iterator popped off the stack gets its owner at +0 and walks +4 begin .. used
    "UTasIterator": (0x8, [(0x0, "struct UTallocationStack *m_owner"), (0x4, "char **m_item")]),
    # 0x342d88 GetBoxPenetration / 0x342a20 PointFaceCheck (two of them 0x80 apart in the model scratchpad): the
    # unit axes, the centre, the axes scaled by the half extents, the half extents
    "BoxInfo": (0x80, [(0x0, "float m_axis[3][4]"), (0x30, "float m_centre[4]"), (0x40, "float m_halfAxis[3][4]"),
                       (0x70, "float m_extent[4]")]),
    # 0x342e80 GetCylinderPenetration (two on the stack 0x40 apart): the unit axis, the centre, the axis scaled
    # by the PHcylinder height, its radius / height
    "CylinderInfo": (0x40, [(0x0, "float m_axis[4]"), (0x10, "float m_centre[4]"), (0x20, "float m_halfAxis[4]"),
                            (0x30, "float m_radius"), (0x34, "float m_height"), (0x38, "float m_pad[2]")]),
    "UTallocationStack": (0x28, [
        (0x0, "struct UTmemoryBlock *m_block"), (0x4, "struct UTstack *m_stack"),
        (0x8, "struct UTasIterator *m_iterators"), (0xc, "struct _UTitemReference m_used"),
        (0x14, "struct _UTitemReference m_free"), (0x1c, "unsigned int m_maxItems"), (0x20, "char **m_end"),
        (0x24, "char **m_begin")]),
    # 0x3da4a8 flags::clearall, 0x350dd0 (the word array follows the flags in the object cache)
    "flags": (0x8, [(0x0, "unsigned int *m_words"), (0x4, "unsigned int m_numBits")]),
    # 0x33b070 phEngineCreateEx, 0x33c3e0 phInstanceTransform, 0x33e9b0 / 0x33ea00: 197 cached instance matrices,
    # a scratch matrix, the instance each slot holds (-1: none), the 'used' bitset (flags: words, bit count)
    "PHmatrixCache": (0x34c4, [
        (0x0, "float field_0x0[197][16]"), (0x3140, "float field_0x3140[16]"),
        (0x3180, "struct static_inst__Instance *field_0x3180[197]"), (0x3494, "struct PHflags *field_0x3494"),
        (0x34a0, "struct PHflags field_0x34a0"), (0x34a8, "unsigned int field_0x34a8[7]")]),
    "PHflags": (0x8, [(0x0, "unsigned int *field_0x0"), (0x4, "unsigned int field_0x4")]),
    # 0x33ea80 phResetObjectCache: 194 slots ending at 0x6490 (-1: none)
    # 0x33ea80 phResetObjectCache: -1 into the 194 words 0x618c..0x6490 of the object cache (the CObjectCache
    # below; was 4 bytes off at 0x6188, which holds a flags pointer)
    "PHobjectCache": (0x64e8, [(0x618c, "int field_0x618c[195]")]),
    # ---- static broadphase (regions of quad-tree nodes over the static instances) ----
    # 0x350dd0 BPBroadphase::InitialiseInPlace, 0x353e08 SizeOf (0x13800 + regions * 0x1e0 + ...): block, the
    # regions (0x1e0 apart), their count; the dynamics (0x33ebc8 phObjectKill: +0xc); 0x32a4..0x32ac / 0x32b0..0x32b8
    # the two static-overlap margin sets (x, y, z: 0x353268 UpdateStaticCollisions, init -1, -1, 2); 0x32bc the
    # object cache; 0x32c0 the 0x7d0 static pairs found by the region walk (0x356240), 0x32c4 their count;
    # 0x32c8 ten additional pairs, 0x3368 their count (0x354108 AddAdditionalOverlapPair); 0x336c the registered
    # model lists (0x353f78, 0x354498 GetCollisionModel: ref >> 11); 0x33ec / 0x33f0 the pair iterator (phase,
    # index: 0x354070 GetFirstPair; 0x351340 GetNextPairInternal: 0x33f4 the dynamic object whose static overlaps are
    # being walked); 0x33f8 the overlap-pair pool (g_pOverlapPairsPool)
    "BPBroadphase": (0x13800, [
        (0x0, "struct UTmemoryBlock *m_block"), (0x4, "struct BPRegion *m_regions"),
        (0x8, "unsigned int m_numRegions"), (0xc, "struct BPDynamics field_0xc"),
        (0x32a0, "int field_0x32a0"), (0x32a4, "float field_0x32a4"), (0x32a8, "float field_0x32a8"),
        (0x32ac, "float field_0x32ac"), (0x32b0, "float field_0x32b0"), (0x32b4, "float field_0x32b4"),
        (0x32b8, "float field_0x32b8"), (0x32bc, "struct CObjectCache *m_objectCache"),
        (0x32c0, "struct BPObjectPair *m_staticPairs"), (0x32c4, "int m_numStaticPairs"),
        (0x32c8, "struct BPObjectPair m_additionalPairs[10]"), (0x3368, "int m_numAdditionalPairs"),
        (0x336c, "struct MMmodelList *m_modelLists[32]"), (0x33ec, "int m_pairPhase"), (0x33f0, "int m_pairIndex"),
        (0x33f4, "struct BPDynamicObject *m_pairObject"), (0x33f8, "struct BPPairListElementPool m_pairPool")]),
    # 0x356240 / 0x356560 / 0x356aa8 / 0x357130 (BPRegion.cpp), 0x353f18 DeleteRegion (0x1e0 apart): owner, the
    # region's statics, its instance state; 0xc the child visiting order; 0x20 / 0xe0 the line(s) bounds min / max
    # (12 lines: 0x356aa8); 0x1a0 the object being placed, its bounds 0x1b0 / 0x1c0 (x at +0, z at +8); 0x1d0 the
    # object-type mask (bit 0: animated statics, bit 1: others); 0x1d4 / 0x1d8 the line parameters / results,
    # 0x1dc the line count
    "BPRegion": (0x1e0, [
        (0x0, "struct BPBroadphase *m_broadphase"), (0x4, "struct BPstatics *m_statics"),
        (0x8, "struct InstanceState *m_instanceState"), (0xc, "int m_quadOrder[4]"), (0x1c, "int field_0x1c"),
        (0x20, "float m_lineMin[12][4]"), (0xe0, "float m_lineMax[12][4]"), (0x1a0, "struct PHbaseObj *m_object"),
        (0x1a4, "int field_0x1a4[3]"), (0x1b0, "float m_objMin[4]"), (0x1c0, "float m_objMax[4]"),
        (0x1d0, "unsigned int m_typeMask"), (0x1d4, "struct PHLineCollisionParameters *m_lineParams"),
        (0x1d8, "struct PHLineCollisionResult *m_lineResult"), (0x1dc, "int m_numLines")]),
    # 0x3575d0 AddOverlapNodeChildren, 0x353268 UpdateStaticCollisions (on the stack: m_nodes = &m_store):
    # a 32-entry ring (0x3da5e0 increment / 0x3da638 decrement) of (region, node) kept sorted by level
    "BPNodeStore": (0x20c, [
        (0x0, "struct BPOverlapNode *m_nodes"), (0x4, "struct BPOverlapNode m_store[32]"),
        (0x104, "int m_level[32]"), (0x184, "int m_parentLevel[32]"), (0x204, "int m_head"), (0x208, "int m_tail")]),
    # 0x350dd0 BPBroadphase::InitialiseInPlace, 0x3545d8 CObjectCache::GetObject: 195 object records (PHbaseObj,
    # 0x80 apart on the PS2) hashed by the PHstaticObject address % 97 (bank 0 / overflow record 97 at m_altObjects,
    # bank 1 at index + 98), m_altObjects = scratchpad + 0x400 when m_useAlt; the keys (-1: free); two 'used' bitsets
    "CObjectCache": (0x64e8, [
        (0x0, "struct PHbaseObj m_objects[195]"), (0x6180, "struct PHbaseObj *m_altObjects"),
        (0x6184, "int m_useAlt"), (0x6188, "struct flags *m_usedB"), (0x618c, "int m_keys[195]"),
        (0x6498, "struct flags *m_usedA"), (0x649c, "int field_0x649c"), (0x64a0, "struct flags m_flagsA"),
        (0x64a8, "unsigned int m_wordsA[7]"), (0x64c4, "struct flags m_flagsB"), (0x64cc, "unsigned int m_wordsB[7]")]),
}

GLOBALS = [
    ("g_TheMatrixCache", 0x40bfa4, "struct PHmatrixCache *g_TheMatrixCache"),
    ("g_ThePhysicsEngine", 0x40bfa8, "struct PHengine *g_ThePhysicsEngine"),
    ("g_ResetRegisterCounter", 0x40bfc0, "int g_ResetRegisterCounter"),
    ("g_theObjectCache", 0x40bfc4, "struct CObjectCache *g_theObjectCache"),   # 0x350dd0 stores the cache
    ("BPBroadphase__m_engine", 0x453a58, "struct PHengine *BPBroadphase__m_engine"),  # ELF _12BPBroadphase$m_engine
    ("iModelLastIntersected", 0x4bbc20, "int iModelLastIntersected"),   # 0x341870 mmLineSegmentIntercept: hit index
    ("_closestPoints", 0x4bbbb0, "struct PHclosestPoints _closestPoints"),   # 0x340ef0 mmCollisionDetection: the result it hands out
    ("vel", 0x4bbb80, "float vel[4]"),            # 0x33ee48 phObjectVelocity's result
    ("angvel", 0x4bbba0, "float angvel[4]"),      # 0x33eef8 phObjectAngularVelocity's result
    ("g_staticBigInitialiser", 0x4bbc10, "float g_staticBigInitialiser[4]"),  # ELF 16-byte OBJECT; 0x3420b0 / 0x342188
                                                  # mmBuildLoose/TightBounds: lq as the empty min (max = -it)
    ("g_pOverlapPairsPool", 0x4bbc24, "struct BPPairListElementPool *g_pOverlapPairsPool"),  # ELF GLOBAL; BPStaticOverlap ResetLevel
]

# (demangled spellings, as gen_port_headers.dm_type reads them)
RETURNS = {
    "phObjectGetMultiBase": "OBobject *",                 # 0x33f460: Ghidra says int (a 32-bit pointer)
    "phObjectGetJointPos": "float",                       # 0x33f440: Ghidra says undefined4; returns in $f0
    "phBoxCollisionWithWorld": "int",                    # 0x33f5e0: Ghidra says void; returns the hit count of
                                                          # phBoxPrimitiveCollisionWithWorld (CVehicle::ExpandedBoundingBoxCheck)
    "phObjectModelGet": "PHcollisionModel *",             # 0x33ede8: returns field 0xc
    "phObjectVelocity": "float *",                        # 0x33ee48: &field_0x90 or vel
    "phObjectAngularVelocity": "float *",                 # 0x33eef8: &field_0x150 or angvel
    "utMemBlockSizeOf": "unsigned int",                   # 0x350d18: a size, added by its callers
    "utStackSizeOf": "unsigned int",                      # 0x340930: utMemAlign(n * 4 + 0x10) in $2
    "utStackPopItem": "char *",                           # 0x340900: the popped item (pushed as char *)
    "phGetModel": "PHcollisionModel *",                   # 0x3425f8: &models[i] (MMmodelList +8 holds the relocated
                                                          # 32-bit array address, 16-byte PS2 models) or 0
    "phObjectPreCollisionCallBackData": "void *",         # 0x33eed0: field 0x74 (user data, see FIELD_FIXES)
    "phObjectPostCollisionCallBackData": "void *",        # 0x33eed8: field 0x78
    "BPBroadphase::GetObjectB": "PHbaseObj *",            # the pair's object B
    "CObjectCache::GetObject": "PHbaseObj *",
    "BPBroadphase::GetCollisionModel": "PHcollisionModel *",
    "BPBroadphase::CreateRegion": "BPRegion *",            # 0x3510d8: the free region it set up, or 0   # 0x354498: phGetModel(list, ref & 0x7ff) or 0             # 0x3545d8: the cache record (0x80-byte PHbaseObj) or 0
    "BPBroadphase::GetExportedInstanceObjectB": "static_inst::Instance *",
    # Ghidra says undefined8 (no return type it could read): the asm sets $2 on every path
    "dyUpdateState": "int",                               # 0x3406a0: always 0
    "obCreateObjectList": "int",                          # 0x357a18: always 0
    "obObjToObjCollision": "int",                         # 0x358f80
    "obObjectToTerrainCollision": "int",                  # 0x3590b0
    "mmPrimitiveDetection": "int",                        # 0x341620
    "mmClipLineToPrim": "int",                            # 0x342580
    "GetClosestPointsBetweenEdges": "int",                # 0x342648
    "PointFaceCheck": "int",                              # 0x342a20 (0 / 1)
    "EdgeEdgeCheck": "int",                               # 0x342b70, 0x3444f0
    "PointFaceCheck1": "int",                             # 0x3433c8, 0x343ea0
    "PointFaceCheck2": "int",                             # 0x343620, 0x344068
    "PointFaceCheck3": "int",                             # 0x3443a0
    "EdgeEdgeCheck2": "int",                              # 0x3447d0
    "ClipLineToCylinder": "int",                          # 0x344c00
    "ClipLineToSphere": "int",                            # 0x344ef0
    "GetSpherePenetration": "int",                        # 0x344ff0
    "GetCylinderSpherePenetration": "int",                # 0x3455f0
    "GetBoxSpherePenetration": "int",                     # 0x3450a8: returns the hit word (lw 0x34) / 0 in $2
    "dyAlgebraic": "int",                                 # 0x35bad0: always 0
    "dyCollision": "int",                                 # 0x359908: 5 / 6 (obResolveCollision tests == 5)
    "phAddItemToLog": "int",                              # 0x33e8f0: always 0
    "mmNormalOfClosestFace": "MAv3",                      # 0x341d00: the normal in $2 (128-bit; 0x341870 qmtc2 $2)
    "dyLinkImpulseResponse": "MAvs",                      # 0x34e0e0: returns the MAvs by value ($4 = result,
                                                          # $5 = the object, $6 = the MAvs: 0x34d888 / 0x34e1e0)
}


# (mangled-name parameter types are C 'int's; index from 0)
PARAMS = {
    "phObjectPreCollisionCallBackDataSet": {1: "void *"},    # 0x33edf0: sw $5, 0x74($4); callers pass this / tags
    "phObjectPostCollisionCallBackDataSet": {1: "void *"},   # 0x33edf8: sw $5, 0x78($4); callers pass &m_CBHandle
}


def decl_parts(decl):
    """'struct X **name[2][3]' -> ('struct X', 2, 'name', [2, 3]) (a leading alignas(N) is ignored)"""
    import re
    decl = re.sub(r"^\s*alignas\(\d+\)\s*", "", decl)
    m = re.fullmatch(r"\s*((?:[A-Za-z_]\w*\s+)*?[A-Za-z_]\w*)\s*(\**)\s*(\w+)((?:\[\d+\])*)\s*", decl)
    if not m:
        raise ValueError(f"physics_layouts: can't parse '{decl}'")
    dims = [int(x) for x in re.findall(r"\[(\d+)\]", m.group(4))]
    return m.group(1).strip(), len(m.group(2)), m.group(3), dims


# 128-bit data (the PS2 reads / writes it with lqc2 / sqc2 / lq / sq; the port with MAv4 / MAm4, 16-byte aligned
# SSE loads): a float that starts a vector or a matrix at a 16-aligned PS2 offset. The 64-bit pointers before
# it would otherwise leave it 8-aligned on the PC. gen_port_headers emits these fields alignas(16):
#   every float array whose last dimension is a multiple of 4 at a 16-aligned offset (vectors, matrices), and
#   the scalar first floats listed here (Ghidra splits the transform into single floats):
# 0x33f490 phObjectTransform / 0x34a308 obLinkPosition: the 4x4 transform at 0x10..0x4c
ALIGN16_SCALARS = {("PHbaseObj", 0x10), ("OBobject", 0x10)}


def align16(type_name, off, decl):
    """the declaration, alignas(16) when it starts 128-bit data (see ALIGN16_SCALARS)"""
    if decl.lstrip().startswith("alignas(") or off % 16:
        return decl
    base, stars, _, dims = decl_parts(decl)
    if base != "float" or stars:
        return decl
    if (dims and dims[-1] % 4 == 0) or (not dims and (type_name, off) in ALIGN16_SCALARS):
        return "alignas(16) " + decl
    return decl


# methods of the middleware classes that take no 'this' (the asm passes the first argument in $4):
# 0x353e08 BPBroadphase::SizeOf(count $4, objects $5), 0x355750 BPDynamics::SizeOf($4)
STATIC_METHODS = {"BPBroadphase::SizeOf", "BPDynamics::SizeOf"}
