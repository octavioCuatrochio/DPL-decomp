// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/collect_road_quads.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/collect_road_quads.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x288a80 litter_manager::collect_road_quads::operator()
void litter_manager__collect_road_quads::operator()(struct AI__Road__Class &road) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char num_lanes_with;
	// unsigned char num_lanes_against;
	// unsigned char num_parking_lanes;
	// unsigned char num_pavement_lanes;
	// int num_lanes;
	// struct AI__Spline__Class *spline_array_begin;
	// struct AI__Spline__Class *spline_array_end;
	// MAv2ref spool_centre;
	// float search_radius;
	// source_quad_container &source_quads;
	// float min_x;
	// float max_x;
	// float road_diameter;
	// struct pair_const_AI__Road__NormalLane__Class___const_AI__Road__NormalLane__Class___ lane_with_extents;
	// struct pair_const_AI__Road__NormalLane__Class___const_AI__Road__NormalLane__Class___ lane_against_extents;
	// float &__b;
	// struct AI__Road__ParkingLane__Class *parking_lane_array_start;
	// struct pair_const_AI__Road__ParkingLane__Class___const_AI__Road__ParkingLane__Class___ parking_lane_extents;
	// struct AI__Road__PavementLane__Class *pavement_lane_array_start;
	// float pavement_offset;
	// struct pair_const_AI__Road__PavementLane__Class___const_AI__Road__PavementLane__Class___ pavement_lane_extents;
	unsigned char num_lanes_with = road.m_normalLaneArraySizeArray[0];
	unsigned char num_lanes_against = road.m_normalLaneArraySizeArray[1];
	unsigned char num_parking_lanes = road.m_parkingLaneArraySize;
	unsigned char num_pavement_lanes = road.m_pavementLaneArraySize;
	int num_lanes = (((int)num_lanes_with + (int)num_lanes_against) >> 1) + num_parking_lanes + num_pavement_lanes;
	AI__Spline__Class *spline_array_begin = road.splineArray();
	AI__Spline__Class *spline_array_end = spline_array_begin + road.splineArraySize();
	position_x_less_than pred;
	if (num_pavement_lanes == 0) {
		if (num_lanes == 0) {
			litter_manager__collect_spline_quads f = {this->m_spool_centre, this->m_source_quads, distribution_none, 7.0f, this->m_search_radius};
			for_each_AI__Spline__Class____litter_manager__collect_spline_quads_(spline_array_begin, spline_array_end, f);
		} else {
			float min_x = 9999.0f;
			float max_x = -9999.0f;
			if (num_lanes_with != 0) {
				AI__Road__NormalLane__Class *lanes = road.normalLaneArray(AIDirectionWith);
				auto ext = pair_AI__Road__NormalLane__Class____AI__Road__NormalLane__Class____ri__minmax_element_AI__Road__NormalLane__Class____litter_manager__position_x_less_than_(lanes, lanes + num_lanes_with, pred);
				min_x = ext.first->offsetPosition().m_Vector.v[0];
				max_x = ext.second->offsetPosition().m_Vector.v[0];
			}
			if (num_lanes_against != 0) {
				AI__Road__NormalLane__Class *lanes = road.normalLaneArray(AIDirectionAgainst);
				auto ext = pair_AI__Road__NormalLane__Class____AI__Road__NormalLane__Class____ri__minmax_element_AI__Road__NormalLane__Class____litter_manager__position_x_less_than_(lanes, lanes + num_lanes_against, pred);
				float v = ext.first->offsetPosition().m_Vector.v[0];
				min_x = (v < min_x) ? v : min_x;
				v = ext.second->offsetPosition().m_Vector.v[0];
				max_x = (max_x < v) ? v : max_x;
			}
			if (num_parking_lanes != 0) {
				AI__Road__ParkingLane__Class *lanes = road.parkingLaneArray();
				auto ext = pair_AI__Road__ParkingLane__Class____AI__Road__ParkingLane__Class____ri__minmax_element_AI__Road__ParkingLane__Class____litter_manager__position_x_less_than_(lanes, lanes + num_parking_lanes, pred);
				float v = ext.first->offsetPosition().m_Vector.v[0];
				min_x = (v < min_x) ? v : min_x;
				v = ext.second->offsetPosition().m_Vector.v[0];
				max_x = (max_x < v) ? v : max_x;
			}
			float road_diameter = (max_x - min_x) + 4.0f;
			if (2.0f <= road_diameter) {
				litter_manager__collect_spline_quads f = {this->m_spool_centre, this->m_source_quads, distribution_left_and_right, road_diameter, this->m_search_radius};
				for_each_AI__Spline__Class____litter_manager__collect_spline_quads_(spline_array_begin, spline_array_end, f);
			}
		}
	} else if (num_lanes_with != 0 || num_lanes_against != 0 || num_parking_lanes != 0) {
		AI__Road__PavementLane__Class *pavement_lane_array_start = road.pavementLaneArray();
		if (num_pavement_lanes == 1) {
			float pavement_offset = pavement_lane_array_start->offsetPosition().m_Vector.v[0];
			if (0.0f <= pavement_offset) {
				litter_manager__collect_spline_quads f = {this->m_spool_centre, this->m_source_quads, distribution_right, (pavement_offset - 2.0f) + (pavement_offset - 2.0f), this->m_search_radius};
				for_each_AI__Spline__Class____litter_manager__collect_spline_quads_(spline_array_begin, spline_array_end, f);
			} else {
				litter_manager__collect_spline_quads f = {this->m_spool_centre, this->m_source_quads, distribution_left, (pavement_offset - 2.0f) * -2.0f, this->m_search_radius};
				for_each_AI__Spline__Class____litter_manager__collect_spline_quads_(spline_array_begin, spline_array_end, f);
			}
		} else {
			auto ext = pair_AI__Road__PavementLane__Class____AI__Road__PavementLane__Class____ri__minmax_element_AI__Road__PavementLane__Class____litter_manager__position_x_less_than_(pavement_lane_array_start, pavement_lane_array_start + num_pavement_lanes, pred);
			float second_x = ext.second->offsetPosition().m_Vector.v[0];
			float first_x = ext.first->offsetPosition().m_Vector.v[0];
			float road_diameter = (second_x - first_x) - 4.0f;
			if (2.0f <= road_diameter) {
				litter_manager__collect_spline_quads f = {this->m_spool_centre, this->m_source_quads, distribution_left_and_right, road_diameter, this->m_search_radius};
				for_each_AI__Spline__Class____litter_manager__collect_spline_quads_(spline_array_begin, spline_array_end, f);
			}
		}
	}
}

