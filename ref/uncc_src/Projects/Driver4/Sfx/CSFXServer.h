// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_CSFXSERVER_H
#define PROJECTS_DRIVER4_SFX_CSFXSERVER_H

struct IObjectGetSFX : IInterface {
	IObjectGetSFX& operator=();
	IObjectGetSFX();
	IObjectGetSFX();
	/* vtable[1] */ virtual IObjectGetSFX(IObjectGetSFX*, int, void);
	/* vtable[2] */ virtual eVehiclePriority SFXRenderingPriority();
};

typedef CSfxSeaSparkles CVSfxSeaSparkles;

struct sHeadlightsOnRoad {
	MAv4 axis[3];
	MAv4 point;
	MAreal length;
	MAreal hwidth;
	MAreal alpha;
	bool lit[4];
};

typedef CSfxBulletImpact CVSfxBulletImpact;
typedef CSfxBulletShell CVSfxBulletShell;
typedef CSfxDebris CVSfxDebris;
typedef CSfxDebrisGlass CVSfxGlassSmash;
typedef CSfxDebrisSmoke CVSfxDebrisSmoke;
typedef CSfxExplosion CVSfxExplosion;
typedef CSfxGunSmoke CVSfxGunFire;
typedef CSfxSparks CVSfxSparks;
typedef CSfxSplash CVSfxSplash;

struct CISFXServer : IInterface {
protected:
	CSFXServer *m_pI;
	
public:
	CISFXServer& operator=();
	CISFXServer();
	/* vtable[1] */ virtual CISFXServer(CISFXServer*, int, void);
	void Initialise();
	void Step();
	void PreDraw(CAutoPtr<IViewport_Draw,int> piVP);
	void Draw(CAutoPtr<IViewport_Draw,int> piVP);
	void GetDustFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxDust *&sfx);
	void GetEngineSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxEngineSmoke *&sfx);
	void GetExhaustSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxExhaustSmoke *&sfx);
	void GetSkidmarkFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSkidmark *&sfx);
	void GetWheelSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxWheelSmoke *&sfx);
	void GetSeaSparklesFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxSeaSparkles *&sfx);
	void GetLeavesFX(CAutoPtr<IObjectGetSFX,int> iobj, CSfxLeaves *&sfx);
	void GetHelicopterSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxHelicopterSmoke *&sfx);
	CVSfxSparks* GetSparksFX();
	CVSfxSplash* GetSplashFX();
	CVSfxExplosion* GetExplosionFX();
	CVSfxGunFire* GetGunFireFX();
	CVSfxDebris* GetDebrisFX();
	CVSfxDebrisSmoke* GetDebrisSmokeFX();
	CVSfxGlassSmash* GetGlassSmashFX();
	CVSfxBulletImpact* GetBulletImpactFX();
	CVSfxBulletShell* GetBulletShellFX();
	CSfx3dDebris* Get3dDebrisFX();
	CSfxTracer* GetTracerFX();
	CSfxReticule* GetReticuleFX();
	void ReleaseDustFX(CVSfxDust *&sfx);
	void ReleaseEngineSmokeFX(CVSfxEngineSmoke *&sfx);
	void ReleaseExhaustSmokeFX(CVSfxExhaustSmoke *&sfx);
	void ReleaseSkidmarkFX(CVSkidmark *&sfx);
	void ReleaseWheelSmokeFX(CVSfxWheelSmoke *&sfx);
	void ReleaseSeaSparklesFX(CVSfxSeaSparkles *&sfx);
	void ReleaseLeavesFX(CSfxLeaves *&sfx);
	void ReleaseHelicopterSmokeFX(CVSfxHelicopterSmoke *&sfx);
	CAutoPtr<IFlareManager,int> GetFlareManager();
	void SetHeadlightsIntensity(float intensity);
	void SetFlareSubstance(uint subst);
	void AddBulletHole(MAv4 &position, MAv4 &normal, MAreal size);
	void AddPS2PlayerCarHeadlights(sHeadlightsOnRoad &hlreq, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2);
	void AddHeadlights(sHeadlightsOnRoad &hl);
	void AddBlobShadow(sBlobShadow &bs);
	void VehicleManagerShutdownNotice();
	void ResetEffectsOnMissionRestart();
protected:
	CISFXServer();
	void SetImplementation();
};

struct IFlareManager : CIFlareManager {
};

struct CAutoPtr<IFlareManager,int> {
	IFlareManager *m_pPointer;
	
	CAutoPtr<IFlareManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IFlareManager,int>& operator=();
	IFlareManager* operator->();
	IFlareManager* operator IFlareManager *();
	bool operator<();
};

struct sBlobShadow {
	MAv4 axis[3];
	MAv4 point;
	MAreal hlength;
	MAreal hwidth;
	MAreal fade;
	bool iscarshadow;
};

typedef CSfxEngineSmoke CVSfxEngineSmoke;
typedef CSfxExhaustSmoke CVSfxExhaustSmoke;
typedef CSfxWheelDust CVSfxDust;
typedef CSfxWheelSmoke CVSfxWheelSmoke;

struct cFixedStack<void *,3> {
private:
	void *m_Stack[3];
	void **m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	void*& top();
	void push();
	void pop();
	void pop();
	void*& operator[]();
	void*& operator[]();
	void reset();
	void clear();
	void** raw();
private:
	cFixedStack();
	cFixedStack<void *,3>& operator=();
};

extern __vtbl_ptr_type CSFXServer virtual table[3];
extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CSFXServer,ESingletonType_SFXServer,ECageType_End> singleton_SFXServer;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSFXServer::~CSFXServer(int __in_chrg);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxWheelDust, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxLeaves, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxEngineSmoke, 3>(cFixedStack<void *,3> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxExhaustSmoke, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CVSkidmark, 4>(cFixedStack<void *,4> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxWheelSmoke, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxSeaSparkles, 1>(cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX);
void void nSFXServerFX ShutdownKeeperFXPool<CSfxHelicopterSmoke, 1>(cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxWheelDust, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxLeaves, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxEngineSmoke, 3>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,3> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxExhaustSmoke, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CVSkidmark, 4>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,4> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxWheelSmoke, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void* GetFnFFXObject__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void* GetFnFFXObject__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX);
void* GetFnFFXObject__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void* GetFnFFXObject__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,6> &FreeSFX, cFixedStack<void *,6> &UsedSFX);
void* GetFnFFXObject__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void* GetFnFFXObject__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX);
void* GetFnFFXObject__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,1> &FreeSFX, cFixedStack<void *,1> &UsedSFX);
void* GetFnFFXObject__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,8> &FreeSFX, cFixedStack<void *,8> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxSeaSparkles, 1>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX);
void* GetFnFFXObject__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxWheelDust, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxLeaves, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxEngineSmoke, 3>(void *&ptr, cFixedStack<void *,3> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxExhaustSmoke, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CVSkidmark, 4>(void *&ptr, cFixedStack<void *,4> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxWheelSmoke, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxSeaSparkles, 1>(void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX);
void void nSFXServerFX GetKeeperFXObject<CSfxHelicopterSmoke, 1>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX);
void void nSFXServerFX ReleaseKeeperFXObject<CSfxHelicopterSmoke, 1>(void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX);
void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
void ReleaseUnusedFnFFX__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,6> &FreeSFX, cFixedStack<void *,6> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,1> &FreeSFX, cFixedStack<void *,1> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,8> &FreeSFX, cFixedStack<void *,8> &UsedSFX);
void ReleaseUnusedFnFFX__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ShutdownFnFFXPool__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ShutdownFnFFXPool__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX);
void ShutdownFnFFXPool__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ShutdownFnFFXPool__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,6> &FreeSFX, cFixedStack<void *,6> &UsedSFX);
void ShutdownFnFFXPool__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void ShutdownFnFFXPool__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX);
void ShutdownFnFFXPool__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,1> &FreeSFX, cFixedStack<void *,1> &UsedSFX);
void ShutdownFnFFXPool__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,8> &FreeSFX, cFixedStack<void *,8> &UsedSFX);
void ShutdownFnFFXPool__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX);
void void hamster::SHamsterDelete::operator()<IFlareManager>(IFlareManager *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CSFXServer, ISFXServer>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Sfx_CSFXServer.cppHLaaaa();

#endif // PROJECTS_DRIVER4_SFX_CSFXSERVER_H
