// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_INTERIORFRUSTUM_H
#define PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_INTERIORFRUSTUM_H

struct InteriorFrustum {
private:
	float m_Xmin;
	float m_Xmax;
	float m_Ymin;
	float m_Ymax;
	bool m_empty;
	float m_nearest_corner;
	MAv4 m_near_plane;
	MAm4 m_world_to_camera;
	
public:
	InteriorFrustum& operator=();
	InteriorFrustum(InteriorFrustum &frustum, MAm4 &portal_corners);
	InteriorFrustum();
	InteriorFrustum();
	bool IsEmpty();
	float GetNearestPoint();
private:
	void ClipPolyToPlane(MAv4 &plane, MAv4 *in_points, uint32 num_in_points, MAv4 *out_points, uint32 &num_out_points);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_StaticInstances_InteriorFrustum.cppAOaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_INTERIORFRUSTUM_H
