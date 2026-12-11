// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERRENDERING_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERRENDERING_H

// warning: multiple differing types with the same name (descriptor not equal)
enum type {
	_11DRUGBOX = 59,
	_2BOX = 85,
	_1BOMB = 89,
	_1BOMBNOW = 93,
	_2BRIEFCASE = 96,
	AR10 = 13,
	ARMOUREDCAR = 31,
	BERETTA = 14,
	BINBIGBLUE = 73,
	BULLPUP = 58,
	CHEVRON36MSTRAIGHT = 27,
	CIRCUITRACE = 32,
	CONECONED = 70,
	DESERTEAGLE = 15,
	DESTRUCTIONDERBY = 97,
	DRIVERGP = 98,
	FENCELARGEPLYWOOD4M = 74,
	GLOCK18 = 8,
	GRENADE = 21,
	GRENADELAUNCHER = 9,
	HealthPack_Now = 1,
	HEALTHPACK_Then = 92,
	HELICOPTER_NOW = 88,
	HELICOPTER_THEN = 91,
	HELICOPTERBLACK = 87,
	HELICOPTERCIV = 90,
	HITMAN = 33,
	LOANSHARK = 47,
	MACHINEGUNMUZZLEFLASH = 25,
	MAGNUM = 10,
	MainRotor = 4,
	MINIGUN = 16,
	MOTOCROSS = 34,
	MP7 = 17,
	NITROFLASH = 99,
	P90 = 18,
	PERFECTDELIVERY = 37,
	PISTOLMUZZLEFLASH = 26,
	POSITIONMARKERCONE = 79,
	POSITIONMARKERFLARE = 94,
	POSITIONMARKERSHORTFAT = 80,
	POSITIONMARKERSHORTSKINNY = 81,
	POSITIONMARKERTALLFAT = 82,
	POSITIONMARKERTALLSKINNY = 78,
	PRISONTRANSPORT = 50,
	RAMP = 83,
	REPOMAN = 39,
	REVOLVER = 11,
	ROADWORKBARRIER4M = 71,
	ROADWORKSMALLBARRIER = 72,
	ROCKET = 75,
	ROCKETLAUNCHER = 19,
	SAFEHOUSE = 40,
	SHOTGUN = 12,
	SLINKSPACKAGE2 = 95,
	SPEEDGUN = 29,
	STICKUP = 41,
	STREETRACE = 42,
	STYER = 20,
	SURVIVAL = 56,
	TailRotor = 5,
	TAXI = 43,
	Token = 6,
	TRAIN = 28,
	UZI = 7,
	UZIMUZZLEFLASH = 24,
	VEDIT = 30,
	VENDERDONUTS = 76,
	VENDERFOOD = 86
};

enum EPropLocatorType {
	EPropLocatorType_LeftHand_1 = -1350992928,
	EPropLocatorType_RightHand_1 = -1754144754
};

struct CAutoPtr<HAnimControl,int> {
	HAnimControl *m_pPointer;
	
	CAutoPtr<HAnimControl,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<HAnimControl,int>& operator=();
	HAnimControl* operator->();
	HAnimControl* operator HAnimControl *();
	bool operator<();
};

struct SBonedInstanceWrapper {
	MAm4 mtxTransforms[22];
	SLitBonedInstance bonedInstance;
};

typedef struct {
	SBonedInstanceWrapper a_BoneInstances[7];
	bool a_bDataValid[7];
} CheapRenderSpeedup;

struct CWeaponInfo {
	MAm4 m_m4Matrix;
	MAv4 m_v4Direction;
	EPropLocatorType m_PropLocator;
	EWeapons m_eWeapon;
	bool m_bFirstPerson;
};

struct CAutoPtr<CheapRenderSpeedup,int> {
	CheapRenderSpeedup *m_pPointer;
	
	CAutoPtr<CheapRenderSpeedup,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CheapRenderSpeedup,int>& operator=();
	CheapRenderSpeedup* operator->();
	CheapRenderSpeedup* operator CheapRenderSpeedup *();
	bool operator<();
};

struct CCharacterRendering {
private:
	MAv4 m_vecMuzzleLocal;
	MAv4 m_vecChestLocal;
	MAv4 m_vecRClavLocal;
	MAv4 m_vecLClavLocal;
	CWeaponInfo m_weaponInfo;
	CVSfxGunFire *m_pGunFireSfx;
	bool m_bImFiringMyWeapon;
	bool m_bBonesEvaluatedLastDraw;
	float m_fTimeOfLastFullDraw;
	float m_fTimeOfLastCheapDraw;
	float m_fScale;
public:
	ECharacterType m_eCharacterType;
	CAutoPtr<HAnimControl,int> m_piAnimControl;
	bool m_bRenderShadow;
	static bool Static_bCameraMovingFast;
	static CAutoPtr<CheapRenderSpeedup,int> Static_p_Speedup;
	
	CCharacterRendering& operator=();
	CCharacterRendering();
	CCharacterRendering();
	CCharacterRendering(CCharacterRendering*, int, void);
	void Initialise(ECharacterType eType, CAutoPtr<HAnimControl,int> piAnimCon);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &m4Matrix, ELodType eLod, int materialSubstance, MAreal alpha, MAreal stepFraction, bool bProp, type eGunType, uint32 uiPropLoc, bool bBlobShadow, bool bLook, MAm4 *pm4Look, MAm4 *pm4LookFrom, MAm4 *pm4LookAnimFrom, ECheapAnim eCheapAnim);
	void CheapDraw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &m4Matrix, int materialSubstance, MAreal alpha, MAreal stepFraction, MAm4 *pm4LookFrom, MAm4 *pm4LookAnimFrom, ECheapAnim eCheapAnim, bool bShouldBeHigh);
	void CalcCheapMatrixPalette(ECheapAnim eCheapAnim, float fT);
	void DrawGunFire(SBonedInstanceWrapper &BonedInstance, type eGunType);
	bool CalcEffectPositions(SBonedInstanceWrapper &BonedInstance, type eGunType, MAm4 &matMuzzleRef, MAm4 &matShellRef, uint32 uiPropLoc);
	void Release();
	void FireWeapon(MAm4 &m4Matrix, MAv4 &v4Direction, EPropLocatorType PropLocator, EWeapons eWeapon, type eGunType, bool bFirstPerson);
	void EnableShadowRendering();
	void DisableShadowRendering();
	bool IsBoneDataValid();
	MAv4 GetCurrentMuzzlePos();
	MAv4 GetCurrentChestPos();
	MAv4 GetCurrentRClavPos();
	MAv4 GetCurrentLClavPos();
	static void Static_VeryCheapDraw(/* parameters unknown */);
	static void Static_CameraMovingFast(/* parameters unknown */);
	static void Static_RegisterSpeedupStruct(/* parameters unknown */);
};

enum ECheapAnim {
	ECheapAnim_None = -1,
	ECheapAnim_Idle = 0,
	ECheapAnim_Walk = 1,
	ECheapAnim_Run = 2,
	ECheapAnim_Car = 3,
	ECheapAnim_Bike_Sports = 4,
	ECheapAnim_Bike_MCross = 5,
	ECheapAnim_Bike_Chopper = 6,
	ECheapAnim_Num = 7
};

extern bool CCharacterRendering::Static_bCameraMovingFast;
extern bool CCharRend_bDoCheapRender;
extern bool CCharRend_VeryCheapOK;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CAutoPtr<CheapRenderSpeedup,int> CCharacterRendering::Static_p_Speedup;
extern MAm4 g_aa_matCheapBones[7][22];
extern float g_a_fCheapBoneValidTime[7];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment);
void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment);
void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment);
void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment);
void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container);
SBonedInstanceWrapper* SBonedInstanceWrapper::SBonedInstanceWrapper();
void CCharacterRendering::~CCharacterRendering(int __in_chrg);
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterRendering.cppUzaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERRENDERING_H
