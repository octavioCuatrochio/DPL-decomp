// STATUS: NOT STARTED

#include "Components.h"

struct CubeVolume {
	Orientation m_orientation;
	uint16_t m_extents_hi;
	uint16_t m_extents_lo;
	
	CubeVolume& operator=();
	CubeVolume();
	CubeVolume();
	MAv4 GetAxisLengths();
	MAm4 GetOrientation();
	MAm4 GetVolumeToWorld();
	MAm4 GetExtents();
	void SetExtents(MAm4ref extents);
};

struct Radius {
	uint16_t m_radius;
	
	Radius& operator=();
	Radius();
	Radius();
	float GetRadius();
	void SetRadius(float radius);
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

MAv4 attractor::Base::GetPosition() {
	Base *this;
	uint128_t t2;
	uint128_t t1;
	int x;
	int y;
	int z;
	uint128_t t2;
	uint128_t t1;
}

void attractor::Base::SetPosition(MAv4ref pos, bool model_relative) {
	Base *this;
	bool state;
	int x;
	int y;
	int z;
	MAreal result;
	MAreal result;
	MAreal result;
	int x;
	int y;
	int z;
	MAreal result;
	MAreal result;
	MAreal result;
}

MAm4 attractor::CubeVolume::GetExtents() {
	MAv4 lengths;
	MAm4 rot;
	CubeVolume *this;
	float scale_rootz;
	float scale_rooty;
	float scale_rootx;
	uint32_t extents;
	uint128_t t1;
	uint128_t t2;
	CubeVolume *this;
	MAv4 *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

void attractor::CubeVolume::SetExtents(MAm4ref extents) {
	uint16_t ext_x;
	uint16_t ext_y;
	uint16_t ext_z;
	uint32_t iextents;
	MAm4 rot;
	MAm4 *this;
	MAreal result;
	MAm4 *this;
	MAreal result;
	MAm4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	Orientation *this;
	uint32_t quat;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void attractor::Base::SetType(EAttractorType type) {}

EAttractorSubType attractor::Base::GetSubType() {
	uint32_t sub_type;
	Base *this;
	Base *this;
}

void attractor::Base::SetSubType(EAttractorSubType subtype) {
	uint32_t sub_type;
	Base *this;
}

MAv4 attractor::Direction::GetDirection() {}

void attractor::Direction::SetDirection(MAv4ref dir) {}

RegionId attractor::RegionId::GetRegionId() {}

void attractor::RegionId::SetRegionId(RegionId &region_id) {}

void attractor::InstanceIndex::SetInstanceIndex(uint32_t inst_index) {}

MAv4 attractor::Colour::GetColour() {
	uint128_t t2;
	uint128_t t1;
}

void attractor::Colour::SetColour(MAv4ref colour) {
	int r;
	int g;
	int b;
	MAreal result;
	MAreal result;
	MAreal result;
}

MAm4 attractor::Orientation::GetAttractorToWorld(MAv4ref position) {
	MAq quat;
	MAm4 *this;
	MAm4 result;
}

MAm4 attractor::Orientation::GetRotation() {
	MAq quat;
	uint128_t t2;
	uint128_t t1;
	MAm4 result;
}

void attractor::Orientation::SetOrientation(MAm4ref rotation) {
	uint32_t quat;
}

MAv4 attractor::CubeVolume::GetAxisLengths() {
	uint32_t extents;
	float scale_rootx;
	float scale_rooty;
	float scale_rootz;
	uint128_t t2;
	uint128_t t1;
}

float attractor::Radius::GetRadius() {}

void attractor::Radius::SetRadius(float radius) {}

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

EAttractorSubType EAttractorSubType attractor::impl::GetFirstSubTypeFor<void>(uint32_t type) {}

EAttractorSubType EAttractorSubType attractor::impl::GetLastSubTypeFor<void>(uint32_t type) {}
