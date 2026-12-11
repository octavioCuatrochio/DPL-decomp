// STATUS: PORTED intended: PC sizes (obSizeOfMultiList 0x346810 returns PC record sizes) untested: 0x3469f8 0x346ff8 0x347148 0x347290 0x347b10 0x348558 0x348cb0 0x349b00 0x34a180 0x34a208 0x34a2b0 0x34a2e8 0x34a040 (PS2 crashed on every input: OBlink.field_0x324 / OBobject.field_0x1d8 never valid in random inputs)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/multibody.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/multibody.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_vec.h"

// selection sort of the item slots begin + 1 .. end (inclusive) by item value (pointer, sltu); inlined in
// obMultiListCreate 0x3469f8 and obReInitMultiList 0x349eb0 (the utAS calls are real calls)
static void sort_free_items(UTallocationStack *as) {
	for (char **i = as->m_begin + 1; i < as->m_end; i++) {
		char **next = i + 1;
		char *minv = utASitemContents(i);
		char **mini = i;
		for (char **j = next; !(as->m_end < j); j++) {
			if (utASitemContents(j) < minv) {
				mini = j;
				minv = utASitemContents(mini);
			}
		}
		utASswapItems(mini, i);
	}
}

// the allocation stack's 'take a free item' (inlined in obMultiCreate 0x349f90 / obLinkCreate 0x34a040)
static char **take_free_item(UTallocationStack *as) {
	if ((unsigned int)as->m_free.m_index == as->m_maxItems)
		return nullptr;
	_utASincrementReference(&as->m_free);
	char **slot = as->m_free.m_item;
	*as->m_used.m_item = *slot;
	_utASincrementReference(&as->m_used);
	return slot;
}

// the allocation stack's 'give an item back' (inlined in obMultiKill 0x346ff8 / obMultiBreak 0x347148)
static void remove_item(UTallocationStack *as, char *item) {
	*as->m_used.m_item = item;          // sentinel: the search below always stops
	char **p = as->m_begin;
	while (utASitemContents(p) != item)
		p++;
	if (p != as->m_used.m_item) {
		*as->m_free.m_item = *p;
		_utASdecrementReference(&as->m_free);
		for (char **q = p; q < as->m_used.m_item; q++)
			q[0] = q[1];
		for (unsigned int i = 0; i < utStackMaxItems(as->m_stack); i++) {
			UTasIterator *it = &as->m_iterators[i];
			if (!(it->m_item < p))
				it->m_item = it->m_item - 1;
		}
		_utASdecrementReference(&as->m_used);
	}
}

// drop child slot k of parent: the later slots move down one (their links' 0x334 too), the count drops, the freed
// last slot is zeroed (inlined in obLeafLinkBreak 0x348558 / obLinkBreak 0x348cb0)
static void unlink_child(OBobject *parent, int k) {
	OBlink *P = parent->field_0x1d8;
	while (k < P->field_0x338 - 1) {
		P->field_0x33c[k] = P->field_0x33c[k + 1];
		OBlink *CL = parent->field_0x1d8->field_0x33c[k]->field_0x1d8;
		CL->field_0x334 = CL->field_0x334 - 1;
		P = parent->field_0x1d8;
		P->field_0x340[k] = P->field_0x340[k + 1];
		P = parent->field_0x1d8;
		P->field_0x344[k] = P->field_0x344[k + 1];
		P = parent->field_0x1d8;
		P->field_0x348[k] = P->field_0x348[k + 1];
		P = parent->field_0x1d8;
		P->field_0x34c[k] = P->field_0x34c[k + 1];
		P = parent->field_0x1d8;
		k++;
	}
	P = parent->field_0x1d8;
	P->field_0x338 = P->field_0x338 - 1;
	P = parent->field_0x1d8;
	P->field_0x33c[P->field_0x338] = nullptr;
	memset(&P->field_0x340[P->field_0x338], 0, 16);
	memset(&P->field_0x344[P->field_0x338], 0, 16);
	memset(&P->field_0x348[P->field_0x338], 0, 16);
	memset(&P->field_0x34c[P->field_0x338], 0, 16);
}

// The rigid inverse obLinkUpdateX 0x349230 builds inline (the same VU0 sequence in its three branches): D = the
// transpose of S lane by lane, D0..D2.w = z, then D3 = -(D * (S3.xyz, 1)).xyz with w = one.
static void link_inverse(float *d0, float *d1, float *d2, float *d3, const float *s0, const float *s1,
                         const float *s2, const float *s3, float z, float one) {
	const VF V0 = vf0();
	VF v1, v2, v3, v4, v5, v6, acc;
	v4 = vf_ld(s0);
	vf_st(d0, v4);
	v2 = vf_ld(s1);
	vf_st(d1, v2);
	memcpy(d2, s2, 16);
	memcpy(d3, s3, 16);
	v1 = vf_ld(d0);
	vaddbc(v1, V0, v2, 0, VY);
	vf_st(d0, v1);
	v2 = vf_ld(d2);
	vaddbc(v1, V0, v2, 0, VZ);
	vf_st(d0, v1);
	v2 = vf_ld(d3);
	vmulbc(v1, V0, v2, 0, VW);
	vf_st(d0, v1);
	v2 = vf_ld(d1);
	v3 = vf_ld(d2);
	vaddbc(v2, V0, v4, 1, VX);
	v1 = vf_ld(d3);
	vaddbc(v3, V0, v4, 2, VX);
	vaddbc(v1, V0, v4, 3, VX);
	vf_st(d1, v2);
	vf_st(d2, v3);
	vaddbc(v2, V0, v3, 1, VZ);
	vf_st(d3, v1);
	v4 = v1;
	v5 = vf_ld(d1);
	vf_st(d1, v2);
	vaddbc(v3, V0, v5, 2, VY);
	vaddbc(v4, V0, v5, 3, VY);
	vmulbc(v2, V0, v1, 1, VW);
	vf_st(d2, v3);
	vf_st(d3, v4);
	vf_st(d1, v2);
	vaddbc(v4, V0, v3, 3, VZ);
	v1 = vf_ld(d3);
	vmulbc(v3, V0, v1, 2, VW);
	vf_st(d3, v4);
	vf_st(d2, v3);
	d0[3] = z;
	d1[3] = z;
	d2[3] = z;
	v3 = vf_ld(s3);
	vadd(v3, V0, v3, VXYZ);
	v1 = v3;
	vsub(v1, V0, V0, VW);
	v5 = vf_ld(d3);
	v4 = vf_ld(d1);
	vmul(v1, V0, V0, VW);
	v2 = vf_ld(d2);
	v6 = vf_ld(d0);
	vmulabc(acc, v6, v1, 0, VXYZW);
	vmaddabc(acc, v4, v1, 1, VXYZW);
	vmaddabc(acc, v2, v1, 2, VXYZW);
	vmaddbc(v1, acc, v5, v1, 3, VXYZW);
	vsub(v1, V0, V0, VW);
	vmuls(v1, v1, -1.0f, VXYZ);
	d3[0] = v1.v[0];
	d3[1] = v1.v[1];
	d3[2] = v1.v[2];
	d3[3] = one;
}

// The two joint frames obLinkGround 0x347290 / obLinkJoin 0x347b10 write: 0x80..0xb0 = (ref made perpendicular to
// the axis, axis x that, the axis, the origin) in the parent's frame; 0x40..0x70 = the rigid inverse of the same
// frame built from the child-side axis / ref / origin (rows: ref', axis' x ref', axis', origin')
static void link_frames(OBobject *o, struct MAv3 *axisA, struct MAv3 *refA, struct MAv3 *originA, struct MAv3 *axisB,
                        struct MAv3 *refB, struct MAv3 *originB) {
	OBlink *L = o->field_0x1d8;
	VF na = vnorm(vf_ld((float *)axisA));
	L->field_0xa0[0] = na.v[0];
	L->field_0xa0[1] = na.v[1];
	L->field_0xa0[2] = na.v[2];
	L->field_0xa0[3] = 0.0f;
	VF nr = vnorm(vproj_out(vf_ld((float *)refA), na));
	L->field_0x80[0] = nr.v[0];
	L->field_0x80[1] = nr.v[1];
	L->field_0x80[2] = nr.v[2];
	L->field_0x80[3] = 0.0f;
	VF c = na;
	vcross(c, na, nr);
	L->field_0x90[0] = c.v[0];
	L->field_0x90[1] = c.v[1];
	L->field_0x90[2] = c.v[2];
	L->field_0x90[3] = 0.0f;
	L->field_0xb0[0] = ((float *)originA)[0];
	L->field_0xb0[1] = ((float *)originA)[1];
	L->field_0xb0[2] = ((float *)originA)[2];
	L->field_0xb0[3] = 1.0f;
	VF nb = vnorm(vf_ld((float *)axisB));
	VF nrb = vnorm(vproj_out(vf_ld((float *)refB), nb));
	VF cb = nb;
	vcross(cb, nb, nrb);
	float m[4][4] = {{nrb.v[0], nrb.v[1], nrb.v[2], 0.0f}, {cb.v[0], cb.v[1], cb.v[2], 0.0f},
	                 {nb.v[0], nb.v[1], nb.v[2], 0.0f},
	                 {((float *)originB)[0], ((float *)originB)[1], ((float *)originB)[2], 1.0f}};
	L = o->field_0x1d8;
	link_inverse(L->field_0x40, L->field_0x50, L->field_0x60, L->field_0x70, m[0], m[1], m[2], m[3], 0.0f, 1.0f);
}

// revolute joints: 0x140 = origin x unit axis, 0x150 = axis x 0x140 (obLinkGround / obLinkJoin)
static void link_revolute_arm(OBobject *o, struct MAv3 *origin, struct MAv3 *axis) {
	OBlink *L = o->field_0x1d8;
	VF n = vnorm(vf_ld((float *)axis));
	VF a = vf_ld((float *)origin);
	VF r = a;
	vcross(r, a, n);
	vf_st(L->field_0x140, r);
	L = o->field_0x1d8;
	VF b = vf_ld((float *)axis);
	VF r2 = b;
	vcross(r2, b, vf_ld(L->field_0x140));
	vf_st(L->field_0x150, r2);
}

// q (v, 0) q* on the VU0 (obLeafLinkBreak 0x348558 / obLinkBreak 0x348cb0: a link's body-frame velocity back
// to the world frame); w of the result is 0
static VF quat_rotate(VF q, VF v) {
	const VF V0 = vf0();
	VF v7 = v, v4, t2 = q, t8 = q, v5, v2, v6;
	vmulbc(v7, v7, V0, 3, VXYZW);
	vsub(v7, V0, V0, VW);
	vmul(v4, q, v7, VXYZW);
	vaddbc(v4, v4, v4, 1, VX);
	vaddbc(v4, v4, v4, 2, VX);
	vmulbc(v4, V0, v4, 0, VW);
	vmulbc(t2, q, v7, 3, VXYZ);
	vmulbc(v4, v7, q, 3, VXYZ);
	vadd(v4, v4, t2, VXYZ);
	vcross(t8, q, v7);
	vmul(v7, q, v7, VW);
	vadd(v4, v4, t8, VXYZ);
	v5 = q;
	vsub(v5, V0, q, VXYZ);
	vmul(v5, V0, q, VW);
	vsub(v4, v7, v4, VW);
	vmul(v2, v4, v5, VXYZW);
	vaddbc(v2, v2, v2, 1, VX);
	vaddbc(v2, v2, v2, 2, VX);
	vmulbc(v2, V0, v2, 0, VW);
	v6 = v4;
	vmulbc(v6, v4, v5, 3, VXYZ);
	vmulbc(v2, v5, v4, 3, VXYZ);
	vadd(v2, v2, v6, VXYZ);
	vcross(v6, v4, v5);
	vmul(v4, v4, v5, VW);
	vadd(v2, v2, v6, VXYZ);
	vsub(v2, v4, v2, VW);
	vsub(v2, V0, V0, VW);
	return v2;
}


// 0x346810 obSizeOfMultiList
int obSizeOfMultiList(int p1, int p2, int p3) {
	// PS2 sizes 0x20, n * 0x30, 0x28, (n + 1) * 4, 4, 4, p2 * 0x3b0 * n, 4, 0x10, 0x10: the PC sizes of the same
	// records (user decision). The per-multi and per-link arrays are counted the PS2 way (one aligned element
	// times the count; six qword arrays per link where obMultiListCreate carves four).
	unsigned int n = (unsigned int)p1, links = (unsigned int)p2, kids = (unsigned int)p3;
	unsigned int list = utMemAlign(sizeof(OBmultilist));
	unsigned int multis = utMemAlign(n * (unsigned int)sizeof(OBmulti));
	unsigned int as = utMemAlign(sizeof(UTallocationStack));
	unsigned int stack = utMemAlign(utStackSizeOf(0));
	unsigned int iters = utMemAlign(0);
	unsigned int items = utMemAlign((n + 1) * (unsigned int)sizeof(char *));
	unsigned int multiAs = utMemAlign(as + stack + iters + items);
	unsigned int jointWord = utMemAlign(sizeof(float));
	unsigned int linkWord = utMemAlign(sizeof(OBobject *));
	unsigned int linkRecs = utMemAlign(links * (unsigned int)sizeof(OBlink) * n);
	unsigned int as2 = utMemAlign(sizeof(UTallocationStack));
	unsigned int nl = n * links;
	unsigned int stack2 = utMemAlign(utStackSizeOf(0));
	unsigned int iters2 = utMemAlign(0);
	unsigned int items2 = utMemAlign((nl + 1) * (unsigned int)sizeof(char *));
	unsigned int linkAs = utMemAlign(as2 + stack2 + iters2 + items2);
	unsigned int childWord = utMemAlign(sizeof(OBobject *));
	unsigned int childQ1 = utMemAlign(sizeof(MAv3));
	unsigned int childQ2 = utMemAlign(sizeof(MAv3));
	unsigned int q2 = childQ2 * kids * n * links;
	unsigned int q1 = childQ1 * kids * n * links;
	unsigned int total = list + multis + multiAs + ((jointWord * n * links) << 1) + linkWord * n * links + linkRecs +
	                     linkAs + childWord * kids * n * links + q1 * 3;
	return (int)(total + q2 * 3);
}

// 0x3469f8 obMultiListCreate
void obMultiListCreate(OBmultilist **p1, UTmemoryBlock *p2, int p3, int p4, int p5) {
	UTallocationStack *as;
	utMemAllocate(p2, sizeof(OBmultilist), (char **)p1);
	(*p1)->field_0x18 = p4;
	(*p1)->field_0x14 = p3;
	(*p1)->field_0x1c = p5;
	(*p1)->field_0x0 = p2;
	// PS2: p3 * 0x30; PC: the PC record size
	utMemAllocate(p2, (unsigned int)p3 * (unsigned int)sizeof(OBmulti), (char **)&(*p1)->field_0x4);
	OBmultilist *list = *p1;
	utMemAllocate(p2, sizeof(UTallocationStack), (char **)&as);
	utStackCreate(p2, 0, &as->m_stack);
	utMemAllocate(p2, 0, (char **)&as->m_iterators);
	utMemAllocate(p2, (unsigned int)(p3 + 1) * (unsigned int)sizeof(char *), (char **)&as->m_begin);
	_utASinitialise(as, p2, as->m_begin, (unsigned int)p3, as->m_iterators, 0);
	list->field_0x8 = as;
	for (int i = 0; i < p3; i++) {
		UTallocationStack *s = (*p1)->field_0x8;
		OBmulti *multi = &(*p1)->field_0x4[i];
		if (s->m_free.m_index != s->m_used.m_index) {
			*s->m_free.m_item = (char *)multi;
			_utASdecrementReference(&s->m_free);
		}
		// PS2: p4 words each; PC: floats, floats, OBobject pointers
		utMemAllocate(p2, (unsigned int)p4 * (unsigned int)sizeof(float), (char **)&(*p1)->field_0x4[i].field_0x20);
		utMemAllocate(p2, (unsigned int)p4 * (unsigned int)sizeof(float), (char **)&(*p1)->field_0x4[i].field_0x24);
		utMemAllocate(p2, (unsigned int)p4 * (unsigned int)sizeof(OBobject *), (char **)&(*p1)->field_0x4[i].field_0x28);
	}
	sort_free_items((*p1)->field_0x8);
	// PS2: p4 * 0x3b0 * p3
	utMemAllocate(p2, (unsigned int)p4 * (unsigned int)sizeof(OBlink) * (unsigned int)p3, (char **)&(*p1)->field_0xc);
	int nLinks = p3 * p4;
	list = *p1;
	utMemAllocate(p2, sizeof(UTallocationStack), (char **)&as);
	utStackCreate(p2, 0, &as->m_stack);
	utMemAllocate(p2, 0, (char **)&as->m_iterators);
	utMemAllocate(p2, (unsigned int)(nLinks + 1) * (unsigned int)sizeof(char *), (char **)&as->m_begin);
	_utASinitialise(as, p2, as->m_begin, (unsigned int)nLinks, as->m_iterators, 0);
	list->field_0x10 = as;
	for (int i = 0; i < nLinks; i++) {
		UTallocationStack *s = (*p1)->field_0x10;
		OBlink *link = &(*p1)->field_0xc[i];
		if (s->m_free.m_index != s->m_used.m_index) {
			*s->m_free.m_item = (char *)link;
			_utASdecrementReference(&s->m_free);
		}
		// PS2: p5 words, then four arrays of p5 qwords
		utMemAllocate(p2, (unsigned int)p5 * (unsigned int)sizeof(OBobject *), (char **)&(*p1)->field_0xc[i].field_0x33c);
		utMemAllocate(p2, (unsigned int)p5 * (unsigned int)sizeof(MAv3), (char **)&(*p1)->field_0xc[i].field_0x340);
		utMemAllocate(p2, (unsigned int)p5 * (unsigned int)sizeof(MAv3), (char **)&(*p1)->field_0xc[i].field_0x344);
		utMemAllocate(p2, (unsigned int)p5 * (unsigned int)sizeof(MAv3), (char **)&(*p1)->field_0xc[i].field_0x348);
		utMemAllocate(p2, (unsigned int)p5 * (unsigned int)sizeof(MAv3), (char **)&(*p1)->field_0xc[i].field_0x34c);
	}
}

// 0x346e08 obMultiListKill
void obMultiListKill(OBmultilist *p1) {
	char **begin = p1->field_0x8->m_begin;
	while (p1->field_0x8->m_used.m_index > 0)
		obMultiKill((OBmulti *)*begin);
	UTallocationStack *as = p1->field_0x8;
	utMemFree(as->m_block, (char *)as->m_begin);
	utMemFree(as->m_block, (char *)as->m_iterators);
	utStackKill(as->m_stack);
	utMemFree(as->m_block, (char *)as);
	as = p1->field_0x10;
	utMemFree(as->m_block, (char *)as->m_begin);
	utMemFree(as->m_block, (char *)as->m_iterators);
	utStackKill(as->m_stack);
	utMemFree(as->m_block, (char *)as);
	// PS2: frees the addresses of the array slots (multi + 0x20 ...), not the arrays they point to
	for (int i = 0; i < p1->field_0x14; i++) {
		utMemFree(p1->field_0x0, (char *)&p1->field_0x4[i].field_0x20);
		utMemFree(p1->field_0x0, (char *)&p1->field_0x4[i].field_0x24);
		utMemFree(p1->field_0x0, (char *)&p1->field_0x4[i].field_0x28);
	}
	for (int i = 0; i < p1->field_0x14 * p1->field_0x18; i++) {
		utMemFree(p1->field_0x0, (char *)&p1->field_0xc[i].field_0x33c);
		utMemFree(p1->field_0x0, (char *)&p1->field_0xc[i].field_0x340);
		utMemFree(p1->field_0x0, (char *)&p1->field_0xc[i].field_0x344);
		utMemFree(p1->field_0x0, (char *)&p1->field_0xc[i].field_0x348);
		utMemFree(p1->field_0x0, (char *)&p1->field_0xc[i].field_0x34c);
	}
	utMemFree(p1->field_0x0, (char *)p1->field_0x4);
	utMemFree(p1->field_0x0, (char *)p1->field_0xc);
	utMemFree(p1->field_0x0, (char *)p1);
}

// 0x346ff8 obMultiKill
void obMultiKill(OBmulti *p1) {
	while (p1->field_0x0 > 0)
		obLeafLinkKill(p1->field_0x28[p1->field_0x0 - 1]);
	remove_item(p1->field_0x4->field_0x8, (char *)p1);
}

// 0x347148 obMultiBreak
void obMultiBreak(OBmulti *p1) {
	while (p1->field_0x0 > 0)
		obLeafLinkBreak(p1->field_0x28[p1->field_0x0 - 1]);
	remove_item(p1->field_0x4->field_0x8, (char *)p1);
}

// 0x347290 obLinkGround
void obLinkGround(OBmulti *p1, int p2, struct MAv3 *p3, struct MAv3 *p4, struct MAv3 *p5, struct MAv3 *p6, struct MAv3 *p7, struct MAv3 *p8) {
	const VF V0 = vf0();
	OBobject *base = p1->field_0x28[0];
	OBlink *L;
	// the joint frame in the world (axis p4, p5, origin p3) and in the base body (axis p7, p8, origin p6)
	link_frames(base, p4, p5, p3, p7, p8, p6);
	obLinkSetJointPos(base, 0.0f);
	obLinkSetJointVel(base, 0.0f);
	if (p2 == 1)
		link_revolute_arm(base, p3, p4);
	L = base->field_0x1d8;
	L->field_0x330 = p2;
	L = base->field_0x1d8;
	memcpy(L->field_0x0, p3, 16);
	L = base->field_0x1d8;
	vf_st(L->field_0x10, vnorm(vf_ld((float *)p4)));
	L = base->field_0x1d8;
	VF sq;
	VF t3 = vnorm(vproj_out(vf_ld((float *)p5), vf_ld(L->field_0x10)), &sq);
	vf_st(L->field_0x20, t3);
	memcpy(p1->field_0x10, p6, 16);
	// the base body's rotation relative to the world joint frame, as a conjugated quaternion at 0x30
	VF v3 = vnorm(vf_ld((float *)p7));
	VF v4 = vf_ld((float *)p8);
	L = base->field_0x1d8;
	VF v6 = vf_ld(L->field_0x10);
	VF v5 = vf_ld(L->field_0x20);
	VF v9 = v5;
	vcross(v5, v5, v6);                       // 0x20 x 0x10
	VF v2 = sq;
	vadd(v2, V0, v3, VY | VZ);
	{
		VF t;
		vmul(t, v3, v4, VXYZW);
		vaddbc(t, t, t, 1, VX);
		vaddbc(t, t, t, 2, VX);
		vmulbc(t, v3, t, 0, VXYZ);
		vsub(v4, v4, t, VXYZW);
		v4 = vnorm(v4);
		VF v1 = t;
		vcross(v1, v4, v3);                   // vopmula ACC, vf4, vf3; vopmsub vf1, vf3, vf4
		VF v10 = v1, v12 = v4, v7, v8;
		vaddbc(v3, V0, v1, 0, VY);
		vaddbc(v10, V0, v2, 1, VX);
		vaddbc(v12, V0, v2, 2, VX);
		vadd(v2, V0, v12, VY);
		v7 = v3;
		v8 = v10;
		vaddbc(v7, V0, v4, 0, VZ);
		vaddbc(v8, V0, v2, 1, VZ);
		VF r0 = v6, r1 = v6, r2 = v6;
		vmulabc(t, v6, v7, 0, VXYZ);
		vmaddabc(t, v5, v7, 1, VXYZ);
		vmaddbc(r0, t, v9, v7, 2, VXYZ);
		vmulabc(t, v6, v8, 0, VXYZ);
		vmaddabc(t, v5, v8, 1, VXYZ);
		vmaddbc(r1, t, v9, v8, 2, VXYZ);
		v1 = v12;
		vaddbc(v1, V0, v10, 2, VY);
		vmulabc(t, v6, v1, 0, VXYZ);
		vmaddabc(t, v5, v1, 1, VXYZ);
		vmaddbc(r2, t, v9, v1, 2, VXYZ);
		float rm[3][4] = {{r0.v[0], r0.v[1], r0.v[2], r0.v[3]}, {r1.v[0], r1.v[1], r1.v[2], r1.v[3]},
		                  {r2.v[0], r2.v[1], r2.v[2], r2.v[3]}};
		float q[4];
		mat_to_quat(q, rm);
		L = base->field_0x1d8;
		memcpy(L->field_0x30, q, 16);
	}
	L = base->field_0x1d8;
	VF qv = vf_ld(L->field_0x30);
	vsub(qv, V0, qv, VXYZ);
	vf_st(L->field_0x30, qv);
	vmul(qv, V0, qv, VW);
	vf_st(L->field_0x30, qv);
	L = base->field_0x1d8;
	if (L->field_0x330 == 2) {
		memcpy(L->field_0x270, L->field_0x10, 16);
		memset(L->field_0x260, 0, 16);
	}
	else if (L->field_0x330 == 1) {
		memcpy(L->field_0x260, L->field_0x10, 16);
		memcpy(L->field_0x270, L->field_0x140, 16);
	}
	obLinkPosition(base);
}

// 0x347b10 obLinkJoin
void obLinkJoin(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAv3 *p4, OBobject *p5, struct MAv3 *p6, struct MAv3 *p7, struct MAv3 *p8, int p9) {
	const VF V0 = vf0();
	OBmulti *multi = p5->field_0x1d8->field_0x324;
	p1->field_0x1d8->field_0x324 = multi;
	p1->field_0x1d8->field_0x330 = p9;
	// p1 becomes the next child of p5: the child slot's origin, unit axis and unit reference
	OBlink *P = p5->field_0x1d8;
	P->field_0x33c[P->field_0x338] = p1;
	P = p5->field_0x1d8;
	memcpy(&P->field_0x340[P->field_0x338], p6, 16);
	P = p5->field_0x1d8;
	VF nax = vnorm(vf_ld((float *)p7));
	vf_st((float *)&P->field_0x344[P->field_0x338], nax);
	P = p5->field_0x1d8;
	VF ax = vf_ld((float *)&P->field_0x344[P->field_0x338]);
	vf_st((float *)&P->field_0x348[P->field_0x338], vnorm(vproj_out(vf_ld((float *)p8), ax)));
	OBlink *L = p1->field_0x1d8;
	L->field_0x32c = p5;
	L = p1->field_0x1d8;
	memcpy(L->field_0x0, p2, 16);
	L = p1->field_0x1d8;
	vf_st(L->field_0x10, vnorm(vf_ld((float *)p3)));
	L = p1->field_0x1d8;
	vf_st(L->field_0x20, vnorm(vproj_out(vf_ld((float *)p4), vf_ld(L->field_0x10))));
	L = p1->field_0x1d8;
	if (L->field_0x330 == 2) {
		memcpy(L->field_0x270, L->field_0x10, 16);
		memset(L->field_0x260, 0, 16);
	}
	else if (L->field_0x330 == 1) {
		VF d = vf_ld(L->field_0x10);
		VF o = vf_ld(L->field_0x0);
		VF r = o;
		vcross(r, o, d);
		vf_st(L->field_0x270, r);
		vf_st(L->field_0x260, d);
	}
	// the child slot's rotation relative to this link's (0x10, 0x20) frame, as a quaternion in the parent's
	// 0x34c slot; its conjugate goes to this link's 0x30
	L = p1->field_0x1d8;
	P = p5->field_0x1d8;
	VF v9 = vf_ld(L->field_0x10);
	VF v8 = vf_ld(L->field_0x20);
	vcross(v8, v8, v9);
	VF v12 = vf_ld(L->field_0x20);
	VF v1 = vf_ld((float *)&P->field_0x348[P->field_0x338]);
	VF v4 = vf_ld((float *)&P->field_0x344[P->field_0x338]);
	vcross(v1, v1, v4);
	VF v2 = vf_zero();                        // (lane x: stale, never read)
	vadd(v2, V0, v4, VY | VZ);
	VF v11 = v1, v13 = v4;
	vaddbc(v11, V0, v2, 1, VX);
	VF v3 = vf_ld((float *)&P->field_0x348[P->field_0x338]);
	vaddbc(v13, V0, v1, 0, VY);
	VF v7 = v13, v6 = v11;
	vaddbc(v7, V0, v3, 0, VZ);
	VF v10 = v3, acc = v3;
	vmulabc(acc, v9, v7, 0, VXYZ);
	vmaddabc(acc, v8, v7, 1, VXYZ);
	vmaddbc(v1, acc, v12, v7, 2, VXYZ);
	vaddbc(v10, V0, v2, 2, VX);
	vadd(v2, V0, v10, VY);
	VF v5 = v10;
	vaddbc(v6, V0, v2, 1, VZ);
	vaddbc(v5, V0, v11, 2, VY);
	vmulabc(acc, v9, v5, 0, VXYZ);
	vmaddabc(acc, v8, v5, 1, VXYZ);
	vmaddbc(v2, acc, v12, v5, 2, VXYZ);
	vmulabc(acc, v9, v6, 0, VXYZ);
	vmaddabc(acc, v8, v6, 1, VXYZ);
	vmaddbc(v9, acc, v12, v6, 2, VXYZ);
	float rm[3][4] = {{v1.v[0], v1.v[1], v1.v[2], v1.v[3]}, {v9.v[0], v9.v[1], v9.v[2], v9.v[3]},
	                  {v2.v[0], v2.v[1], v2.v[2], v2.v[3]}};
	float q[4];
	mat_to_quat(q, rm);
	memcpy(&P->field_0x34c[P->field_0x338], q, 16);
	P = p5->field_0x1d8;
	L = p1->field_0x1d8;
	VF qv = vf_ld((float *)&P->field_0x34c[P->field_0x338]);
	vsub(qv, V0, qv, VXYZ);
	vf_st(L->field_0x30, qv);
	VF qw = vf_ld((float *)&P->field_0x34c[P->field_0x338]);
	vmul(qv, V0, qw, VW);
	vf_st(L->field_0x30, qv);
	p1->field_0x1d8->field_0x334 = p5->field_0x1d8->field_0x338;
	p5->field_0x1d8->field_0x338 = p5->field_0x1d8->field_0x338 + 1;
	// the multi's joint arrays open a slot after the parent's
	int idx = p5->field_0x1d8->field_0x328;
	for (int k = multi->field_0x0; idx + 1 < k; k--) {
		multi->field_0x20[k] = multi->field_0x20[k - 1];
		multi->field_0x24[k] = multi->field_0x24[k - 1];
		multi->field_0x28[k] = multi->field_0x28[k - 1];
		multi->field_0x28[k]->field_0x1d8->field_0x328 = k;
	}
	multi->field_0x28[idx + 1] = p1;
	multi->field_0x0 = multi->field_0x0 + 1;
	multi->field_0x20[idx + 1] = 0.0f;
	multi->field_0x24[idx + 1] = 0.0f;
	p1->field_0x1d8->field_0x328 = idx + 1;
	p1->field_0x1d8->field_0x37c = 0.0f;
	link_frames(p1, p3, p4, p2, p7, p8, p6);
	obLinkSetJointPos(p1, 0.0f);
	obLinkSetJointVel(p1, 0.0f);
	if (p9 == 1)
		link_revolute_arm(p1, p2, p3);
	obLinkPosition(p1);
	obLinkVelocity(p1);
}

// 0x348558 obLeafLinkBreak
void obLeafLinkBreak(OBobject *p1) {
	const VF V0 = vf0();
	OBlink *L = p1->field_0x1d8;
	OBmultilist *list = L->field_0x320;
	OBmulti *multi = L->field_0x324;
	DYdynamics *dyn = &p1->m_dynamics;
	if (L->field_0x330 != 0) {
		// the link's velocities (body frame) back to the world frame: q (v, 0) q*
		VF q = vf_ld(&dyn->field_0x20);
		VF lin = quat_rotate(q, vf_ld(&dyn->field_0x10));
		VF ang = quat_rotate(q, vf_ld(&dyn->field_0xd0));
		vf_st(&dyn->field_0xd0, ang);
		vf_st(&dyn->field_0x10, lin);
	}
	// the rotation matrix of the orientation, then the angular momentum R I R^T w (I: the diagonal at 0xf0)
	VF r0, r1, r2;
	quat_rows(vf_ld(&dyn->field_0x20), r0, r1, r2);
	vf_st(&dyn->field_0x70, r0);
	vf_st(&dyn->field_0x80, r1);
	vf_st(&dyn->field_0x90, r2);
	VF c0 = r0, c1 = r1, c2 = r2;
	vaddbc(c0, V0, r1, 0, VY);
	vaddbc(c0, V0, r2, 0, VZ);
	vaddbc(c1, V0, r0, 1, VX);
	vaddbc(c1, V0, r2, 1, VZ);
	vaddbc(c2, V0, r0, 2, VX);
	vaddbc(c2, V0, r1, 2, VY);
	VF i0 = vf_make(dyn->field_0xf0, 0.0f, 0.0f, 0.0f), i1 = vf_make(0.0f, dyn->field_0xf4, 0.0f, 0.0f),
	   i2 = vf_make(0.0f, 0.0f, dyn->field_0xf8, 0.0f);
	VF acc = r0, a0 = i0, a1 = i1, a2 = i2;
	vmulabc(acc, r0, i0, 0, VXYZ);
	vmaddabc(acc, r1, i0, 1, VXYZ);
	vmaddbc(a0, acc, r2, i0, 2, VXYZ);
	vmulabc(acc, r0, i1, 0, VXYZ);
	vmaddabc(acc, r1, i1, 1, VXYZ);
	vmaddbc(a1, acc, r2, i1, 2, VXYZ);
	vmulabc(acc, r0, i2, 0, VXYZ);
	vmaddabc(acc, r1, i2, 1, VXYZ);
	vmaddbc(a2, acc, r2, i2, 2, VXYZ);
	VF b0 = c0, b1 = c1, b2 = c2;
	vmulabc(acc, a0, c2, 0, VXYZ);
	vmaddabc(acc, a1, c2, 1, VXYZ);
	vmaddbc(b2, acc, a2, c2, 2, VXYZ);
	vmulabc(acc, a0, c0, 0, VXYZ);
	vmaddabc(acc, a1, c0, 1, VXYZ);
	vmaddbc(b0, acc, a2, c0, 2, VXYZ);
	vmulabc(acc, a0, c1, 0, VXYZ);
	vmaddabc(acc, a1, c1, 1, VXYZ);
	vmaddbc(b1, acc, a2, c1, 2, VXYZ);
	VF w = vf_ld(&dyn->field_0xd0);
	vmulabc(acc, b0, w, 0, VXYZ);
	vmaddabc(acc, b1, w, 1, VXYZ);
	vmaddbc(w, acc, b2, w, 2, VXYZ);
	vf_st(&dyn->field_0x30, w);
	dyUpdateState(dyn);
	// out of the parent's child list
	OBobject *parent = p1->field_0x1d8->field_0x32c;
	if (parent != nullptr)
		unlink_child(parent, p1->field_0x1d8->field_0x334);
	// out of the multi's link arrays
	for (int k = p1->field_0x1d8->field_0x328; k < multi->field_0x0 - 1; k++) {
		multi->field_0x20[k] = multi->field_0x20[k + 1];
		multi->field_0x24[k] = multi->field_0x24[k + 1];
		multi->field_0x28[k] = multi->field_0x28[k + 1];
		OBlink *KL = multi->field_0x28[k]->field_0x1d8;
		KL->field_0x328 = KL->field_0x328 - 1;
	}
	multi->field_0x0 = multi->field_0x0 - 1;
	multi->field_0x28[multi->field_0x0] = nullptr;
	// the link record back to the list's free links
	remove_item(list->field_0x10, (char *)p1->field_0x1d8);
	p1->field_0x1d8 = nullptr;
}

// 0x348cb0 obLinkBreak
unsigned int obLinkBreak(OBobject *p1) {
	obMultiVelocity(p1->field_0x1d8->field_0x324);
	obMultiPosition(p1->field_0x1d8->field_0x324);
	if (p1->field_0x1d8->field_0x338 == 0) {
		obLeafLinkBreak(p1);
		return 2;
	}
	// the subtree under p1 becomes a multi of its own (the inlined obMultiCreate)
	OBmultilist *list = p1->field_0x1d8->field_0x320;
	char **slot = take_free_item(list->field_0x8);
	if (slot == nullptr)
		return 1;
	OBmulti *nm = (OBmulti *)*slot;
	nm->field_0x0 = 0;
	nm->field_0x4 = list;
	nm->field_0x8 = 1;
	// out of the parent's child list (the parent is not checked for null)
	OBobject *parent = p1->field_0x1d8->field_0x32c;
	unlink_child(parent, p1->field_0x1d8->field_0x334);
	OBlink *L = p1->field_0x1d8;
	L->field_0x324 = nm;
	p1->field_0x1d8->field_0x330 = 0;
	p1->field_0x1d8->field_0x32c = nullptr;
	p1->field_0x1d8->field_0x334 = -1;
	p1->field_0x1d8->field_0x328 = 0;
	obLinkSetJointPos(p1, 0.0f);
	obLinkSetJointVel(p1, 0.0f);
	nm->field_0x28[0] = p1;
	nm->field_0x0 = 1;
	int total = obLinkTotalChildren(p1) + 1;
	// PS2: the old multi is read back from the link after it was set to the new one, so both copies below work
	// on the new multi
	int idx = p1->field_0x1d8->field_0x328;
	OBmulti *m = p1->field_0x1d8->field_0x324;
	for (int k = 0; k < total; k++) {
		nm->field_0x20[k] = m->field_0x20[idx + k];
		nm->field_0x24[k] = m->field_0x24[idx + k];
		nm->field_0x28[k] = m->field_0x28[idx + k];
		nm->field_0x28[k]->field_0x1d8->field_0x324 = nm;
		nm->field_0x28[k]->field_0x1d8->field_0x328 = k;
	}
	for (int k = idx + total; k < m->field_0x0; k++) {
		int j = k - total;
		m->field_0x20[j] = m->field_0x20[k];
		m->field_0x24[j] = m->field_0x24[k];
		m->field_0x28[j] = m->field_0x28[k];
		m->field_0x28[j]->field_0x1d8->field_0x328 = j;
		m->field_0x20[k] = 0.0f;
		m->field_0x24[k] = 0.0f;
		m->field_0x28[k] = nullptr;
	}
	m->field_0x0 = m->field_0x0 - total;
	nm->field_0x20[0] = 0.0f;
	nm->field_0x24[0] = 0.0f;
	DYdynamics *dyn = &p1->m_dynamics;
	VF q = vf_ld(&dyn->field_0x20);
	VF ang = quat_rotate(q, vf_ld(&dyn->field_0xd0));
	VF lin = quat_rotate(q, vf_ld(&dyn->field_0x10));
	vf_st(&dyn->field_0x10, lin);
	vf_st(&dyn->field_0xd0, ang);
	nm->field_0x0 = total;
	return 2;
}

// 0x349230 obLinkUpdateX
void obLinkUpdateX(OBobject *p1) {
	const VF V0 = vf0();
	OBlink *L = p1->field_0x1d8;
	if (L->field_0x32c == nullptr && L->field_0x330 == 0) {
		// the base link: its local transform (0x100..0x130) from the object's orientation and position
		VF pos = vf_ld(&p1->m_dynamics.field_0x0);
		VF v1, v2, v3, v4, v5;
		vmul(v4, V0, V0, VXYZW);
		vf_st(L->field_0x130, v4);
		vmr32(v1, V0, VXYZW);
		vf_st(L->field_0x120, v1);
		vmr32(v2, v1, VXYZW);
		vf_st(L->field_0x110, v2);
		vmr32(v3, v2, VXYZW);
		vf_st(L->field_0x100, v3);
		VF q = vf_ld(&p1->m_dynamics.field_0x20);
		v5 = q;
		vmul(v4, v5, v5, VXYZW);
		vsubbc(v3, V0, v4, 1, VX);
		vmulbc(v5, v5, v5, 3, VXYZ);
		vf_st(L->field_0x100, v3);
		v1 = vf_ld(L->field_0x110);
		v2 = vf_ld(L->field_0x120);
		vsubbc(v1, V0, v4, 0, VY);
		vsubbc(v2, V0, v4, 0, VZ);
		vf_st(L->field_0x110, v1);
		vf_st(L->field_0x120, v2);
		v1 = vf_ld(L->field_0x100);
		vsubbc(v1, v1, v4, 2, VX);
		vf_st(L->field_0x100, v1);
		v2 = vf_ld(L->field_0x110);
		v3 = vf_ld(L->field_0x120);
		vsubbc(v2, v2, v4, 2, VY);
		vsubbc(v3, v3, v4, 1, VZ);
		vf_st(L->field_0x110, v2);
		vf_st(L->field_0x120, v3);
		v1 = vf_ld(L->field_0x100);
		v2 = q;
		vmulbc(v1, v2, v2, 0, VY | VZ);
		vf_st(L->field_0x100, v1);
		v3 = q;
		v1 = vf_ld(L->field_0x110);
		vmulbc(v1, v3, v3, 1, VX | VZ);
		v2 = vf_ld(L->field_0x120);
		vf_st(L->field_0x110, v1);
		v3 = q;
		vmulbc(v2, v3, v3, 2, VX | VY);
		vf_st(L->field_0x120, v2);
		v1 = vf_ld(L->field_0x100);
		vaddbc(v1, v1, v5, 2, VY);
		vf_st(L->field_0x100, v1);
		v2 = vf_ld(L->field_0x110);
		vsubbc(v2, v2, v5, 2, VX);
		vf_st(L->field_0x110, v2);
		v1 = vf_ld(L->field_0x120);
		vsubbc(v1, v1, v5, 0, VY);
		vf_st(L->field_0x120, v1);
		v2 = vf_ld(L->field_0x100);
		vsubbc(v2, v2, v5, 1, VZ);
		vf_st(L->field_0x100, v2);
		v1 = vf_ld(L->field_0x110);
		v2 = vf_ld(L->field_0x120);
		vaddbc(v1, v1, v5, 0, VZ);
		vaddbc(v2, v2, v5, 1, VX);
		vf_st(L->field_0x110, v1);
		vf_st(L->field_0x120, v2);
		v1 = vf_ld(L->field_0x100);
		vadd(v1, v1, v1, VXYZW);
		v3 = vf_ld(L->field_0x110);
		vf_st(L->field_0x100, v1);
		vadd(v3, v3, v3, VXYZW);
		v2 = vf_ld(L->field_0x120);
		vaddbc(v1, v1, V0, 3, VX);
		vadd(v2, v2, v2, VXYZW);
		vf_st(L->field_0x100, v1);
		vf_st(L->field_0x110, v3);
		vf_st(L->field_0x120, v2);
		v1 = vf_ld(L->field_0x130);
		vadd(v1, V0, pos, VXYZ);
		v3 = vf_ld(L->field_0x110);
		vf_st(L->field_0x130, v1);
		vaddbc(v3, v3, V0, 3, VY);
		v2 = vf_ld(L->field_0x120);
		vmul(v1, V0, V0, VW);
		vaddbc(v2, v2, V0, 3, VZ);
		vf_st(L->field_0x110, v3);
		vf_st(L->field_0x130, v1);
		vf_st(L->field_0x120, v2);
		link_inverse(L->field_0xc0, L->field_0xd0, L->field_0xe0, L->field_0xf0, L->field_0x100, L->field_0x110,
		             L->field_0x120, L->field_0x130, 0.0f, 1.0f);
		return;
	}
	VF r0, r1, r2, r3;
	if (L->field_0x330 == 1) {
		// revolute: a rotation about z by the joint position (VU0 table sine / cosine of -pos)
		float a = -L->field_0x324->field_0x20[L->field_0x328];
		float c = vu0_cos(a);
		float s = vu0_sin(a);
		r0 = vf_make(c, s, 0.0f, 0.0f);
		r1 = vf_make(-s, c, 0.0f, 0.0f);
		r2 = vf_make(0.0f, 0.0f, 1.0f, 0.0f);
		r3 = vf_make(0.0f, 0.0f, 0.0f, 1.0f);
	}
	else if (L->field_0x330 == 2) {
		// prismatic: a translation along z by the joint position
		float a = -L->field_0x324->field_0x20[L->field_0x328];
		r0 = vf_make(1.0f, 0.0f, 0.0f, 0.0f);
		r1 = vf_make(0.0f, 1.0f, 0.0f, 0.0f);
		r2 = vf_make(0.0f, 0.0f, 1.0f, 0.0f);
		r3 = vf_make(0.0f, 0.0f, a, 1.0f);
	}
	else
		return;
	// 0xc0..0xf0 = (0x80..0xb0) * joint * (0x40..0x70), then 0x100..0x130 = its rigid inverse
	VF x0 = m4_mul(r0, r1, r2, r3, vf_ld(L->field_0x40));
	VF x1 = m4_mul(r0, r1, r2, r3, vf_ld(L->field_0x50));
	VF x2 = m4_mul(r0, r1, r2, r3, vf_ld(L->field_0x60));
	VF x3 = m4_mul(r0, r1, r2, r3, vf_ld(L->field_0x70));
	VF a0 = vf_ld(L->field_0x80), a1 = vf_ld(L->field_0x90), a2 = vf_ld(L->field_0xa0), a3 = vf_ld(L->field_0xb0);
	VF y3 = m4_mul(a0, a1, a2, a3, x3);
	VF y0 = m4_mul(a0, a1, a2, a3, x0);
	VF y1 = m4_mul(a0, a1, a2, a3, x1);
	VF y2 = m4_mul(a0, a1, a2, a3, x2);
	vf_st(L->field_0xc0, y0);
	vf_st(L->field_0xd0, y1);
	vf_st(L->field_0xe0, y2);
	vf_st(L->field_0xf0, y3);
	L = p1->field_0x1d8;
	link_inverse(L->field_0x100, L->field_0x110, L->field_0x120, L->field_0x130, L->field_0xc0, L->field_0xd0,
	             L->field_0xe0, L->field_0xf0, 0.0f, 1.0f);
}

// 0x349b00 obLinkFixPosition
float obLinkFixPosition(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3) {
	OBlink *L = p1->field_0x1d8;
	// the direction the joint coordinate moves p2: axis x (p2 - origin) (revolute) or the axis (prismatic)
	VF dir = vf_zero();                       // other joint kinds: a stale VU register on the PS2 (never called so)
	if (L->field_0x330 == 1) {
		VF o = vf_ld(L->field_0x0);
		VF p = vf_ld((float *)p2);
		VF ax = vf_ld(L->field_0x10);
		vsub(p, p, o, VXYZW);
		vcross(ax, ax, p);
		dir = ax;
	}
	else if (L->field_0x330 == 2)
		dir = vf_ld(L->field_0x10);
	float len = __builtin_sqrtf(vdot3(dir, dir));
	VF want = vf_ld((float *)p3);
	float want2 = vdot3(want, want);
	float inv = 1.0f / len;
	VF u = dir;
	vmuls(u, dir, inv, VXYZ);
	float along = vdot3(u, want);
	float step = along / len;
	float frac = along / __builtin_sqrtf(want2);
	float *pos = &L->field_0x324->field_0x20[L->field_0x328];
	*pos = *pos + step;
	L->field_0x398 = step;
	return __builtin_fabsf(frac);
}

// 0x349be0 obPushOutMulti
void obPushOutMulti(OBobject *p1, struct MAv3 *p2, int p3) {
	const VF V0 = vf0();
	if (p1->field_0x1d8->field_0x330 == 0) {
		if (p3 != 0)
			return;
		VF pos = vf_ld(&p1->m_dynamics.field_0x0);
		vadd(pos, pos, vf_ld((float *)p2), VXYZW);
		vf_st(&p1->m_dynamics.field_0x0, pos);
		return;
	}
	OBobject *base = phObjectGetMultiBase(p1);
	if (base == nullptr)
		return;
	VF half = vf_zero();                      // lanes y..w: GPR bits on the PS2 (w taken as 0)
	vmuls(half, vf_ld((float *)p2), 0.5f, VXYZ);
	if (p3 == 0) {
		VF bp = vf_ld(&base->m_dynamics.field_0x0);
		vadd(bp, bp, half, VXYZW);
		vf_st(&base->m_dynamics.field_0x0, bp);
	}
	// the push in p1's frame (transpose of the object matrix rows 0x10 / 0x20 / 0x30)
	float *m = &p1->field_0x10;
	VF cx = vf_make(m[0], m[4], m[8], 0.0f), cy = vf_make(m[1], m[5], m[9], 0.0f), cz = vf_make(m[2], m[6], m[10], 0.0f);
	VF push = vf_ld((float *)p2), acc = vf_zero();
	vmulabc(acc, cx, push, 0, VXYZ);
	vmaddabc(acc, cy, push, 1, VXYZ);
	vmaddbc(push, acc, cz, push, 2, VXYZ);
	VF at = vf_zero();
	float done = obLinkFixPosition(p1, (struct MAv3 *)at.v, (struct MAv3 *)push.v);
	if (!(done < 0.8f))
		return;
	if (p1->field_0x1d8->field_0x32c == nullptr)
		return;
	OBobject *cur = p1;
	for (;;) {
		OBobject *parent = cur->field_0x1d8->field_0x32c;
		if (parent->field_0x1d8->field_0x330 == 0) {
			if (p3 != 0)
				return;
			VF rest = vf_zero();              // lanes y..w: GPR bits on the PS2 (w taken as 0)
			vmuls(rest, vf_ld((float *)p2), 1.0f - done, VXYZ);
			VF cp = vf_ld(&cur->m_dynamics.field_0x0);
			vadd(cp, cp, rest, VXYZW);
			vf_st(&cur->m_dynamics.field_0x0, cp);
			return;
		}
		// into the parent's frame: the push by 0x100..0x120, the point by the whole 0x100..0x130 transform
		OBlink *L = cur->field_0x1d8;
		VF r0 = vf_ld(L->field_0x100), r1 = vf_ld(L->field_0x110), r2 = vf_ld(L->field_0x120);
		vmulabc(acc, r0, push, 0, VXYZ);
		vmaddabc(acc, r1, push, 1, VXYZ);
		vmaddbc(push, acc, r2, push, 2, VXYZ);
		vsub(push, V0, V0, VW);
		vmul(at, V0, V0, VW);
		at = m4_mul(r0, r1, r2, vf_ld(L->field_0x130), at);
		vsub(at, V0, V0, VW);
		cur = parent;
		done = done + obLinkFixPosition(parent, (struct MAv3 *)at.v, (struct MAv3 *)push.v);
		if (!(done < 0.8f))
			return;
		if (parent->field_0x1d8->field_0x32c == nullptr)
			return;
	}
}

// 0x349eb0 obReInitMultiList
void obReInitMultiList(OBmultilist *p1) {
	sort_free_items(p1->field_0x8);
}

// 0x349f90 obMultiCreate
unsigned int obMultiCreate(OBmultilist *p1, OBmulti **p2) {
	char **slot = take_free_item(p1->field_0x8);
	if (slot == nullptr)
		return 1;
	*p2 = (OBmulti *)*slot;
	(*p2)->field_0x0 = 0;
	(*p2)->field_0x4 = p1;
	(*p2)->field_0x8 = 1;
	return 2;
}

// 0x34a040 obLinkCreate
unsigned int obLinkCreate(OBobject *p1, OBmultilist *p2) {
	char **slot = take_free_item(p2->field_0x10);
	if (slot == nullptr)
		return 1;
	p1->field_0x1d8 = (OBlink *)*slot;
	p1->field_0x1d8->field_0x320 = p2;
	p1->field_0x1d8->field_0x324 = nullptr;
	p1->field_0x1d8->field_0x338 = 0;
	p1->field_0x1d8->field_0x350 = 10.0f;
	p1->field_0x1d8->field_0x354 = 1.0f;
	p1->field_0x1d8->field_0x35c = 30.0f;
	p1->field_0x1d8->field_0x358 = -30.0f;
	p1->field_0x1d8->field_0x364 = 0.0f;
	p1->field_0x1d8->field_0x368 = 0.0f;
	p1->field_0x1d8->field_0x36c = 0;
	p1->field_0x1d8->field_0x360 = 0.0f;
	p1->field_0x1d8->field_0x380 = 0;
	p1->field_0x1d8->field_0x384 = 0.0f;
	p1->field_0x1d8->field_0x388 = 0.0f;
	p1->field_0x1d8->field_0x38c = 0.0f;
	p1->field_0x1d8->field_0x390 = 0.0f;
	p1->field_0x1d8->field_0x394 = 0.0f;
	return 2;
}

// 0x34a180 obLinkBase
void obLinkBase(OBobject *p1, OBmulti *p2) {
	p1->field_0x1d8->field_0x324 = p2;
	p1->field_0x1d8->field_0x330 = 0;
	p1->field_0x1d8->field_0x32c = nullptr;
	p1->field_0x1d8->field_0x334 = -1;
	p1->field_0x1d8->field_0x328 = 0;
	obLinkSetJointPos(p1, 0.0f);
	obLinkSetJointVel(p1, 0.0f);
	p2->field_0x28[0] = p1;
	p2->field_0x0 = 1;
}

// 0x34a208 obLeafLinkKill
void obLeafLinkKill(OBobject *p1) {
	obLeafLinkBreak(p1);
	phObjectKill((PHbaseObj *)p1);
}

// 0x34a238 obLinkTotalChildren
int obLinkTotalChildren(OBobject *p1) {
	int total = p1->field_0x1d8->field_0x338;
	for (int i = 0; i < p1->field_0x1d8->field_0x338; i++)
		total += obLinkTotalChildren(p1->field_0x1d8->field_0x33c[i]);
	return total;
}

// 0x34a2b0 obLinkSetJointPos
void obLinkSetJointPos(OBobject *p1, float p2) {
	OBlink *link = p1->field_0x1d8;
	link->field_0x324->field_0x20[link->field_0x328] = p2;
	obLinkUpdateX(p1);
}

// 0x34a2e8 obLinkSetJointVel
void obLinkSetJointVel(OBobject *p1, float p2) {
	OBlink *link = p1->field_0x1d8;
	link->field_0x324->field_0x24[link->field_0x328] = p2;
}

