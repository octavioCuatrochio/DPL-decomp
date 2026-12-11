// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXRETICULE_H
#define PROJECTS_DRIVER4_SFX_SFXRETICULE_H

typedef struct {
	MAv4 vecPosForRelease;
	float fScaleForRelease;
	float fRadius;
	float fAngle;
	float fAlpha;
	float fTimer;
	CAutoPtr<CTarget,int> p_target;
	EReticuleState eState;
} Reticule;

struct CSfxReticule {
private:
	CAutoPtr<IRuntimeModelModule,int> m_RuntimeTris;
	Reticule m_a_Reticules[6];
	int32 m_iCurrentReticule;
	int32 m_iNextReticule;
	float m_fAccuracy;
	float m_fSaturation;
	bool m_bRenderingEnabled;
	
public:
	CSfxReticule& operator=();
	CSfxReticule();
private:
	CSfxReticule();
	CSfxReticule(CSfxReticule*, int, void);
	void Initialise();
	void Shutdown();
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
public:
	void Invalidate();
	void NewTarget(CAutoPtr<CTarget,int> p_target);
	void SetOptionalTargets(CAutoPtr<CTarget,int> p_targetLeft, CAutoPtr<CTarget,int> p_targetRight);
	void SetAccuracy(float fAccuracy);
	void SetSaturation(float fSaturation);
	void EnableRendering();
	void DisableRendering();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxReticule::~CSfxReticule(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXRETICULE_H
