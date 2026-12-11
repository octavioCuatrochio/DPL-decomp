// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEVISUALS_H
#define PROJECTS_DRIVER4_LIFE_LIFEVISUALS_H

struct CLifeVisuals : IDrawToViewport, IUserCommand, ICharacterObserver {
private:
	bool m_bInMenu;
	EPlayer m_ePlayer;
	ICharacter *m_piDriver;
	CAutoPtr<IViewport,int> m_piViewport;
	unsigned int m_nDrawCount;
	
public:
	CLifeVisuals& operator=();
	CLifeVisuals();
	CLifeVisuals();
	/* vtable[1] */ virtual CLifeVisuals(CLifeVisuals*, int, void);
	CLifeVisuals* Initialise(EPlayer ePlayer, bool bSuspendViewports);
	void Step();
	void Enable(bool bEnable);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand, char *szParameters);
	/* vtable[2] */ virtual void Notify();
};

extern __vtbl_ptr_type CLifeVisuals::ICharacterObserver virtual table[4];
extern __vtbl_ptr_type CLifeVisuals::IUserCommand virtual table[4];
extern __vtbl_ptr_type CLifeVisuals virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CLifeVisuals,ESingletonType_LifeVisuals,ECageType_End> singleton_missionVisuals;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifeVisuals::~CLifeVisuals(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeVisuals, CLifeVisuals>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeVisuals.cppeqaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEVISUALS_H
