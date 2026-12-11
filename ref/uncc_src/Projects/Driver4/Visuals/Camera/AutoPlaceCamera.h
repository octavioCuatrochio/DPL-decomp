// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_AUTOPLACECAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_AUTOPLACECAMERA_H

struct AlwaysTrue {
	AlwaysTrue& operator=();
	AlwaysTrue();
	AlwaysTrue();
	bool operator()();
};

struct AccessorObject<attractor::pred::AlwaysTrue> : AccessorObjectBase {
	ICollector &m_collector;
	AlwaysTrue m_pred;
	
	AccessorObject();
	AccessorObject();
	AccessorObject<attractor::pred::AlwaysTrue>& operator=();
	/* vtable[1] */ virtual void AddResult();
};

extern __vtbl_ptr_type camera::TreeShadowAttractorLineClipper virtual table[4];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

float camera::GetClosestCollisionDistanceWithWaterAndTrees(MAv4ref start, MAv4ref direction, float length, PHobject *ignore, PHushort test_type, MAint terrain_check, float expand, water_test_enum water_test, float water_height);
MAv4 camera::AutoPlaceCamera(MAv4ref object_pos_in, MAv4ref object_dir, MAv4ref object_vel, float cam_distance, PHobject *ignore, EAutoPlaceCamera test);
void camera::EnsurePointIsAboveWaterAndTerrain(MAv4 &point, STerrainInformation *terrain_info, PHobject *ignore);
void camera::TreeShadowAttractorLineClipper::~TreeShadowAttractorLineClipper(int __in_chrg);
bool camera::CollisionTest(float &test_dist, MAv4ref position, MAv4ref test_dir, float distance, PHobject *ignore, PHushort coll_test, float water_height);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_AUTOPLACECAMERA_H
