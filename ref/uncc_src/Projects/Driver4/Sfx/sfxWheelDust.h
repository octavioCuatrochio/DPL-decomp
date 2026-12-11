// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXWHEELDUST_H
#define PROJECTS_DRIVER4_SFX_SFXWHEELDUST_H

enum tWheelDustColor {
	CSFXBULLETIMPACT_GRASS = 0,
	CSFXBULLETIMPACT_SAND = 1
};

struct CSfxWheelDust {
private:
	CParticlesEmitter *m_Dust;
	CParticlesEmitter *m_Mud;
	CParticlesEmitter *m_Grass;
	tWheelDustColor m_WheelDustColor;
	unsigned int uiUnavailable;
	
public:
	CSfxWheelDust& operator=();
	CSfxWheelDust(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxWheelDust();
	CSfxWheelDust(CSfxWheelDust*, int, void);
	void StartEmittingDust();
	void StopEmittingDust();
	void StartEmittingMud();
	void StopEmittingMud();
	void StartEmittingGrass();
	void StopEmittingGrass();
	void SetWheelPosition(float fPositionX, float fPositionY, float fPositionZ);
	void SetWheelPosition();
	void SetMudDirection(float fDirectionX, float fDirectionY, float fDirectionZ, float fStrenght);
	void SetMudDirection();
	void SetColor(tWheelDustColor iWheelDustColor);
	void DefineAsChaseCar();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction);
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxWheelDust::~CSfxWheelDust(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXWHEELDUST_H
