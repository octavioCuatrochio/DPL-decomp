// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_SHOOTING_BULLSEYE_H
#define PROJECTS_DRIVER4_SIMULATION_SHOOTING_BULLSEYE_H

struct CAutoPtr<CTarget,int> {
	CTarget *m_pPointer;
	
	CAutoPtr<CTarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CTarget,int>& operator=();
	CTarget* operator->();
	CTarget* operator CTarget *();
	bool operator<();
};

struct CBullseye {
private:
	ECharacterRoles m_myRole;
	
public:
	CBullseye& operator=();
	CBullseye();
	CBullseye();
	CBullseye(CBullseye*, int, void);
	void Initialise(ECharacterRoles role);
	bool GetBestTarget_OnFoot(MAv4 CharacterPos, MAv4 CameraPos, MAv4 CameraDir, CAutoPtr<CTarget,int> &p_targetRef);
	void GetOptionalTargets_OnFoot(MAv4 CharacterPos, CAutoPtr<CTarget,int> p_targetIgnore, MAv4 CameraPos, MAv4 CameraDir, CAutoPtr<CTarget,int> &p_targetLeftRef, CAutoPtr<CTarget,int> &p_targetRightRef);
	bool GetBestTarget_InCar(MAv4 position, MAv4 direction, MAv4 up, MAv4 CameraPos, MAv4 CameraDir, STargetAngleBounds &angleBounds, CAutoPtr<CTarget,int> &p_targetRef, CAutoPtr<IVehicle,int> piVehicleIgnore);
	void GetOptionalTargets_InCar(MAv4 position, CAutoPtr<CTarget,int> p_targetIgnore, MAv4 direction, MAv4 up, MAv4 CameraPos, MAv4 CameraDir, STargetAngleBounds &angleBounds, CAutoPtr<CTarget,int> &p_targetLeftRef, CAutoPtr<CTarget,int> &p_targetRightRef, CAutoPtr<IVehicle,int> piVehicleIgnore);
	void PassengerMode();
private:
	float GetPriority(MAv4 position, MAv4 direction, MAv4 up, CTarget &targetRef, MAv4ref cameraPosition, MAv4ref cameraDirection, bool bUseCamera, STargetAngleBounds &angleBounds, STargetPriority &anglePriority);
	bool LineOfSight(MAv4 myposition, MAv4 targetposition, PHobject *pExclude, Instance *pExcludeStatic, bool bStaticsOnly);
};

enum eTargetBias {
	eTargetBias_Bad = -2,
	eTargetBias_Undef = -1,
	eTargetBias_None = 0,
	eTargetBias_ToMin = 1,
	eTargetBias_ToMax = 2
};

struct STargetAngleBounds {
	MAreal m_fMin;
	MAreal m_fCentre;
	MAreal m_fMax;
	MAreal m_fCamera;
	bool m_bRangeBound;
	bool m_bCameraBound;
	MAreal m_fRange;
	MAreal m_fRangeHeading;
	MAreal m_fRangeMin;
	MAreal m_fRangeMax;
	MAreal m_fRangeScale;
	eTargetBias m_eBias;
	MAreal m_fWeight;
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CBullseye::~CBullseye(int __in_chrg);
bool WillingToShootAt(ECharacterRoles myRole, ECharacterRoles targetRole);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Shooting_Bullseye.cppGAaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_SHOOTING_BULLSEYE_H
