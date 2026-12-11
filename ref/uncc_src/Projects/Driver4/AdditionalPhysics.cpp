// STATUS: NOT STARTED

#include "AdditionalPhysics.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

float physics::line_test::GetClosestCollisionDistance(MAv4ref start, MAv4ref end, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test) {
	MAv4 direction;
	float length;
	MAreal result;
	MAreal s;
	MAreal dummy;
	float length;
	PHobject *ignore;
	PHushort test_type;
	PHint terrain_check;
	float expand;
	water_test_enum water_test;
	PHLineCollisionResult collision_result;
	PHLineCollisionParameters params;
}

MAv4 physics::line_test::GetClosestCollisionPoint(MAv4ref start, MAv4ref end, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test) {
	MAv4 direction;
	float length;
	MAreal result;
	MAreal s;
	MAreal dummy;
	float length;
	PHobject *ignore;
	PHushort test_type;
	PHint terrain_check;
	float expand;
	water_test_enum water_test;
	water_test_enum water_test;
	float expand;
	PHint terrain_check;
	PHushort test_type;
	PHobject *ignore;
	float length;
	PHLineCollisionParameters params;
	PHLineCollisionResult collision_result;
	MAreal dummy;
}

float physics::line_test::GetClosestCollisionDistance(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test) {
	PHLineCollisionParameters params;
	PHLineCollisionResult collision_result;
}

MAv4 physics::line_test::GetClosestCollisionPoint(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test) {
	float length;
	PHobject *ignore;
	PHushort test_type;
	PHint terrain_check;
	float expand;
	water_test_enum water_test;
	PHLineCollisionResult collision_result;
	PHLineCollisionParameters params;
	MAreal dummy;
}

PHobject* physics::point_test::GetCollisionVolume(MAv4ref point, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand) {
	PHLineCollisionParameters params;
	PHLineCollisionResult collision_result;
	uint128_t t2;
	uint128_t t1;
}
