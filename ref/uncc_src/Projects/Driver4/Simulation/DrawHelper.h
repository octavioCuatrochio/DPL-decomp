// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_DRAWHELPER_H
#define PROJECTS_DRIVER4_SIMULATION_DRAWHELPER_H

enum EObjectSize {
	EObjectSize_Small = 0,
	EObjectSize_Medium = 1,
	EObjectSize_Large = 2,
	EObjectSize_NumberOf = 3
};

struct SDrawHelper {
	MAm4 m_camera_to_world;
	MAv4 m_camera_forward;
	MAv4 m_frustum_left;
	MAv4 m_frustum_right;
	MAv4 m_shadow_direction;
	CAutoPtr<IViewport,int> m_viewport;
	MAreal m_tan_FOV;
	MAreal m_aspect;
	MAreal m_lod_multiplier;
	MAreal m_shadow_ratio;
	bool m_include_shadows;
	bool m_shadow_lod;
	bool m_night_time_lod;
	static MAreal m_max_small_object_size;
	static MAreal m_min_large_object_size;
	static float m_draw_distance[3];
	static float m_lod_boundary[2];
	
	SDrawHelper& operator=();
	SDrawHelper(MAm4ref camera_to_world, CAutoPtr<IViewport,int> viewport);
	SDrawHelper();
	bool IsInFrustumCamRel(MAv4 cr_position, MAreal bounding_radius, MAreal draw_distance, ELodType &lod, MAreal &nearest_distance);
	bool IsInFrustum();
	bool IsInFrustum();
	static MAreal GetBoundingRadius(/* parameters unknown */);
	static EObjectSize GetObjectSize(/* parameters unknown */);
	static MAreal GetCutoffDistance(/* parameters unknown */);
	static ELodType GetLod(/* parameters unknown */);
};

extern MAreal SDrawHelper::m_max_small_object_size;
extern MAreal SDrawHelper::m_min_large_object_size;
extern float SDrawHelper::m_draw_distance[3];
extern float SDrawHelper::m_lod_boundary[2];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);

#endif // PROJECTS_DRIVER4_SIMULATION_DRAWHELPER_H
