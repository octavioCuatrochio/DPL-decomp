// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/AutoPlaceCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/AutoPlaceCamera.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>


static inline float apc_dot4(const float *a, const float *b) {
	return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
}
static inline float apc_rsqrt(float x) {
	// VU0 vrsqrt / FPU rsqrt.s (PS2 uses |x|)
	return vu0_rsqrt(1.0f, fabsf(x));
}

// camera::TreeShadowAttractorLineClipper has a reference member and no constructor in dpl.h, so it cannot be
// built on PC. Same-layout local stand-in whose AddResult runs the real (ported) clipper code.
struct CAPCTreeClipper : public ICollector {
	struct MAv4 line_start_;
	struct MAv4 line_dir_;
	float *line_length_;
	float hyp_scale;
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		reinterpret_cast<camera__TreeShadowAttractorLineClipper *>(this)->camera__TreeShadowAttractorLineClipper::AddResult(attractor, distSq);
	}
};
static_assert(offsetof(CAPCTreeClipper, line_length_) == offsetof(camera__TreeShadowAttractorLineClipper, line_length_), "clipper layout");
static_assert(offsetof(CAPCTreeClipper, hyp_scale) == offsetof(camera__TreeShadowAttractorLineClipper, hyp_scale), "clipper layout");

// attractor::AccessorObject<attractor::pred::AlwaysTrue>: forwards every result to the collector.
struct CAPCAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit CAPCAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) { __vtable = nullptr; }
	void AddResult(struct attractor__Base &attractor, float distSq) override { m_collector.AddResult(attractor, distSq); }
};

// 0x297148 camera::GetClosestCollisionDistanceWithWaterAndTrees
float camera__GetClosestCollisionDistanceWithWaterAndTrees(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, MAint terrain_check, float expand, water_test_enum water_test, float water_height) {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// struct camera__TreeShadowAttractorLineClipper clip_to_trees;
	// MAreal result;
	// float &line_length;
	// float radius;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// Hand-written from the asm (0x297148).
	float result = physics__line_test__GetClosestCollisionDistance(start, direction, length, ignore, test_type, terrain_check, expand, water_test);
	float st[4], dir[4];
	memcpy(st, &start, 16);
	memcpy(dir, &direction, 16);
	float end_y = st[1] + dir[1] * result;
	if (end_y < water_height && water_height < st[1]) return (water_height - st[1]) / dir[1];
	CAPCTreeClipper clip_to_trees;
	memcpy(&clip_to_trees.line_start_, st, 16);
	float hy = dir[1];
	clip_to_trees.hyp_scale = apc_rsqrt(1.0f - hy * hy);
	float d[4] = {dir[0], 0.0f, dir[2], dir[3]};
	float q = apc_rsqrt(apc_dot4(d, d));
	for (int k = 0; k < 4; k++) d[k] = d[k] * q;
	memcpy(&clip_to_trees.line_dir_, d, 16);
	clip_to_trees.line_length_ = &result;
	Search search;
	memcpy(&search.m_where, st, 16);
	search.m_type = EAttractorType_Tree;
	search.m_radius = result;
	search.m_search_static_structures = true;
	search.m_search_runtime_structures = false;
	CAPCAlwaysTrueAccessor accessor(clip_to_trees);
	((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->FindAttractors(search, accessor);
	return result;
}

// 0x2972a8 camera::AutoPlaceCamera
struct MAv4 camera__AutoPlaceCamera(MAv4ref object_pos_in, MAv4ref object_dir, MAv4ref object_vel, float cam_distance, PHobject *ignore, EAutoPlaceCamera test) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 object_pos;
	// PHushort coll_test;
	// float fRandomness;
	// struct MAv4 ideal_direction;
	// float speed;
	// struct STerrainInformation *terrain_info;
	// struct MAv4 destination;
	// struct STerrainInformation *destination_terrain_info;
	// struct MAm4 ideal_rotate;
	// float best_distance_combined;
	// struct MAv4 best_pos;
	// int multiplier_from;
	// int multiplier_to;
	// int multiplier_step;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 &point;
	// PHobject *ignore;
	// uint128_t t1;
	// uint128_t t2;
	// float fAngle;
	// int multiplier;
	// float use_angle;
	// struct MAv4 check_direction;
	// float test_dist;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// struct MAv4 result;
	// float &test_dist;
	// float distance;
	// float water_height;
	// int count;
	// bool retest;
	// float collision_distance;
	// float test_dist2;
	// float test_weighted_distance;
	// uint64_t x80000000twice;
	// uint128_t tmp;
	// Hand-written from the asm (0x2972a8).
	PHushort coll_test = (test != EAutoPlaceCamera_IgnoreSmashables) ? 0x1ff : 2;
	alignas(16) struct MAv4 object_pos;
	memcpy(&object_pos, &object_pos_in, 16);
	float ideal[4], vel[4];
	memcpy(ideal, &object_dir, 16);
	memcpy(vel, &object_vel, 16);
	float fRandomness = maRand() * 0.34906587f;
	// PS2 FPU: sqrt.s of |x|
	float speed = sqrtf(fabsf(apc_dot4(vel, vel)));
	if (2.4f <= speed) {
		float inv = 1.0f / speed;
		for (int k = 0; k < 4; k++) ideal[k] = vel[k] * inv;
	}
	CTerrainSearch *terrain = (CTerrainSearch *)_7hamster_g_aSingletons[ESingletonType_TerrainSearch];
	struct STerrainInformation *terrain_info = nullptr;
	terrain->GetTerrainInformation(object_pos, terrain_info);
	alignas(16) struct MAv4 vUp;
	{
		const float up4[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		memcpy(&vUp, up4, 16);
	}
	float *op = AP_F4(object_pos.m_Vector);
	{
		struct STerrainInformation *ti = terrain_info;
		float h = ti->fHeight + 0.5f;
		if (op[1] < h) op[1] = h;
		if (op[1] < ti->fWaterHeight + 0.5f) {
			if (physics__line_test__GetClosestCollisionDistance(object_pos, vUp, 6.0f, ignore, 0x1ff, 100, 0.0f, dont_collide_with_water) == 6.0f)
				op[1] = ti->fWaterHeight + 0.5f;
		}
	}
	if (ignore == nullptr) ignore = physics__point_test__GetCollisionVolume(object_pos, nullptr, coll_test, 1, 0.0f);
	alignas(16) struct MAv4 ideal_direction;
	memcpy(&ideal_direction, ideal, 16);
	float dist = camera__GetClosestCollisionDistanceWithWaterAndTrees(object_pos, ideal_direction, speed + speed, ignore, coll_test, 100, 0.2f, collide_with_water, terrain_info->fWaterHeight);
	float o[4];
	memcpy(o, &object_pos, 16);
	float dest[4], t[4];
	for (int k = 0; k < 4; k++) dest[k] = o[k] + ideal[k] * dist;
	for (int k = 0; k < 4; k++) t[k] = dest[k] - o[k];
	if (0.5f < sqrtf(fabsf(apc_dot4(t, t)))) {
		for (int k = 0; k < 4; k++) dest[k] = dest[k] - ideal[k] * 0.5f;
	}
	alignas(16) struct MAv4 destination;
	memcpy(&destination, dest, 16);
	struct STerrainInformation *destination_terrain_info = nullptr;
	terrain->GetTerrainInformation(object_pos, destination_terrain_info);
	{
		struct STerrainInformation *ti = destination_terrain_info;
		float h = ti->fHeight + 0.5f;
		if (AP_F4(destination.m_Vector)[1] < h) AP_F4(destination.m_Vector)[1] = h;
		if (AP_F4(destination.m_Vector)[1] < ti->fWaterHeight + 0.5f) {
			if (physics__line_test__GetClosestCollisionDistance(destination, vUp, 6.0f, ignore, 0x1ff, 100, 0.0f, dont_collide_with_water) == 6.0f)
				AP_F4(destination.m_Vector)[1] = ti->fWaterHeight + 0.5f;
		}
	}
	memcpy(dest, &destination, 16);
	for (int k = 0; k < 4; k++) t[k] = dest[k] - o[k];
	if (1e-05f < sqrtf(fabsf(apc_dot4(t, t)))) {
		float q = apc_rsqrt(apc_dot4(t, t));
		for (int k = 0; k < 4; k++) ideal[k] = t[k] * q;
	}
	// ideal_rotate: col0 = norm(up x ideal), col1 = norm(ideal x col0), col2 = ideal, col3 = (0,0,0,1)
	float c0[4], c1[4];
	{
		const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		c0[0] = up[1] * ideal[2] - ideal[1] * up[2];
		c0[1] = up[2] * ideal[0] - ideal[2] * up[0];
		c0[2] = up[0] * ideal[1] - ideal[0] * up[1];
		c0[3] = 0.0f;
		float q = apc_rsqrt(apc_dot4(c0, c0));
		for (int k = 0; k < 4; k++) c0[k] = c0[k] * q;
		c1[0] = ideal[1] * c0[2] - c0[1] * ideal[2];
		c1[1] = ideal[2] * c0[0] - c0[2] * ideal[0];
		c1[2] = ideal[0] * c0[1] - c0[0] * ideal[1];
		c1[3] = 0.0f;
		q = apc_rsqrt(apc_dot4(c1, c1));
		for (int k = 0; k < 4; k++) c1[k] = c1[k] * q;
	}
	const float c3[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	float best_distance_combined = -0.1f;
	float best_pos[4];
	memcpy(best_pos, o, 16);
	bool lowSide = maRand() < 0.5f;
	int multiplier_step = lowSide ? -2 : 2;
	int multiplier_from = lowSide ? 1 : -1;
	int multiplier_to = lowSide ? -3 : 3;
	for (float fAngle = 0.08726647f; ; ) {
		if (multiplier_from != multiplier_to) {
			float use_angle = fAngle + fRandomness;
			int multiplier = multiplier_from;
			do {
				float a = use_angle * (float)multiplier;
				float s = vu0_sin(a);
				float c = vu0_cos(a);
				float water_height = terrain_info->fWaterHeight;
				float cd[4];
				for (int k = 0; k < 4; k++) cd[k] = ((c0[k] * s + c1[k] * 0.0f) + ideal[k] * c) + c3[k] * 0.0f;
				alignas(16) struct MAv4 check_direction;
				memcpy(&check_direction, cd, 16);
				int next = multiplier + multiplier_step;
				float test_dist = cam_distance;
				bool ok = false;
				for (int count = 0; count < 4;) {
					float d = camera__GetClosestCollisionDistanceWithWaterAndTrees(object_pos, check_direction, test_dist, ignore, coll_test, 100, 0.2f, collide_with_water, water_height);
					if (d < 0.5f) break;
					bool retest = false;
					if (d < test_dist - 0.05f) {
						test_dist = d - 0.5f;
						retest = true;
					}
					count++;
					if (!retest) { ok = true; break; }
				}
				if (ok) {
					float v[4], dn[4];
					for (int k = 0; k < 4; k++) v[k] = (o[k] + cd[k] * test_dist) - dest[k];
					float len = sqrtf(fabsf(apc_dot4(v, v)));
					float inv = 1.0f / len;
					for (int k = 0; k < 4; k++) dn[k] = v[k] * inv;
					alignas(16) struct MAv4 dir2;
					memcpy(&dir2, dn, 16);
					float r = camera__GetClosestCollisionDistanceWithWaterAndTrees(destination, dir2, len, ignore, coll_test, 100, 0.2f, collide_with_water, terrain_info->fWaterHeight);
					float f2 = r / len;
					float combined = test_dist / cam_distance + f2;
					if (best_distance_combined + 0.05f < combined) {
						best_distance_combined = combined;
						for (int k = 0; k < 4; k++) best_pos[k] = dest[k] + dn[k] * r;
					}
				}
				multiplier = next;
			} while (multiplier != multiplier_to);
		}
		fAngle = fAngle + 0.17453294f;
		if (!(fAngle <= 1.6580629f)) break;
	}
	uint32_t bits[4];
	{
		float dd[4];
		for (int k = 0; k < 4; k++) dd[k] = best_pos[k] - o[k];
		memcpy(bits, dd, 16);
	}
	alignas(16) struct MAv4 result;
	if ((((bits[0] | bits[2]) & 0x7fffffffu) == 0) && (((bits[1] | bits[3]) & 0x7fffffffu) == 0)) {
		alignas(16) struct MAm4 camMat = GameCamera::GetInstance()->GetCameraMatrix();
		memcpy(&result, &camMat.m_Matrix.col[3], 16);
	} else {
		memcpy(&result, best_pos, 16);
	}
	return result;
}

// 0x3c2a30 camera::TreeShadowAttractorLineClipper::~TreeShadowAttractorLineClipper
camera__TreeShadowAttractorLineClipper::~camera__TreeShadowAttractorLineClipper() {

  return;
}

// 0x3c2a60 camera::TreeShadowAttractorLineClipper::AddResult
void camera__TreeShadowAttractorLineClipper::AddResult(struct attractor__Base &attractor, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 tree_pos;
	// struct MAv4 line_dir_no_y;
	// struct attractor__Base &rhs;
	// MAreal result;
	// MAreal dummy;
	// float new_line_length;
	// Hand-written from the asm (0x3c2a60).
	if (this->line_length_ == 0.0f) return;
	alignas(16) struct MAv4 tree_pos = attractor.GetPosition();
	float tp[4], ls[4], dir[4], d[4];
	memcpy(tp, &tree_pos, 16);
	memcpy(ls, &this->line_start_, 16);
	memcpy(dir, &this->line_dir_, 16);
	tp[1] = ls[1];
	dir[1] = 0.0f;
	float q = apc_rsqrt(apc_dot4(dir, dir));
	for (int k = 0; k < 4; k++) dir[k] = dir[k] * q;
	for (int k = 0; k < 4; k++) d[k] = tp[k] - ls[k];
	float along = apc_dot4(dir, d);
	for (int k = 0; k < 4; k++) d[k] = d[k] - dir[k] * along;
	if (!(apc_dot4(d, d) < 4.0f)) return;
	float new_line_length = this->hyp_scale * (along - 2.0f);
	if (new_line_length < this->line_length_) this->line_length_ = new_line_length;
	if (this->line_length_ < 0.0f) this->line_length_ = 0.0f;
}

