// STATUS: NOT STARTED

#include "DrawHelper.h"

MAreal SDrawHelper::m_max_small_object_size = 13.f;
MAreal SDrawHelper::m_min_large_object_size = 97.f;

float SDrawHelper::m_draw_distance[3] = {
	/* [0] = */ 75.f,
	/* [1] = */ 225.f,
	/* [2] = */ 300.f
};

float SDrawHelper::m_lod_boundary[2] = {
	/* [0] = */ 0.29f,
	/* [1] = */ 0.5f
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

SDrawHelper* SDrawHelper::SDrawHelper(MAm4ref camera_to_world, CAutoPtr<IViewport,int> viewport) {
	MAm4 *this;
	MAm4 *this;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal tan_FOV_aspect_adj;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAreal x;
}

bool SDrawHelper::IsInFrustumCamRel(MAv4 cr_position, MAreal bounding_radius, MAreal draw_distance, ELodType &lod, MAreal &nearest_distance) {
	MAreal dist_to_cameraSq;
	MAreal dist_infront_cam;
	MAreal distance_to_camera;
	MAreal result;
	MAreal result;
	ELodType &lhs;
	ELodType &lhs;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal x;
	ELodType &lhs;
	ELodType &lhs;
}

MAreal SDrawHelper::GetBoundingRadius(PI_MODEL_HANDLE model_handle) {
	MAv4 bounds[8];
	float max_distSq;
	int i;
	MAreal result;
	MAreal x;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

EObjectSize SDrawHelper::GetObjectSize(MAreal bounding_radius) {}

MAreal SDrawHelper::GetCutoffDistance(MAreal bounding_radius) {
	MAreal bounding_radius;
}

ELodType SDrawHelper::GetLod(MAreal distance_to_camera, MAreal cutoff_distance) {
	float ratio;
}
