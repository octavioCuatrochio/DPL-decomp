// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_CNEWHEADLIGHTS_H
#define PROJECTS_DRIVER4_SFX_CNEWHEADLIGHTS_H

struct CNewHeadLights {
private:
	MAm4 m_m4VehicleTransform;
	bool m_bSomethingToDraw;
	sHeadlightsOnRoad m_PlayerCarHeadlights;
	MAv4 m_v4LeftHLpos;
	MAv4 m_v4RightHLpos;
	CAutoPtr<IRuntimeModelModule,int> m_piRTHeadLights;
	MAreal m_fIntensity;
	
public:
	CNewHeadLights& operator=();
	CNewHeadLights();
	CNewHeadLights();
	CNewHeadLights(CNewHeadLights*, int, void);
	void Initialise();
	void Step();
	void Draw(CViewport *piViewport);
	void PreDraw();
	void AddHeadlights(sHeadlightsOnRoad &HeadLight, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2);
	void SetHeadlightsIntensity(float &fIntensity);
	bool Valid();
	void Shutdown();
private:
	void AddMeshVert();
	MAv4 GetMidpoint();
	STerrainInformation* GetTerrainInfo();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CNewHeadLights::~CNewHeadLights(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_CNEWHEADLIGHTS_H
