// STATUS: NOT STARTED

#include "CSFXServer.h"

typedef CSfxHelicopterSmoke CVSfxHelicopterSmoke;

// warning: multiple differing types with the same name (enum constant not equal)
enum eVehicleControl {
	eVehicleControlPlayer = 0,
	eVehicleControlAIPhysicsActor = 1,
	eVehicleControlScripted = 2,
	eVehicleControlCopAI = 3,
	eVehicleControlCivAIBeached = 4,
	eVehicleControlCivAICruising = 5,
	eVehicleControlNonPhysical = 6,
	eVehicleControlUnknown = 7,
	eVehicleControlNumTypes = 8,
	eVehiclePriorityPlayer = 0,
	eVehiclePriorityForeground = 2,
	eVehiclePriorityBackground = 5,
	eVehicleControl32Bit = -1
};

struct CAutoPtr<IObjectGetSFX,int> {
	IObjectGetSFX *m_pPointer;
	
	CAutoPtr<IObjectGetSFX,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IObjectGetSFX,int>& operator=();
	IObjectGetSFX* operator->();
	IObjectGetSFX* operator IObjectGetSFX *();
	bool operator<();
};

struct sSFXAllocationRecord<void> {
	CAutoPtr<IObjectGetSFX,int> piClient;
	void **pClientPtr;
};

struct cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> {
private:
	sSFXAllocationRecord<void> m_Stack[6];
	sSFXAllocationRecord<void> *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sSFXAllocationRecord<void>& top();
	void push();
	void pop();
	void pop();
	sSFXAllocationRecord<void>& operator[]();
	sSFXAllocationRecord<void>& operator[]();
	void reset();
	void clear();
	sSFXAllocationRecord<void>* raw();
private:
	cFixedStack();
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6>& operator=();
};

struct cFixedStack<void *,6> {
private:
	void *m_Stack[6];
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
	cFixedStack<void *,6>& operator=();
};

struct cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> {
private:
	sSFXAllocationRecord<void> m_Stack[3];
	sSFXAllocationRecord<void> *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sSFXAllocationRecord<void>& top();
	void push();
	void pop();
	void pop();
	sSFXAllocationRecord<void>& operator[]();
	sSFXAllocationRecord<void>& operator[]();
	void reset();
	void clear();
	sSFXAllocationRecord<void>* raw();
private:
	cFixedStack();
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3>& operator=();
};

struct cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> {
private:
	sSFXAllocationRecord<void> m_Stack[4];
	sSFXAllocationRecord<void> *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sSFXAllocationRecord<void>& top();
	void push();
	void pop();
	void pop();
	sSFXAllocationRecord<void>& operator[]();
	sSFXAllocationRecord<void>& operator[]();
	void reset();
	void clear();
	sSFXAllocationRecord<void>* raw();
private:
	cFixedStack();
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4>& operator=();
};

struct cFixedStack<void *,4> {
private:
	void *m_Stack[4];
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
	cFixedStack<void *,4>& operator=();
};

struct cFixedStack<void *,16> {
private:
	void *m_Stack[16];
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
	cFixedStack<void *,16>& operator=();
};

struct cFixedStack<void *,1> {
private:
	void *m_Stack[1];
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
	cFixedStack<void *,1>& operator=();
};

struct cFixedStack<void *,8> {
private:
	void *m_Stack[8];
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
	cFixedStack<void *,8>& operator=();
};

struct cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> {
private:
	sSFXAllocationRecord<void> m_Stack[1];
	sSFXAllocationRecord<void> *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sSFXAllocationRecord<void>& top();
	void push();
	void pop();
	void pop();
	sSFXAllocationRecord<void>& operator[]();
	sSFXAllocationRecord<void>& operator[]();
	void reset();
	void clear();
	sSFXAllocationRecord<void>* raw();
private:
	cFixedStack();
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1>& operator=();
};

struct CSFXServer : ISFXServer {
private:
	CAutoPtr<IModelContainer,int> m_piParticlesMC;
	CAutoPtr<IModelContainer,int> m_piParticlesLineMC;
	CAutoPtr<IModelContainer,int> m_piVRTMMC;
	CNewHeadLights *m_pNewHeadLights;
	cHeadLights *m_pHeadLights;
	cBlobShadows *m_pBlobShadows;
	CSfxTracer *m_pTracers;
	CSfxReticule *m_pReticule;
	CAutoPtr<IFlareManager,int> m_FlareManager;
	CSfx3dDebris m_3dDebris;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> m_UsedSFXDust;
	cFixedStack<void *,6> m_FreeSFXDust;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> m_UsedSFXLeaves;
	cFixedStack<void *,6> m_FreeSFXLeaves;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> m_UsedSFXEngineSmoke;
	cFixedStack<void *,3> m_FreeSFXEngineSmoke;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> m_UsedSFXExhaustSmoke;
	cFixedStack<void *,6> m_FreeSFXExhaustSmoke;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> m_UsedSFXSkidmark;
	cFixedStack<void *,4> m_FreeSFXSkidmark;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> m_UsedSFXWheelSmoke;
	cFixedStack<void *,6> m_FreeSFXWheelSmoke;
	cFixedStack<void *,16> m_UsedSFXSparks;
	cFixedStack<void *,16> m_FreeSFXSparks;
	cFixedStack<void *,4> m_UsedSFXSplash;
	cFixedStack<void *,4> m_FreeSFXSplash;
	cFixedStack<void *,16> m_UsedSFXBulletImpact;
	cFixedStack<void *,16> m_FreeSFXBulletImpact;
	cFixedStack<void *,6> m_UsedSFXExplosion;
	cFixedStack<void *,6> m_FreeSFXExplosion;
	cFixedStack<void *,16> m_UsedSFXGunFire;
	cFixedStack<void *,16> m_FreeSFXGunFire;
	cFixedStack<void *,4> m_UsedSFXDebris;
	cFixedStack<void *,4> m_FreeSFXDebris;
	cFixedStack<void *,1> m_UsedSFXDebrisSmoke;
	cFixedStack<void *,1> m_FreeSFXDebrisSmoke;
	cFixedStack<void *,8> m_UsedSFXGlassSmash;
	cFixedStack<void *,8> m_FreeSFXGlassSmash;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> m_UsedSFXSeaSparkles;
	cFixedStack<void *,1> m_FreeSFXSeaSparkles;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> m_UsedSFXHelicopterSmoke;
	cFixedStack<void *,1> m_FreeSFXHelicopterSmoke;
	cFixedStack<void *,16> m_UsedSFXBulletShell;
	cFixedStack<void *,16> m_FreeSFXBulletShell;
	cRMMQuadDecalBucket m_BulletHoles;
	
public:
	CSFXServer& operator=();
	CSFXServer();
	CSFXServer();
	/* vtable[1] */ virtual CSFXServer(CSFXServer*, int, void);
	void Initialise();
	void Step();
	void PreDraw(CAutoPtr<IViewport_Draw,int> piViewport);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void GetDustFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxDust *&ptr);
	void GetEngineSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxEngineSmoke *&ptr);
	void GetExhaustSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxExhaustSmoke *&ptr);
	void GetSkidmarkFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSkidmark *&ptr);
	void GetWheelSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxWheelSmoke *&ptr);
	void GetSeaSparklesFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxSeaSparkles *&ptr);
	void GetLeavesFX(CAutoPtr<IObjectGetSFX,int> piClient, CSfxLeaves *&ptr);
	void GetHelicopterSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxHelicopterSmoke *&ptr);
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
	void ReleaseDustFX(CVSfxDust *&ptr);
	void ReleaseEngineSmokeFX(CVSfxEngineSmoke *&ptr);
	void ReleaseExhaustSmokeFX(CVSfxExhaustSmoke *&ptr);
	void ReleaseSkidmarkFX(CVSkidmark *&ptr);
	void ReleaseWheelSmokeFX(CVSfxWheelSmoke *&ptr);
	void ReleaseSeaSparklesFX(CVSfxSeaSparkles *&ptr);
	void ReleaseLeavesFX(CSfxLeaves *&ptr);
	void ReleaseHelicopterSmokeFX(CVSfxHelicopterSmoke *&ptr);
	CAutoPtr<IFlareManager,int> GetFlareManager();
	void SetHeadlightsIntensity(float intensity);
	void SetFlareSubstance(uint subst);
	void VehicleManagerShutdownNotice();
	void ResetEffectsOnMissionRestart();
	void AddBulletHole(MAv4 &position, MAv4 &normal, MAreal bullet_hole_size);
	void AddHeadlights(sHeadlightsOnRoad &hlreq);
	void AddPS2PlayerCarHeadlights(sHeadlightsOnRoad &hlreq, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2);
	void AddBlobShadow(sBlobShadow &bsreq);
private:
	void ReleaseUnusedFX();
};

struct SHamsterObject_OnHeap<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer> {
	SHamsterObject_OnHeap<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer>,hamster::SHamsterObject_InCage<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer,ECageType_End> > : SHamsterObject_OnHeap<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer> {
};

struct CHamsterObject<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer>,hamster::SHamsterObject_InCage<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer,ECageType_End> > {
};

struct CSingleton<CSFXServer,ESingletonType_SFXServer,ECageType_End> : CHamsterObject<CSFXServer,hamster::ESingletonType,ESingletonType_SFXServer,ISFXServer,ECageType_End> {
};

__vtbl_ptr_type CSFXServer virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSFXServer::~CSFXServer,
		/* .__delta2 = */ 16680
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer,
		/* .__delta2 = */ -12392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::AreYouDoneYet,
		/* .__delta2 = */ -12344
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CSFXServer,ESingletonType_SFXServer,ECageType_End> singleton_SFXServer;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CSFXServer::Initialise() {
	int iSkidmarkCount;
	SRTModel createmodel;
	PI_MODEL_HANDLE modelHandle;
	cFixedStack<sHeadlightsOnRoad,10> *this;
	int count;
	int count;
	unsigned int id;
	creator_function_return_type p;
}

void CSFXServer::Step() {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	int index;
	CSfxWheelSmoke *this;
	CParticlesEmitter *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,6> *this;
	int index;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,1> *this;
	int index;
	cFixedStack<void *,8> *this;
	int index;
	int index;
	CSfxSeaSparkles *this;
	CParticlesEmitter *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxBulletShell *this;
	CParticlesEmitter *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
}

void CSFXServer::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	float fStepFraction;
	bool showsfx;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxExhaustSmoke *this;
	float fDrawTimeFraction;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxWheelSmoke *this;
	float fDrawTimeFraction;
	int index;
	CSfxSparks *this;
	float fDrawTimeFraction;
	cFixedStack<void *,4> *this;
	int index;
	CSfxSplash *this;
	float fDrawTimeFraction;
	cFixedStack<void *,16> *this;
	int index;
	CSfxBulletImpact *this;
	CAutoPtr<IViewport,int> pViewport;
	float fDrawTimeFraction;
	cFixedStack<void *,6> *this;
	int index;
	cFixedStack<void *,16> *this;
	int index;
	CSfxGunSmoke *this;
	float fDrawTimeFraction;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,1> *this;
	int index;
	CSfxDebrisSmoke *this;
	float fDrawTimeFraction;
	cFixedStack<void *,8> *this;
	int index;
	CSfxDebrisGlass *this;
	float fDrawTimeFraction;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	CSfxSeaSparkles *this;
	float fDrawTimeFraction;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	CSfxHelicopterSmoke *this;
	float fDrawTimeFraction;
}

void CSFXServer::~CSFXServer(int __in_chrg) {
	CSFXServer *this;
	SHamsterDelete d;
	ISFXServer *this;
	int __in_chrg;
	int __in_chrg;
	CISFXServer *this;
	IInterface *this;
	int __in_chrg;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxWheelDust, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxLeaves, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxEngineSmoke, 3>(cFixedStack<void *,3> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<void *,3> *this;
	cFixedStack<void *,3> *this;
	cFixedStack<void *,3> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxExhaustSmoke, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CVSkidmark, 4>(cFixedStack<void *,4> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxWheelSmoke, 6>(cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxSeaSparkles, 1>(cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
}

void void nSFXServerFX ShutdownKeeperFXPool<CSfxHelicopterSmoke, 1>(cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX) {
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
}

void void nSFXServerFX GetKeeperFXObject<CSfxWheelDust, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	uint geti;
	cFixedStack<void *,6> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxWheelDust *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
}

void void nSFXServerFX GetKeeperFXObject<CSfxLeaves, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	uint geti;
	cFixedStack<void *,6> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxLeaves *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
}

void void nSFXServerFX GetKeeperFXObject<CSfxEngineSmoke, 3>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,3> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> &UsedSFX) {
	uint geti;
	cFixedStack<void *,3> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,3> *this;
	cFixedStack<void *,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	CSfxEngineSmoke *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
}

void void nSFXServerFX GetKeeperFXObject<CSfxExhaustSmoke, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	uint geti;
	cFixedStack<void *,6> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	CSfxExhaustSmoke *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxExhaustSmoke *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxExhaustSmoke *this;
}

void void nSFXServerFX GetKeeperFXObject<CVSkidmark, 4>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,4> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> &UsedSFX) {
	uint geti;
	cFixedStack<void *,4> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
}

void void nSFXServerFX GetKeeperFXObject<CSfxWheelSmoke, 6>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	uint geti;
	cFixedStack<void *,6> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	CSfxWheelSmoke *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxWheelSmoke *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	CSfxWheelSmoke *this;
}

void* GetFnFFXObject__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	uint mini;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxSparks *this;
	void *ptr;
	cFixedStack<void *,16> *this;
	int index;
	CSfxSparks *this;
}

void* GetFnFFXObject__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX) {
	uint mini;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int i;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int index;
	CSfxSplash *this;
	void *ptr;
	cFixedStack<void *,4> *this;
	int index;
}

void* GetFnFFXObject__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	uint mini;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxBulletImpact *this;
	void *ptr;
	cFixedStack<void *,16> *this;
	int index;
}

void* GetFnFFXObject__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,6> &FreeSFX, cFixedStack<void *,6> &UsedSFX) {
	uint mini;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	int i;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	int index;
	CSfxExplosion *this;
	void *ptr;
	cFixedStack<void *,6> *this;
	int index;
}

void* GetFnFFXObject__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	uint mini;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxGunSmoke *this;
	void *ptr;
	cFixedStack<void *,16> *this;
	int index;
}

void* GetFnFFXObject__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX) {
	uint mini;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int i;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int index;
	CSfxDebris *this;
	void *ptr;
	cFixedStack<void *,4> *this;
	int index;
}

void* GetFnFFXObject__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,1> &FreeSFX, cFixedStack<void *,1> &UsedSFX) {
	uint mini;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	int i;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	int index;
	CSfxDebrisSmoke *this;
	void *ptr;
	cFixedStack<void *,1> *this;
	int index;
}

void* GetFnFFXObject__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,8> &FreeSFX, cFixedStack<void *,8> &UsedSFX) {
	uint mini;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	int i;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	int index;
	CSfxDebrisGlass *this;
	void *ptr;
	cFixedStack<void *,8> *this;
	int index;
	CSfxDebrisGlass *this;
}

void void nSFXServerFX GetKeeperFXObject<CSfxSeaSparkles, 1>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX) {
	uint geti;
	cFixedStack<void *,1> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	CSfxSeaSparkles *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	CSfxSeaSparkles *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	CSfxSeaSparkles *this;
}

void* GetFnFFXObject__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	uint mini;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	void *ptr;
	cFixedStack<void *,16> *this;
	int index;
	CSfxBulletShell *this;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxWheelDust, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	void *&_Val;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxLeaves, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	void *&_Val;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxEngineSmoke, 3>(void *&ptr, cFixedStack<void *,3> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,3> *this;
	cFixedStack<void *,3> *this;
	void *&_Val;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxExhaustSmoke, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	void *&_Val;
}

void void nSFXServerFX ReleaseKeeperFXObject<CVSkidmark, 4>(void *&ptr, cFixedStack<void *,4> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	cFixedStack<void *,4> *this;
	void *&_Val;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxWheelSmoke, 6>(void *&ptr, cFixedStack<void *,6> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	void *&_Val;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxSeaSparkles, 1>(void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<void *,1> *this;
	void *&_Val;
}

void void nSFXServerFX GetKeeperFXObject<CSfxHelicopterSmoke, 1>(CAutoPtr<IObjectGetSFX,int> piClient, void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX) {
	uint geti;
	cFixedStack<void *,1> *this;
	sSFXAllocationRecord<void> R;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	CSfxHelicopterSmoke *this;
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
}

void void nSFXServerFX ReleaseKeeperFXObject<CSfxHelicopterSmoke, 1>(void *&ptr, cFixedStack<void *,1> &FreeSFX, cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> &UsedSFX) {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,1> *this;
	cFixedStack<void *,1> *this;
	void *&_Val;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

unsigned int CSfxWheelSmoke::GetActiveParticleNumber() {
	CParticlesEmitter *this;
}

unsigned int CSfxWheelDust::GetActiveParticleNumber() {
	CParticlesEmitter *this;
	CParticlesEmitter *this;
	CParticlesEmitter *this;
}

unsigned int CSfxExhaustSmoke::GetActiveParticleNumber() {
	CParticlesEmitter *this;
}

unsigned int CSfxSeaSparkles::GetActiveParticleNumber() {
	CParticlesEmitter *this;
}

unsigned int CSfxBulletShell::GetActiveParticleNumber() {
	CParticlesEmitter *this;
}

unsigned int CSfxLeaves::GetActiveParticleNumber() {
	CParticlesEmitter *this;
}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

CSFXServer* CSFXServer::CSFXServer() {
	ISFXServer *this;
	CISFXServer *this;
	IInterface *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,6> *this;
	CISFXServer *this;
	CSFXServer *ipI;
}

CSfx3dDebris* CSFXServer::Get3dDebrisFX() {}

CSfxTracer* CSFXServer::GetTracerFX() {}

CSfxReticule* CSFXServer::GetReticuleFX() {}

CAutoPtr<IFlareManager,int> CSFXServer::GetFlareManager() {}

void CSFXServer::SetHeadlightsIntensity(float intensity) {}

void CSFXServer::SetFlareSubstance(uint subst) {}

void CSFXServer::VehicleManagerShutdownNotice() {}

void CSFXServer::AddBulletHole(MAv4 &position, MAv4 &normal, MAreal bullet_hole_size) {}

void CSFXServer::AddHeadlights(sHeadlightsOnRoad &hlreq) {}

void CSFXServer::AddPS2PlayerCarHeadlights(sHeadlightsOnRoad &hlreq, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2) {}

void CSFXServer::AddBlobShadow(sBlobShadow &bsreq) {}

void CSFXServer::PreDraw(CAutoPtr<IViewport_Draw,int> piViewport) {}

void CSFXServer::ResetEffectsOnMissionRestart() {
	int i;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<void *,4> *this;
	int index;
}

void CSFXServer::ReleaseUnusedFX() {}

void CSFXServer::GetDustFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxDust *&ptr) {}

void CSFXServer::GetLeavesFX(CAutoPtr<IObjectGetSFX,int> piClient, CSfxLeaves *&ptr) {}

void CSFXServer::GetEngineSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxEngineSmoke *&ptr) {}

void CSFXServer::GetExhaustSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxExhaustSmoke *&ptr) {}

void CSFXServer::GetSkidmarkFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSkidmark *&ptr) {}

void CSFXServer::GetWheelSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxWheelSmoke *&ptr) {}

CVSfxSparks* CSFXServer::GetSparksFX() {}

CVSfxSplash* CSFXServer::GetSplashFX() {}

CVSfxBulletImpact* CSFXServer::GetBulletImpactFX() {}

CVSfxExplosion* CSFXServer::GetExplosionFX() {}

CVSfxGunFire* CSFXServer::GetGunFireFX() {}

CVSfxDebris* CSFXServer::GetDebrisFX() {}

CVSfxDebrisSmoke* CSFXServer::GetDebrisSmokeFX() {}

CVSfxGlassSmash* CSFXServer::GetGlassSmashFX() {}

void CSFXServer::GetSeaSparklesFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxSeaSparkles *&ptr) {}

CVSfxBulletShell* CSFXServer::GetBulletShellFX() {}

void CSFXServer::ReleaseDustFX(CVSfxDust *&ptr) {}

void CSFXServer::ReleaseLeavesFX(CSfxLeaves *&ptr) {}

void CSFXServer::ReleaseEngineSmokeFX(CVSfxEngineSmoke *&ptr) {}

void CSFXServer::ReleaseExhaustSmokeFX(CVSfxExhaustSmoke *&ptr) {}

void CSFXServer::ReleaseSkidmarkFX(CVSkidmark *&ptr) {}

void CSFXServer::ReleaseWheelSmokeFX(CVSfxWheelSmoke *&ptr) {}

void CSFXServer::ReleaseSeaSparklesFX(CVSfxSeaSparkles *&ptr) {}

void CSFXServer::GetHelicopterSmokeFX(CAutoPtr<IObjectGetSFX,int> piClient, CVSfxHelicopterSmoke *&ptr) {}

void CSFXServer::ReleaseHelicopterSmokeFX(CVSfxHelicopterSmoke *&ptr) {}

void CISFXServer::Initialise() {}

void CISFXServer::Step() {}

void CISFXServer::PreDraw(CAutoPtr<IViewport_Draw,int> piVP) {
	CSFXServer *this;
}

void CISFXServer::Draw(CAutoPtr<IViewport_Draw,int> piVP) {}

void CISFXServer::GetDustFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxDust *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetEngineSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxEngineSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetExhaustSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxExhaustSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetSkidmarkFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSkidmark *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetWheelSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxWheelSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetSeaSparklesFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxSeaSparkles *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetHelicopterSmokeFX(CAutoPtr<IObjectGetSFX,int> iobj, CVSfxHelicopterSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::GetLeavesFX(CAutoPtr<IObjectGetSFX,int> iobj, CSfxLeaves *&sfx) {
	CSFXServer *this;
}

CVSfxSparks* CISFXServer::GetSparksFX() {
	CSFXServer *this;
}

CVSfxSplash* CISFXServer::GetSplashFX() {
	CSFXServer *this;
}

CVSfxExplosion* CISFXServer::GetExplosionFX() {
	CSFXServer *this;
}

CVSfxGunFire* CISFXServer::GetGunFireFX() {
	CSFXServer *this;
}

CVSfxDebris* CISFXServer::GetDebrisFX() {
	CSFXServer *this;
}

CVSfxDebrisSmoke* CISFXServer::GetDebrisSmokeFX() {
	CSFXServer *this;
}

CVSfxGlassSmash* CISFXServer::GetGlassSmashFX() {
	CSFXServer *this;
}

CVSfxBulletImpact* CISFXServer::GetBulletImpactFX() {
	CSFXServer *this;
}

CVSfxBulletShell* CISFXServer::GetBulletShellFX() {
	CSFXServer *this;
}

CSfx3dDebris* CISFXServer::Get3dDebrisFX() {
	CSFXServer *this;
}

CSfxTracer* CISFXServer::GetTracerFX() {
	CSFXServer *this;
}

CSfxReticule* CISFXServer::GetReticuleFX() {
	CSFXServer *this;
}

void CISFXServer::ReleaseDustFX(CVSfxDust *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseEngineSmokeFX(CVSfxEngineSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseExhaustSmokeFX(CVSfxExhaustSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseSkidmarkFX(CVSkidmark *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseWheelSmokeFX(CVSfxWheelSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseSeaSparklesFX(CVSfxSeaSparkles *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseHelicopterSmokeFX(CVSfxHelicopterSmoke *&sfx) {
	CSFXServer *this;
}

void CISFXServer::ReleaseLeavesFX(CSfxLeaves *&sfx) {
	CSFXServer *this;
}

CAutoPtr<IFlareManager,int> CISFXServer::GetFlareManager() {}

void CISFXServer::SetHeadlightsIntensity(float intensity) {
	CSFXServer *this;
	float intensity;
}

void CISFXServer::SetFlareSubstance(uint subst) {
	CSFXServer *this;
}

void CISFXServer::AddBulletHole(MAv4 &position, MAv4 &normal, MAreal size) {
	CSFXServer *this;
}

void CISFXServer::AddPS2PlayerCarHeadlights(sHeadlightsOnRoad &hlreq, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2) {
	CSFXServer *this;
}

void CISFXServer::AddHeadlights(sHeadlightsOnRoad &hl) {
	CSFXServer *this;
}

void CISFXServer::AddBlobShadow(sBlobShadow &bs) {
	CSFXServer *this;
}

void CISFXServer::VehicleManagerShutdownNotice() {}

void CISFXServer::ResetEffectsOnMissionRestart() {
	CSFXServer *this;
	int i;
	int index;
	cFixedStack<CSFXServer::sSFXAllocationRecord<void>,4> *this;
	int index;
	cFixedStack<void *,4> *this;
}

void ReleaseUnusedFnFFX__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxSparks *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ReleaseUnusedFnFFX__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX) {
	int i;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int index;
	CSfxSplash *this;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
}

void ReleaseUnusedFnFFX__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxBulletImpact *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ReleaseUnusedFnFFX__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,6> &FreeSFX, cFixedStack<void *,6> &UsedSFX) {
	int i;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	int index;
	CSfxExplosion *this;
	cFixedStack<void *,6> *this;
	int index;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	int index;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
}

void ReleaseUnusedFnFFX__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	CSfxGunSmoke *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ReleaseUnusedFnFFX__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX) {
	int i;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int index;
	CSfxDebris *this;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	int index;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
}

void ReleaseUnusedFnFFX__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,1> &FreeSFX, cFixedStack<void *,1> &UsedSFX) {
	int i;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	int index;
	CSfxDebrisSmoke *this;
	cFixedStack<void *,1> *this;
	int index;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	int index;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
}

void ReleaseUnusedFnFFX__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,8> &FreeSFX, cFixedStack<void *,8> &UsedSFX) {
	int i;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	int index;
	CSfxDebrisGlass *this;
	cFixedStack<void *,8> *this;
	int index;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	int index;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
}

void ReleaseUnusedFnFFX__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	int i;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	int index;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ShutdownFnFFXPool__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ShutdownFnFFXPool__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX) {
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
}

void ShutdownFnFFXPool__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ShutdownFnFFXPool__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,6> &FreeSFX, cFixedStack<void *,6> &UsedSFX) {
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
	cFixedStack<void *,6> *this;
}

void ShutdownFnFFXPool__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void ShutdownFnFFXPool__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,4> &FreeSFX, cFixedStack<void *,4> &UsedSFX) {
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
	cFixedStack<void *,4> *this;
}

void ShutdownFnFFXPool__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,1> &FreeSFX, cFixedStack<void *,1> &UsedSFX) {
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
	cFixedStack<void *,1> *this;
}

void ShutdownFnFFXPool__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,8> &FreeSFX, cFixedStack<void *,8> &UsedSFX) {
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
	cFixedStack<void *,8> *this;
}

void ShutdownFnFFXPool__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(cFixedStack<void *,16> &FreeSFX, cFixedStack<void *,16> &UsedSFX) {
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
	cFixedStack<void *,16> *this;
}

void void hamster::SHamsterDelete::operator()<IFlareManager>(IFlareManager *pPointer) {
	ECageType eCage;
	IFlareManager *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CSFXServer, ISFXServer>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_CSFXServer.cppHLaaaa() {}
