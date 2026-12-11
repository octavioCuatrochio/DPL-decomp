// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXEXHAUSTSMOKE_H
#define PROJECTS_DRIVER4_SFX_SFXEXHAUSTSMOKE_H

struct CSfxExhaustSmoke {
private:
	CParticlesEmitter *m_Smoke;
	float m_fAlphaRatio;
	unsigned int uiUnavailable;
	
public:
	CSfxExhaustSmoke& operator=();
	CSfxExhaustSmoke(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxExhaustSmoke();
	CSfxExhaustSmoke(CSfxExhaustSmoke*, int, void);
	void StartEmittingSmoke();
	void StopEmittingSmoke();
	void SetAlphaRatio(float fRatio);
	void SetPosition();
	void SetPosition();
	void SetDirection(float fDirectionX, float fDirectionY, float fDirectionZ);
	void SetDirection();
	void SetScale(float scale);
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

void CSfxExhaustSmoke::~CSfxExhaustSmoke(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXEXHAUSTSMOKE_H
