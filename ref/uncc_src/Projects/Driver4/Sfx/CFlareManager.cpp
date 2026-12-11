// STATUS: NOT STARTED

#include "CFlareManager.h"

struct FLARE_DATA {
	MAv4 v4WorldPos;
	MAv4 v4WorldDir;
	MAv4 v4Colour;
	float fSizeOnScreen;
	float fDistTowardCamera;
	bool isdirectional;
};

struct CFlareManager : IFlareManager {
private:
	bool m_bIsNight;
	cQuadDecalBucket *m_pBucket;
	CAutoPtr<IModelContainer,int> m_piRTMMC;
	MAm4 m_m4Identity;
	MAv4 m_v4CamPos;
	uint m_Substance;
	MAm4 m_CameraMatrix;
	float m_FOV;
	uint m_FlaresDrawn;
	float m_fStepFraction;
	float m_cfov;
	float m_sfov;
	
public:
	CFlareManager& operator=();
	CFlareManager();
	CFlareManager();
	/* vtable[1] */ virtual CFlareManager(CFlareManager*, int, void);
	void Initialise(bool bEnabled);
	void Reset();
	void AddFlare(MAv4ref v4WorldPos, float fSizeOnScreen, float fDistTowardCamera, MAv4ref v4Colour);
	void AddDirectionalFlare(MAv4ref v4WorldPos, MAv4ref v4WorldDir, float fSizeOnScreen, float fDistTowardCamera, MAv4ref v4Colour);
	void PreDraw(CAutoPtr<IViewport_Draw,int> piViewport);
	void Draw(CAutoPtr<IModelContainer,int> piMC);
	/* vtable[2] */ virtual void Draw();
	void CreateSirenFlashFlare(MAv4ref posin, MAv4ref pos2in, MAv4ref colourin, MAv4ref colour2in, float fade, float size1, float size2, float size3, float flashbright, bool b2in1lights);
	void SetFlareSubstance(uint subst);
private:
	void SetVert(SStripVertexPNTC &vert, MAv4 &pos, MAv4 &norm, MAreal u, MAreal v, MAv4 &colour);
	void DrawFlare(FLARE_DATA &drawflare, MAv4ref v4CameraPos, MAv4ref v4CameraDir, MAreal cfov, MAreal sfov, uint &count);
};

struct SHamsterObject_OnHeap<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager> {
	SHamsterObject_OnHeap<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager>,hamster::SHamsterObject_InCage<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager,ECageType_End> > : SHamsterObject_OnHeap<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager> {
};

struct CHamsterObject<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager>,hamster::SHamsterObject_InCage<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager,ECageType_End> > {
};

struct CFactory<CFlareManager,EFactoryType_FlareManager,ECageType_End> : CHamsterObject<CFlareManager,hamster::EFactoryType,EFactoryType_FlareManager,IFlareManager,ECageType_End> {
};

MAreal g_CarFlareXtraBright = 2.f;
MAreal g_CarFlareXtraBig = 1.25f;

__vtbl_ptr_type CFlareManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFlareManager::~CFlareManager,
		/* .__delta2 = */ 3680
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFlareManager::Draw,
		/* .__delta2 = */ 6912
	},
	/* [3] = */ {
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

CFactory<CFlareManager,EFactoryType_FlareManager,ECageType_End> factory_FlareManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CFlareManager::~CFlareManager(int __in_chrg) {
	IFlareManager *this;
	int __in_chrg;
	int __in_chrg;
	CIFlareManager *this;
	IDrawToModelContainer *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CFlareManager::Initialise(bool bEnabled) {
	SRTModel createmodel;
	CFlareManager *pToCopy;
	CFlareManager *from;
	CFlareManager *p;
	IDrawToModelContainer *from;
	unsigned int containerId;
}

void CFlareManager::PreDraw(CAutoPtr<IViewport_Draw,int> piViewport) {
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
}

void CFlareManager::DrawFlare(FLARE_DATA &drawflare, MAv4ref v4CameraPos, MAv4ref v4CameraDir, MAreal cfov, MAreal sfov, uint &count) {
	MAm4 matFlare;
	MAv4 vecToCam;
	MAreal dtc;
	MAv4 colour;
	MAreal scale;
	MAreal bright;
	MAv4 vert1;
	MAv4 vert2;
	MAv4 vert3;
	MAv4 vert4;
	MAreal V1;
	MAreal V2;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal result;
	float fovf;
	MAv4 *this;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal dummy;
}

void CFlareManager::CreateSirenFlashFlare(MAv4ref posin, MAv4ref pos2in, MAv4ref colourin, MAv4ref colour2in, float fade, float size1, float size2, float size3, float flashbright, bool b2in1lights) {
	float sfade;
	MAv4 colour;
	MAv4 colour2;
	MAv4 *this;
	CFlareManager *this;
	FLARE_DATA flareme;
	CFlareManager *this;
	float fSizeOnScreen;
	FLARE_DATA flareme;
	MAv4 flcol;
	CFlareManager *this;
	float fSizeOnScreen;
	FLARE_DATA flareme;
	MAv4 *this;
	CFlareManager *this;
	FLARE_DATA flareme;
	CFlareManager *this;
	float fSizeOnScreen;
	FLARE_DATA flareme;
	MAv4 flcol;
	CFlareManager *this;
	float fSizeOnScreen;
	FLARE_DATA flareme;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

CFlareManager* CFlareManager::CFlareManager() {
	IFlareManager *this;
	CIFlareManager *this;
	IDrawToModelContainer *this;
	IInterface *this;
	CIFlareManager *this;
	CFlareManager *ipI;
}

void CIFlareManager::Initialise(bool b) {}

void CIFlareManager::Reset() {}

void CIFlareManager::AddFlare(MAv4ref v1, float f1, float f2, MAv4ref v2) {}

void CIFlareManager::AddDirectionalFlare(MAv4ref v1, MAv4ref v2, float f1, float f2, MAv4ref v3) {}

void CIFlareManager::PreDraw(CAutoPtr<IViewport_Draw,int> piViewport) {}

void CIFlareManager::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {}

void CIFlareManager::CreateSirenFlashFlare(MAv4ref pos, MAv4ref pos2, MAv4ref colour, MAv4ref colour2, float fade, float size1, float size2, float size3, float flashbright, bool b2in1lights) {}

void CIFlareManager::SetFlareSubstance(uint subst) {}

void CFlareManager::SetFlareSubstance(uint subst) {}

void CFlareManager::SetVert(SStripVertexPNTC &vert, MAv4 &pos, MAv4 &norm, MAreal u, MAreal v, MAv4 &colour) {
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CFlareManager::AddFlare(MAv4ref v4WorldPos, float fSizeOnScreen, float fDistTowardCamera, MAv4ref v4Colour) {
	FLARE_DATA flareme;
}

void CFlareManager::AddDirectionalFlare(MAv4ref v4WorldPos, MAv4ref v4WorldDir, float fSizeOnScreen, float fDistTowardCamera, MAv4ref v4Colour) {
	FLARE_DATA flareme;
}

void CFlareManager::Reset() {}

void CFlareManager::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	MAm4 matid;
}

void CFlareManager::Draw(CAutoPtr<IModelContainer,int> piMC) {}

creator_function_return_type hamster::CHamsterObjectCreator<CFlareManager, IFlareManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_CFlareManager.cppkBaaaa() {}
