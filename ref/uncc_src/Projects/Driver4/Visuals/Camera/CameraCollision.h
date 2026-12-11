// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CAMERACOLLISION_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CAMERACOLLISION_H

struct CCameraCollision {
private:
	MAm4 m_matPreviousAdjusted;
	MAm4 m_matAdjusted;
	int m_nRetestCollisionCounter;
	int32 m_iCollisionCounter;
	
public:
	CCameraCollision& operator=();
	CCameraCollision(MAm4 &rmatCamera, float fInterestDist);
	CCameraCollision();
	bool Step(MAm4 &rmatCamera, float fInterestDistance, PHobject *phobjIgnore, float fIgnoreRadius, MAreal *p_fDist, MAv4 *p_norm, bool bConsiderDynamics);
	void ForceCameraMatrix(MAm4ref rmatCamera, MAv4 vecTarget);
	void Draw(SCameraDrawData &rDrawData);
	void AdjustMatrix(MAm4 &rmatToAdjust);
	void ResetPrevious(MAv4ref v4InterestVelocity);
};

extern float g_fCamColObjectExpansion;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool LineTest(MAv4 &vecIntersect, MAv4ref vecFrom, MAv4ref vecTo, PHobject *phobjIgnore, PHLineCollisionResult **pp_result, bool bConsiderDynamics);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CameraCollision.cppqtaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CAMERACOLLISION_H
