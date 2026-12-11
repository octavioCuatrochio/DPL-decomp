// STATUS: NOT STARTED

#include "CGameOverlayManager.h"

struct SHamsterObject_OnHeap<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager> {
	SHamsterObject_OnHeap<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager>,hamster::SHamsterObject_InCage<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager,ECageType_End> > : SHamsterObject_OnHeap<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager> {
};

struct CHamsterObject<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager>,hamster::SHamsterObject_InCage<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager,ECageType_End> > {
};

struct CSingleton<CGameOverlayManager,ESingletonType_GameOverlayManager,ECageType_End> : CHamsterObject<CGameOverlayManager,hamster::ESingletonType,ESingletonType_GameOverlayManager,CGameOverlayManager,ECageType_End> {
};

__vtbl_ptr_type CGameOverlayManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameOverlayManager::~CGameOverlayManager,
		/* .__delta2 = */ 8784
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameOverlayManager::Draw,
		/* .__delta2 = */ 6920
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CGameOverlayManager,ESingletonType_GameOverlayManager,ECageType_End> singleton_GameOverlayManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

void CGameOverlayManager::Activate() {
	SGameOverlaySpec *pOvl;
	CGameOverlayManager *pToCopy;
	CGameOverlayManager *from;
	CGameOverlayManager *p;
	IDrawToViewport *from;
	creator_function_return_type p;
}

void CGameOverlayManager::Deactivate() {
	SHamsterDelete d;
	CGameOverlayManager *pToCopy;
	CGameOverlayManager *from;
	CGameOverlayManager *p;
	IDrawToViewport *from;
}

void CGameOverlayManager::Draw(CAutoPtr<IViewport,int> piViewport) {
	int side;
	float alpha;
}

void CGameOverlayManager::DrawCrosshair(CAutoPtr<IViewport,int> piViewport, STargetInfo &target, MAv4 *colour, bool hardcoded) {
	bool bCameraHasCrosshair;
	SGameOverlaySpec *pOvl;
	MAm4 camera;
	MAv4 pos;
	float x;
	float y;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	float result;
	int128_t vec1;
}

void CGameOverlayManager::DrawHitGraphic(CAutoPtr<IViewport,int> piViewport, int side, float fAlpha) {
	SSpriteInstance si;
	Sprite spr;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
	unsigned int id;
	unsigned int id;
	unsigned int id;
	unsigned int id;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

bool CGameOverlayManager::OverlaysEnabled() {}

void CGameOverlayManager::EnableCrosshair(bool on) {}

CAutoPtr<IGameOverlay,int> CGameOverlayManager::GetOverlay() {}

CAutoPtr<IOverheadMap,int> CGameOverlayManager::GetOverheadMap() {}

void CGameOverlayManager::EnablePauseMapInput(bool bOn) {}

CGameOverlayManager* CGameOverlayManager::CGameOverlayManager() {
	IDrawToViewport *this;
	IInterface *this;
}

void CGameOverlayManager::~CGameOverlayManager(int __in_chrg) {
	IDrawToViewport *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CGameOverlayManager::Initialise() {
	char hudname[128];
}

void CGameOverlayManager::Release() {}

void CGameOverlayManager::Reset() {}

void CGameOverlayManager::Step() {}

void CGameOverlayManager::EnableOverlays(bool on) {}

void CGameOverlayManager::CreateOverheadMap() {
	creator_function_return_type p;
}

void CGameOverlayManager::DeleteOverheadMap() {
	SHamsterDelete d;
}

void CGameOverlayManager::EnableOverheadMap(bool on) {}

bool CGameOverlayManager::OverheadMapEnabled() {}

void CGameOverlayManager::AddOverheadMapItem(SMapItem &item) {}

void CGameOverlayManager::RegisterHit(EHitSide side) {}

void CGameOverlayManager::DrawGraphic(CAutoPtr<IViewport,int> piViewport, float x, float y, SGameOverlaySpec &spec, MAv4 *colour) {
	SSpriteInstance si;
	Sprite spr;
}

void CGameOverlayManager::UpdateFullscreenMap() {}

void CGameOverlayManager::EnableFullscreenMap() {}

void CGameOverlayManager::DisableFullscreenMap() {}

void void hamster::SHamsterDelete::operator()<CGameOverlay>(CGameOverlay *pPointer) {
	ECageType eCage;
	CGameOverlay *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGameOverlayManager, CGameOverlayManager>::Create() {}

void void hamster::SHamsterDelete::operator()<COverheadMap>(COverheadMap *pPointer) {
	ECageType eCage;
	COverheadMap *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Overlays_CGameOverlayManager.cpp1Caaaa() {}
