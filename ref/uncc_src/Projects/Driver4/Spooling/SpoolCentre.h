// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_SPOOLCENTRE_H
#define PROJECTS_DRIVER4_SPOOLING_SPOOLCENTRE_H

struct SpoolCentre {
	float m_radiusAdjustment;
private:
	MAv2 m_centre;
	MAv2 m_requestedCentre;
	float m_timeUntilActive;
	float m_maximumVelocity;
	float m_residentRadius;
	float m_requestedRadius;
	CAutoPtr<SpoolManager,int> m_pSpoolManager;
	bool m_bAttached;
	
public:
	SpoolCentre& operator=();
	SpoolCentre();
	void Initialise(MAv2ref initialPos, float validFrom, float validTo, float velocityHint, bool primarySpoolCentre);
	void Release();
	void SetSpoolCentre(MAv2ref requestedCentre);
	void SetSpoolRadius(float requestedRadius);
	void SetValidFrom();
	void SetValidUntil();
	void SetVelocityHint();
	MAv2 GetSpoolCentre();
	float GetSpoolRadius();
	float GetMaxVelocity();
	SpoolCentre();
	SpoolCentre(SpoolCentre*, int, void);
	void UpdatePositionAndTimeUntilActive();
	void VisitNearbySpoolableEntitiesCalling(TSpoolableEntityVisitor visit, bool computeDistance);
private:
	float GetPrivateSpoolRadius();
};

typedef void (*TSpoolableEntityVisitor)(/* parameters unknown */);
extern bool g_bLoadIvr;
extern int gnrx;
extern int gnrz;
extern CFactory<SpoolCentre,ESingletonType_SpoolCentre,ECageType_End> singleton_SpoolCentre;
extern MAv2 bazaarentrance;
extern MAv2 bazaarcorners[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool insideConvexPoly(MAv2ref pt, MAv2 *corners, int nPts);
void SpoolCentre::~SpoolCentre(int __in_chrg);
bool ccw(MAv2ref a, MAv2ref b, MAv2ref c);
creator_function_return_type hamster::CHamsterObjectCreator<SpoolCentre, SpoolCentre>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolCentre.cppTsaaaa();

#endif // PROJECTS_DRIVER4_SPOOLING_SPOOLCENTRE_H
