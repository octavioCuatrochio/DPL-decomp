// STATUS: NOT STARTED

#include "AutoPlaceCamera.h"

enum EAutoPlaceCamera {
	EAutoPlaceCamera_TestForSmashables = 0,
	EAutoPlaceCamera_IgnoreSmashables = 1
};

struct TreeShadowAttractorLineClipper : ICollector {
private:
	MAv4 line_start_;
	MAv4 line_dir_;
	float &line_length_;
	float hyp_scale;
	
public:
	TreeShadowAttractorLineClipper& operator=();
	TreeShadowAttractorLineClipper();
	/* vtable[1] */ virtual TreeShadowAttractorLineClipper(TreeShadowAttractorLineClipper*, int, void);
	TreeShadowAttractorLineClipper();
	/* vtable[2] */ virtual void AddResult(Base &attractor);
};

__vtbl_ptr_type camera::TreeShadowAttractorLineClipper virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &camera::TreeShadowAttractorLineClipper::~TreeShadowAttractorLineClipper,
		/* .__delta2 = */ 10800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &camera::TreeShadowAttractorLineClipper::AddResult,
		/* .__delta2 = */ 10848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

float camera::GetClosestCollisionDistanceWithWaterAndTrees(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, MAint terrain_check, float expand, water_test_enum water_test, float water_height) {
	float result;
	TreeShadowAttractorLineClipper clip_to_trees;
	MAreal result;
	MAreal result;
	float &line_length;
	float radius;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
}

MAv4 camera::AutoPlaceCamera(MAv4ref object_pos_in, MAv4ref object_dir, MAv4ref object_vel, float cam_distance, PHobject *ignore, EAutoPlaceCamera test) {
	MAv4 object_pos;
	PHushort coll_test;
	float fRandomness;
	MAv4 ideal_direction;
	float speed;
	STerrainInformation *terrain_info;
	MAv4 destination;
	STerrainInformation *destination_terrain_info;
	MAm4 ideal_rotate;
	float best_distance_combined;
	MAv4 best_pos;
	int multiplier_from;
	int multiplier_to;
	int multiplier_step;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAv4 &point;
	STerrainInformation *terrain_info;
	PHobject *ignore;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	STerrainInformation *terrain_info;
	PHobject *ignore;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	float fAngle;
	int multiplier;
	float use_angle;
	MAv4 check_direction;
	float test_dist;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t2;
	uint128_t t1;
	MAv4 result;
	float &test_dist;
	float distance;
	PHobject *ignore;
	PHushort coll_test;
	float water_height;
	int count;
	bool retest;
	float collision_distance;
	float test_dist2;
	float test_weighted_distance;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	uint64_t x80000000twice;
	uint128_t tmp;
}

void camera::EnsurePointIsAboveWaterAndTerrain(MAv4 &point, STerrainInformation *terrain_info, PHobject *ignore) {
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
}

void camera::TreeShadowAttractorLineClipper::~TreeShadowAttractorLineClipper(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

void camera::TreeShadowAttractorLineClipper::AddResult(Base &attractor) {
	MAv4 tree_pos;
	MAv4 line_dir_no_y;
	Base &rhs;
	MAreal result;
	MAreal dummy;
	MAreal result;
	float new_line_length;
}

bool camera::CollisionTest(float &test_dist, MAv4ref position, MAv4ref test_dir, float distance, PHobject *ignore, PHushort coll_test, float water_height) {
	bool retest;
	int count;
	float collision_distance;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}
