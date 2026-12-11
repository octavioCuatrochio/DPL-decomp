// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_ADDITIONALPHYSICS_H
#define PROJECTS_DRIVER4_ADDITIONALPHYSICS_H

typedef int PHint;
typedef short unsigned int PHushort;

enum water_test_enum {
	dont_collide_with_water = 0,
	collide_with_water = 1
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

float physics::line_test::GetClosestCollisionDistance(MAv4ref start, MAv4ref end, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test);
MAv4 physics::line_test::GetClosestCollisionPoint(MAv4ref start, MAv4ref end, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test);
float physics::line_test::GetClosestCollisionDistance(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test);
MAv4 physics::line_test::GetClosestCollisionPoint(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand, water_test_enum water_test);
PHobject* physics::point_test::GetCollisionVolume(MAv4ref point, PHobject *ignore, PHushort test_type, PHint terrain_check, float expand);

#endif // PROJECTS_DRIVER4_ADDITIONALPHYSICS_H
