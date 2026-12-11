// STATUS: PORTED untested: 0x3bb748(PS2 crashes on random inputs) 0x3bcf48(world too large) 0x3bd100(PS2 crashes) 0x3bd1e8(PS2 crashes) 0x3bd2d0(PS2 crashes) 0x3bd3b8(PS2 crashes); all reviewed by hand against asm twice
// bucket: manual   PS2 file: Projects/Fundamental/algorithm/for_each_if.hpp
// Bodies: python3 -I tools/agent.py body Projects/Fundamental/algorithm/for_each_if.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bb748 litter_manager::delete_group ri::for_each_if<litter_manager::litter_group_type *, litter_manager::delete_group, litter_manager::outside_circle>
struct litter_manager__delete_group litter_manager__delete_group_ri__for_each_if_litter_manager__litter_group_type____litter_manager__delete_group__litter_manager__outside_circle_(struct litter_group_type *begin, struct litter_group_type *end, struct litter_manager__delete_group func, struct outside_circle pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dir;
	// MAreal result;
	// struct MAv2 result;
	// struct MAv2 &rhs;
	litter_manager__delete_group f = func;
	for (struct litter_group_type *group = begin; group != end; group = group + 1) {
		const float *centre = AP_F4(group->centre_position.m_Vector);
		float dirX = centre[0] - AP_F4(pred.m_centre.m_Vector.v)[0];
		float dirZ = centre[2] - AP_F4(pred.m_centre.m_Vector.v)[1];
		if (pred.m_radius_squared < dirX * dirX + dirZ * dirZ) {
			f(*group);
		}
	}
	return f;
}

// 0x3bcf48 litter_manager::collect_road_quads ri::for_each_if<AI::Atlas::SpatialUnit::RoadIteratorClass, litter_manager::collect_road_quads, litter_manager::is_littered_road>
struct litter_manager__collect_road_quads litter_manager__collect_road_quads_ri__for_each_if_AI__Atlas__SpatialUnit__RoadIteratorClass__litter_manager__collect_road_quads__litter_manager__is_littered_road_(struct AI__Atlas__SpatialUnit__RoadIteratorClass begin, struct AI__Atlas__SpatialUnit__RoadIteratorClass end, struct litter_manager__collect_road_quads func, struct is_littered_road pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Atlas__SpatialUnit__RoadIteratorClass &rhs;
	// struct AI__Road__Class &ref;
	// struct AI__Atlas__SpatialUnit__RoadIteratorClass returnValue;
	// struct AI__Road__Class &road;
	litter_manager__collect_road_quads f = func;
	while (begin.m_ptr != end.m_ptr || begin.m_index != end.m_index) {
		struct AI__Atlas__SpatialUnit__RoadIteratorClass current = begin;
		begin.m_index = (unsigned short)(begin.m_index + 1);
		struct AI__Road__Class &road = *current;
		if (road.matchesTerrain() && road.vehicleRouteFind() && road.litter()) {
			f(road);
		}
	}
	return f;
}

// 0x3bd100 litter_manager::generate_litter<litter_manager::no_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::no_distribution>, litter_manager::has_distribution_type>
struct litter_manager__generate_litter_litter_manager__no_distribution_ litter_manager__generate_litter_litter_manager__no_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__no_distribution___litter_manager__has_distribution_type_(struct source_quad_type *begin, struct source_quad_type *end, struct litter_manager__generate_litter_litter_manager__no_distribution_ func, struct has_distribution_type pred) {
	litter_manager__generate_litter_litter_manager__no_distribution_ f = func;
	for (struct source_quad_type *source = begin; source != end; source = source + 1) {
		if (source->distribution == pred.m_distribution) {
			f(*source);
		}
	}
	return f;
}

// 0x3bd1e8 litter_manager::generate_litter<litter_manager::left_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::left_distribution>, litter_manager::has_distribution_type>
struct litter_manager__generate_litter_litter_manager__left_distribution_ litter_manager__generate_litter_litter_manager__left_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__left_distribution___litter_manager__has_distribution_type_(struct source_quad_type *begin, struct source_quad_type *end, struct litter_manager__generate_litter_litter_manager__left_distribution_ func, struct has_distribution_type pred) {
	litter_manager__generate_litter_litter_manager__left_distribution_ f = func;
	for (struct source_quad_type *source = begin; source != end; source = source + 1) {
		if (source->distribution == pred.m_distribution) {
			f(*source);
		}
	}
	return f;
}

// 0x3bd2d0 litter_manager::generate_litter<litter_manager::right_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::right_distribution>, litter_manager::has_distribution_type>
struct litter_manager__generate_litter_litter_manager__right_distribution_ litter_manager__generate_litter_litter_manager__right_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__right_distribution___litter_manager__has_distribution_type_(struct source_quad_type *begin, struct source_quad_type *end, struct litter_manager__generate_litter_litter_manager__right_distribution_ func, struct has_distribution_type pred) {
	litter_manager__generate_litter_litter_manager__right_distribution_ f = func;
	for (struct source_quad_type *source = begin; source != end; source = source + 1) {
		if (source->distribution == pred.m_distribution) {
			f(*source);
		}
	}
	return f;
}

// 0x3bd3b8 litter_manager::generate_litter<litter_manager::left_and_right_distribution> ri::for_each_if<litter_manager::source_quad_type *, litter_manager::generate_litter<litter_manager::left_and_right_distribution>, litter_manager::has_distribution_type>
struct litter_manager__generate_litter_litter_manager__left_and_right_distribution_ litter_manager__generate_litter_litter_manager__left_and_right_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__left_and_right_distribution___litter_manager__has_distribution_type_(struct source_quad_type *begin, struct source_quad_type *end, struct litter_manager__generate_litter_litter_manager__left_and_right_distribution_ func, struct has_distribution_type pred) {
	litter_manager__generate_litter_litter_manager__left_and_right_distribution_ f = func;
	for (struct source_quad_type *source = begin; source != end; source = source + 1) {
		if (source->distribution == pred.m_distribution) {
			f(*source);
		}
	}
	return f;
}

