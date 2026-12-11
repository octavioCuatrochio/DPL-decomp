// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXLEAVES_H
#define PROJECTS_DRIVER4_SFX_SFXLEAVES_H

struct CSfxLeaves {
private:
	MAv4 m_v4Velocity;
	MAv4 m_v4Direction;
	unsigned int uiUnavailable;
	CParticlesEmitter *m_pDust;
	
public:
	CSfxLeaves& operator=();
	CSfxLeaves(CAutoPtr<IModelContainer,int> pModelContainer);
	CSfxLeaves();
	CSfxLeaves(CSfxLeaves*, int, void);
	void StartEmittingLeaves();
	void StopEmittingLeaves();
	void SetWheelPosition(float fPositionX, float fPositionY, float fPositionZ);
	void SetWheelPosition();
	void SetVelocity(MAv4ref v4Velocity);
	void SetDirection(MAv4ref v4Dir);
	void SetYawParameters();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction);
	void Reset();
	bool IsAvailable();
	unsigned int GetActiveParticleNumber();
};

extern uint SUBTANCE_UPDATE_RATE;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxLeaves::~CSfxLeaves(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXLEAVES_H
