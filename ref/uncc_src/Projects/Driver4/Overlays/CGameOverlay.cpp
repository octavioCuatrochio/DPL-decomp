// STATUS: NOT STARTED

#include "CGameOverlay.h"

struct SHamsterObject_OnHeap<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay> {
	SHamsterObject_OnHeap<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay>,hamster::SHamsterObject_InCage<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay,ECageType_End> > : SHamsterObject_OnHeap<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay> {
};

struct CHamsterObject<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay>,hamster::SHamsterObject_InCage<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay,ECageType_End> > {
};

struct CFactory<CGameOverlay,EFactoryType_GameOverlay,ECageType_End> : CHamsterObject<CGameOverlay,hamster::EFactoryType,EFactoryType_GameOverlay,CGameOverlay,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CGameOverlay,EFactoryType_GameOverlay,ECageType_End> factory_GameOverlay;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CGameOverlay::Initialise(COverlays *pcOverlays) {
	int saveicons[2];
	int health[6];
	int ammo[5];
	int clip[5];
	int guns[8];
	int nitro[6];
	int lamps[5];
	int odom[5];
	int timer1[5];
	int timer2[5];
	int timer3[5];
	int pager[1];
	int bar1[2];
	int bar2[2];
	int bar3[2];
	int felony[4];
	int health[6];
	int ammo[5];
	int clip[5];
	int guns[8];
	int nitro1[6];
	int nitro2[10];
	int speed1[5];
	int speed2[14];
	int lamps[5];
	int odom[5];
	int timer1[5];
	int timer2[5];
	int timer3[5];
	int pager[1];
	int bar1[2];
	int bar2[2];
	int bar3[2];
	int felony[4];
}

void CGameOverlay::Release() {}

void CGameOverlay::Reset() {}

void CGameOverlay::Step() {
	int iMins;
	int iSecs;
	int iMils;
}

void CGameOverlay::UpdateDraw(CAutoPtr<IViewport_Draw,int> piViewport, bool bPaused) {
	MAreal x;
	MAreal x;
	MAreal x;
}

void CGameOverlay::SetPlayerData(CAutoPtr<IPlayer,int> piPlayer) {
	CAutoPtr<CCharacter,int> piChar;
	SMapItem camera;
	SMapItem player;
	CAutoPtr<IVehicle,int> piVehi;
	EWeapons eType;
	float fAmmo;
	float health;
	bool bNitro;
	float fNitro;
	float fSpeed;
	float fZoom;
	sQueryNitroState msg;
	sCustomCar *pData;
	MAreal result;
	float t;
	GameCamera *pCam;
	MAm4 cammat;
	CNumberSlew *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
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

CGameOverlay* CGameOverlay::CGameOverlay() {
	CAutoPtr<IOverheadMap,int> *this;
}

void CGameOverlay::~CGameOverlay(int __in_chrg) {}

void CGameOverlay::ResetSpeedo() {}

void CGameOverlay::SetFelonyInfo(float fVehicleFelony, float fCharacterFelony, float fSuspicion, bool bReleventFelonyIsVehicles) {}

bool CGameOverlay::IsOverlayGroupEnabled(EOverlayGroup eWhichGroup) {}

void CGameOverlay::EnableOverlayGroup(EOverlayGroup eWhichGroup) {}

void CGameOverlay::DisableOverlayGroup(EOverlayGroup eWhichGroup) {}

bool CGameOverlay::IsOverlayElementEnabled(EOverlayID eWhichOverlay) {
	SGameOverlaySpec *pSpec;
}

void CGameOverlay::EnableOverlayElement(EOverlayID eWhichOverlay) {
	SGameOverlaySpec *pOvl;
}

void CGameOverlay::DisableOverlayElement(EOverlayID eWhichOverlay) {
	SGameOverlaySpec *pOvl;
}

void CGameOverlay::AssignValuesToOverlayElement(EOverlayID eWhichOverlay, int32 iVal1, int32 iVal2, int32 iVal3, int32 iVal4) {
	SGameOverlayText *pOvl;
}

int32 CGameOverlay::GetValueFromOverlayElement(EOverlayID eWhichOverlay) {
	SGameOverlayText *pOvl;
}

void CGameOverlay::GetValuesFromOverlayElement(EOverlayID eWhichOverlay, int32 &iVal1, int32 &iVal2, int32 &iVal3, int32 &iVal4) {
	SGameOverlayText *pOvl;
}

void CGameOverlay::AssignStringToOverlayElement(EOverlayID eWhichOverlay, UTF16 *pString) {
	SGameOverlayText *pOvl;
}

void CGameOverlay::ActivateAutoUpdateOverlay(EOverlayID eWhichOverlay, CAutoPtr<ILifeActor,int> piActor, CAutoPtr<ILifeActor,int> piActor2) {}

void CGameOverlay::DeActivateAutoUpdateOverlay(EOverlayID eWhichOverlay) {}

bool CGameOverlay::IsAutoUpdateOverlay(EOverlayID eWhichOverlay) {}

void CGameOverlay::SetRaceLampState(int state) {}

void CGameOverlay::DrawRaceLamps(CAutoPtr<IViewport_Draw,int> piViewport) {}

void CGameOverlay::SetOverlayScale(EOverlayID eWhichOverlay, float x, float y) {
	SGameOverlaySpec *pSpec;
}

void CGameOverlay::SetOverlayColour(EOverlayID eWhichOverlay, MAv4ref colour) {
	SGameOverlaySpec *pSpec;
}

MAv4 CGameOverlay::GetOverlayColour(EOverlayID eWhichOverlay) {
	SGameOverlaySpec *pSpec;
	uint128_t t1;
	uint128_t t2;
}

void CGameOverlay::ActivateSpeedoFlash() {}

void CGameOverlay::DeactivateSpeedoFlash() {}

void CGameOverlay::ActivateMinimapFlash() {}

void CGameOverlay::DeactivateMinimapFlash() {}

void CGameOverlay::ActivatePager() {}

void CGameOverlay::DeactivatePager() {}

void CGameOverlay::ActivateDiscIcon() {}

void CGameOverlay::DeactivateDiscIcon() {}

void CGameOverlay::ActivateAutoSaveIcon(bool bErrorIcon) {}

void CGameOverlay::DeactivateAutoSaveIcon() {}

creator_function_return_type hamster::CHamsterObjectCreator<CGameOverlay, CGameOverlay>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Overlays_CGameOverlay.cpp0Gaaaa() {}
