// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXBULLETSHELL_H
#define PROJECTS_DRIVER4_SFX_SFXBULLETSHELL_H

struct CSfxBulletShell {
private:
	CParticlesEmitter *m_Shells;
	
public:
	CSfxBulletShell& operator=();
	CSfxBulletShell(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxBulletShell();
	CSfxBulletShell(CSfxBulletShell*, int, void);
	bool Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ);
	bool Booom();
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

void CSfxBulletShell::~CSfxBulletShell(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXBULLETSHELL_H
