// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXWHEELSMOKE_H
#define PROJECTS_DRIVER4_SFX_SFXWHEELSMOKE_H

struct CSfxWheelSmoke {
private:
	CParticlesEmitter *m_Wheel;
	unsigned int uiUnavailable;
	
public:
	CSfxWheelSmoke& operator=();
	CSfxWheelSmoke(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxWheelSmoke();
	CSfxWheelSmoke(CSfxWheelSmoke*, int, void);
	void StartEmittingSmoke();
	void StopEmittingSmoke();
	void SetWheelPosition();
	void SetWheelPosition();
	void SetAlpha();
	void Step();
	void Draw();
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxWheelSmoke::~CSfxWheelSmoke(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXWHEELSMOKE_H
