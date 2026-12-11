// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_CFLAREMANAGER_H
#define PROJECTS_DRIVER4_SFX_CFLAREMANAGER_H

typedef MAv4 MAv4ref;

struct CIFlareManager : IDrawToModelContainer {
protected:
	CFlareManager *m_pI;
	
public:
	CIFlareManager& operator=();
	CIFlareManager();
	/* vtable[1] */ virtual CIFlareManager(CIFlareManager*, int, void);
	void Initialise(bool b);
	void Reset();
	void AddFlare(MAv4ref v1, float f1, float f2, MAv4ref v2);
	void AddDirectionalFlare(MAv4ref v1, MAv4ref v2, float f1, float f2, MAv4ref v3);
	void PreDraw(CAutoPtr<IViewport_Draw,int> piViewport);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void CreateSirenFlashFlare(MAv4ref pos, MAv4ref pos2, MAv4ref colour, MAv4ref colour2, float fade, float size1, float size2, float size3, float flashbright, bool b2in1lights);
	void SetFlareSubstance(uint subst);
protected:
	CIFlareManager();
	void SetImplementation();
};

extern MAreal g_CarFlareXtraBright;
extern MAreal g_CarFlareXtraBig;
extern __vtbl_ptr_type CFlareManager virtual table[4];
extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CFlareManager,EFactoryType_FlareManager,ECageType_End> factory_FlareManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CFlareManager::~CFlareManager(int __in_chrg);
void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CFlareManager, IFlareManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Sfx_CFlareManager.cppkBaaaa();

#endif // PROJECTS_DRIVER4_SFX_CFLAREMANAGER_H
