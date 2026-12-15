#!/usr/bin/env python3
"""pc/gen/stl_instances.cpp: the PS2 STL template instances the game calls but no ported file defines.

Each body is written by hand below (keyed by PS2 address), from the PS2 code (agent.py asm/body): the SGI algorithm
(pc/stl/sgi_algo.h) with the functor the PS2 compiler inlined. The function head is copied from dpl.h, so names and
types always match the declarations. Run from the repo root: python3 pc/tools/gen_stl_instances.py
"""
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "pc/gen/stl_instances.cpp")

# fuz fixed_list iterator helpers: `it.debug.ptr` is the node links, `it.debug.data->value` the element
LANES = 'template <class V> static inline float *lanes(V &v) { return (float *)&v; }   // MAv4 / MAq: 4 floats\n'
FL_ADV = "[](auto it, int n) { while (n > 0) { it.debug.ptr = it.debug.ptr->next; n--; } while (n < 0) { it.debug.ptr = it.debug.ptr->prev; n++; } return it; }"
FL_LEN = "int len = 0; for (auto p = __first.debug.ptr; p != __last.debug.ptr; p = p->next) len++;"
PTR_ADV = "[](auto p, int n) { return p + n; }"

HEAP_CMP = "[](auto a, auto b) { return b->m_F < a->m_F; }"   # HeapCompare_f: a min-heap on m_F (asm: c.lt.s)

NEAREST_LB = """	// comp(*middle, val): the squared XZ distance from the search centre (y dropped) is below val (asm: c.olt.s)
	float cx = lanes(__comp.m_search_centre)[0], cz = lanes(__comp.m_search_centre)[2];
	return sgi::lower_bound(__first, (int)(__last - __first), """ + PTR_ADV + """, [&](auto m) {
		MAv4 p = (*m)->m_base.GetPosition();
		float dx = lanes(p)[0] - cx, dz = lanes(p)[2] - cz;
		float d = dx * dx + 0.0f + dz * dz;
		return d < __val;
	});"""

FIND_PTR = "\tauto v = (const void *)__val.m_pPointer;\n\treturn sgi::find_if(__first, __last, [&](auto &e) { return (const void *)e.m_pPointer == v; });"

FRAG_DELETE = "\tfor (; __first.debug.ptr != __last.debug.ptr; __first.debug.ptr = __first.debug.ptr->next) __first.debug.data->value.Delete();\n\treturn __f;"

LITTER_SWAP_PART = "\treturn sgi::partition(__first, __last, [&](auto &x) { return __pred(x); });"

CAGE_CMP_REFCOUNT = """static bool cage_refcount_less(cage_object_registration_refcount &a, cage_object_registration_refcount &b) {
	// cage_object_registration_refcount_sort: by cage, then alignment, then size (all unsigned: asm sltu)
	if ((uint32)a.registration.cage < (uint32)b.registration.cage) return true;
	if ((uint32)a.registration.cage != (uint32)b.registration.cage) return false;
	if ((uint32)a.registration.size_alignment.alignment < (uint32)b.registration.size_alignment.alignment) return true;
	if ((uint32)a.registration.size_alignment.alignment != (uint32)b.registration.size_alignment.alignment) return false;
	return (uint32)a.registration.size_alignment.size < (uint32)b.registration.size_alignment.size;
}
static bool cage_cage_less(cage_object_registration_refcount &a, cage_object_registration_refcount &b) {
	return (uint32)a.registration.cage < (uint32)b.registration.cage;   // cage_object_registration_cage_sort
}
template <class Less>
static pair_hamster__cage_detail__cage_object_registration_refcount___hamster__cage_detail__cage_object_registration_refcount___
cage_equal_range(cage_object_registration_refcount *first, cage_object_registration_refcount *last,
		cage_object_registration_refcount &val, Less less) {
	pair_hamster__cage_detail__cage_object_registration_refcount___hamster__cage_detail__cage_object_registration_refcount___ r;
	int len = (int)(last - first);
	while (len > 0) {
		int half = len >> 1;
		cage_object_registration_refcount *middle = first + half;
		if (less(*middle, val)) {
			first = middle + 1;
			len = len - half - 1;
		} else if (less(val, *middle)) {
			len = half;
		} else {
			auto adv = [](auto p, int n) { return p + n; };
			r.first = sgi::lower_bound(first, half, adv, [&](auto m) { return less(*m, val); });
			r.second = sgi::upper_bound(middle + 1, (int)(first + len - (middle + 1)), adv, [&](auto m) { return less(val, *m); });
			return r;
		}
	}
	r.first = first;
	r.second = first;
	return r;
}
"""

CLIP_LESS = "[](CClipArrayElement &a, CClipArrayElement &b) { return a.m_clip->GetClipId() < b.m_clip->GetClipId(); }"

BODIES = {
	0x3907f8: "\tsgi::adjust_heap(__first, __holeIndex, __len, __value, " + HEAP_CMP + ");",
	0x391e50: "\tsgi::push_heap(__first, __holeIndex, __topIndex, __value, " + HEAP_CMP + ");",
	0x391ed0: "\tsgi::make_heap(__first, __last, " + HEAP_CMP + ");",
	0x392078: "\tsgi::adjust_heap(__first, __holeIndex, __len, __value, " + HEAP_CMP + ");",
	0x393370: "\tsgi::push_heap(__first, __holeIndex, __topIndex, __value, " + HEAP_CMP + ");",
	0x3933f0: "\tsgi::make_heap(__first, __last, " + HEAP_CMP + ");",
	# attractor dynamic map: elements ordered by m_segment (unsigned compare)
	0x397638: "\t" + FL_LEN + "\n\treturn sgi::lower_bound(__first, len, " + FL_ADV + ", [&](auto m) { return (uint32)m.debug.data->value.m_segment < (uint32)__val; });",
	0x397730: "\t" + FL_LEN + "\n\treturn sgi::lower_bound(__first, len, " + FL_ADV + ", [&](auto m) { return (uint32)m.debug.data->value.m_segment < (uint32)__val; });",
	0x397828: "\t" + FL_LEN + "\n\treturn sgi::lower_bound(__first, len, " + FL_ADV + ", [&](auto m) { return (uint32)m.debug.data->value.m_segment < (uint32)__val; });",
	# anim_obj::AnimData by model handle: PI_HANDLE -> material handle ((h >> 10) << 16 | h & 0x3ff), unsigned
	0x39a9f8: "\treturn sgi::lower_bound(__first, (int)(__last - __first), " + PTR_ADV + ", [&](auto m) {\n\t\tuint32 h = (uint16_t)m->m_model_handle.handle_m;\n\t\treturn (((h >> 10) << 16) | (h & 0x3ff)) < (uint32)__val.handle_m;\n\t});",
	0x39b680: FIND_PTR,
	0x39dfa8: "\tsgi::introsort_loop(unused0, __first, __depth_limit, [&](auto &a, auto &b) { return __comp(a, b); });",   # (first, last, tag, depth): see 0x3c5e80
	0x39e1b0: "\tsgi::final_insertion_sort(__first, __last, [&](auto &a, auto &b) { return __comp(a, b); });",
	0x39e430: NEAREST_LB,
	0x39f6e8: "\tfor (; __first.debug.ptr != __last.debug.ptr; __first.debug.ptr = __first.debug.ptr->next)\n\t\t__first.debug.data->value.piCreation->CoreCreate();   // vtable entry 5\n\treturn __f;",
	0x3a0568: "\treturn sgi::find_if(__first, __last, [&](auto &e) { return (uint16_t)e == (uint16_t)__val; });",
	0x3a20d8: "\tauto v = (const void *)__val.m_observer.m_pPointer;\n\treturn sgi::find_if(__first, __last, [&](auto &e) { return (const void *)e.m_observer.m_pPointer == v; });",
	0x3b0bb8: "\tsgi::introsort_loop(unused0, __first, __depth_limit, [&](auto &a, auto &b) { return __comp(a, b); });",   # (first, last, tag, depth): see 0x3c5e80
	0x3b0dc0: "\tsgi::final_insertion_sort(__first, __last, [&](auto &a, auto &b) { return __comp(a, b); });",
	0x3b1040: NEAREST_LB,
	0x3b4580: FIND_PTR,
	0x3b4ea0: """	for (; __first != __last; ++__first) {   // FDeleteFactoryObject: hamster's cage-aware delete
		ICharacter *ptr = __first->m_pPointer;
		ECageType eCage = hamster__FindCageSlot(ptr);
		if (eCage == ECageType_End) {
			if (ptr != nullptr) delete ptr;
		} else {
			ptr->~ICharacter();
			hamster__cage_detail__FreeCageSlot(eCage, ptr);
		}
	}
	return __f;""",
	0x3b5208: "\t" + FL_LEN + """
	// SWeaponPriority(val, *middle): val's priority below middle's (asm: val's GetWeaponData first, sltu)
	return sgi::upper_bound(__first, len, """ + FL_ADV + """, [&](auto m) {
		uint8_t pv = __val.m_pPointer->GetWeaponData()->m_priority;
		uint8_t pm = m.debug.data->value.m_pPointer->GetWeaponData()->m_priority;
		return pv < pm;
	});""",
	0x3b5380: """	// a reverse iterator reads the element before its base position (asm: base->prev, value at +8)
	auto v = (const void *)__val.m_pPointer;
	while (__first.m_iterator.debug.ptr != __last.m_iterator.debug.ptr) {
		auto *node = __first.m_iterator.debug.ptr->prev;
		decltype(__first.m_iterator) at;
		at.debug.ptr = node;
		if ((const void *)at.debug.data->value.m_pPointer == v) break;
		__first.m_iterator.debug.ptr = node;
	}
	return __first;""",
	0x3b5af8: "\tfor (; __first.debug.ptr != __last.debug.ptr; __first.debug.ptr = __first.debug.ptr->next) __f(__first.debug.data->value);\n\treturn (void (*)())__f;",
	0x3b5b58: "\tfor (; __first.debug.ptr != __last.debug.ptr; __first.debug.ptr = __first.debug.ptr->next) __f(__first.debug.data->value);\n\treturn (void (*)())__f;",
	0x3b9470: FRAG_DELETE, 0x3b94d0: FRAG_DELETE, 0x3b9530: FRAG_DELETE, 0x3b9590: FRAG_DELETE,
	0x3b95f0: FRAG_DELETE, 0x3b9650: FRAG_DELETE, 0x3b96b0: FRAG_DELETE,
	# non_zero_velocity (VU0, asm 0x3bb8c8): "equal to zero" when every lane has |v| - max(|v|, 1) * 5e-6 negative
	0x3bb8c8: """	return sgi::partition(__first, __last, [](moving_litter_type &x) {
		const float eps = BITCAST(float, 0x36a7c5acu);   // 5e-06
		bool all_negative = true;
		for (int i = 0; i < 4; i++) {
			float v = lanes(x.velocity)[i];
			float a = fabsf(v + 0.0f), m = a > 1.0f ? a : 1.0f;
			float d = fabsf(v - 0.0f) - m * eps;
			if (!std::signbit(d)) all_negative = false;
		}
		return !all_negative;
	});""",
	0x3bc958: "\treturn sgi::find_if(__first, __last, [](litter_group_type &g) { return g.num_total_litter_elements == 0; });",
	0x3bcca8: LITTER_SWAP_PART,
	0x3bcd98: "\tfor (; __first != __last; ++__first) __f(*__first);\n\treturn __f;",
	0x3bcdf0: LITTER_SWAP_PART,
	0x3bcf18: "\tint n = 0;\n\tfor (; __first != __last; ++__first)\n\t\tif ((int16_t)__first->num_total_litter_elements == 0) n++;\n\treturn n;",
	# source_quad_exists: some group's centre equals the quad's centre exactly (all lanes +-0 after the subtraction)
	0x3bd078: """	return sgi::remove_if(__first, __last, [&](source_quad_type &q) {
		for (litter_group_type *g = __pred.m_group_begin; g != __pred.m_group_end; ++g) {
			bool same = true;
			for (int i = 0; i < 4; i++) {
				float c = lanes(q.quad_t.m_corner1)[i] + (lanes(q.quad_t.m_corner1_to_4)[i] + lanes(q.quad_t.m_corner4_to_3)[i]) * 0.5f;
				float d = c - lanes(g->centre_position)[i];
				uint32_t bits;
				memcpy(&bits, &d, 4);
				if (bits & 0x7fffffffu) same = false;
			}
			if (same) return true;
		}
		return false;
	});""",
	0x3bd878: "\tfor (; __first != __last; ++__first) __f(*__first);\n\treturn __f;",
	0x3c2358: "\treturn sgi::find_if(__first, __last, [&](SpoolableEntity *&e) { return e == __val; });",
	0x3c24e0: "\tint n = 0;\n\tfor (; __first != __last; ++__first)\n\t\tif (*__first == __value) n++;\n\treturn n;",
	0x3c2790: FIND_PTR,
	# boost::bind(&IDrawToViewport::Draw, _1, viewport): gcc2 member pointer; index 3 = vtable entry 2 = Draw
	0x3c28f0: """	if (__f.f_.f_.__index != 3) dpl_pc_unimpl(0x3c28f0u, "for_each<bind_t<cmf1<IDrawToViewport>>>: member pointer other than Draw");
	for (; __first != __last; ++__first) __first->m_pPointer->Draw(__f.l_.a2_.t_);
	return __f;""",
	0x3c50f0: "\treturn cage_equal_range(__first, __last, __val, cage_cage_less);",
	0x3c5350: "\treturn cage_equal_range(__first, __last, __val, cage_refcount_less);",
	# dpl.h names this one (unused0, __first, __last, depth) but the PS2 passes (first $4, last $5, tag $6,
	# depth $7) (asm 0x3c5e80), as CAnimClipsModule::LoadAnimationFileFromMemory calls it
	0x3c5e80: "\tsgi::introsort_loop(unused0, __first, __depth_limit, " + CLIP_LESS + ");",
	0x3c6188: "\tsgi::final_insertion_sort(__first, __last, " + CLIP_LESS + ");",
	0x3c7250: "\treturn sgi::find_if(__first, __last, [&](registration &r) { return __pred.t_.pManagerAndModule == r.pManagerAndModule; });",
	0x3c78a8: "\treturn sgi::remove_if(__first, __last, [](CAutoPtr_IChunkDataModule_int_ &m) { return m.m_pPointer->AreYouDoneYet(); });",
	# FStepOccursBefore(a, b): a is not paused and (b is paused or a's remaining step is smaller; signed)
	0x3c88a8: """	if (__first.m_elem == __last.m_elem) return __first;
	auto frame = [](link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *l) { return static_cast<ITimeFrame *>(l); };
	for (auto *it = __first.m_elem->m_next; it != __last.m_elem; it = it->m_next) {
		ITimeFrame *a = frame(it), *b = frame(__first.m_elem);
		bool before = !a->m_paused && (b->m_paused || (int)a->m_step_remain.difference_ < (int)b->m_step_remain.difference_);
		if (before) __first.m_elem = it;
	}
	return __first;""",
}


def main():
	protos = {}
	for l in open(os.path.join(ROOT, "port/include/dpl.h")):
		m = re.match(r"^([^\s/].*\)); // .* (0x[0-9a-f]+)$", l.rstrip())
		if m:
			protos.setdefault(int(m.group(2), 16), m.group(1))
	out = ["// Generated by pc/tools/gen_stl_instances.py -- do not edit.",
	       "// PS2 STL template instances (SGI STL, gcc 2.95) with the inlined functors, for the PC build.",
	       '#include "dpl.h"', '#include "pc_rt.h"', '#include "../stl/sgi_algo.h"',
	       "#include <cmath>", "#include <cstring>", "", LANES, CAGE_CMP_REFCOUNT]
	for addr, body in BODIES.items():
		if addr not in protos:
			raise SystemExit(f"no dpl.h prototype for 0x{addr:x}")
		out.append(f"// 0x{addr:x}\n{protos[addr]} {{\n{body}\n}}\n")
	os.makedirs(os.path.dirname(OUT), exist_ok=True)
	open(OUT, "w").write("\n".join(out))
	print(f"{OUT}: {len(BODIES)} instances")


if __name__ == "__main__":
	main()
