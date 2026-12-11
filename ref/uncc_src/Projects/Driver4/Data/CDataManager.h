// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_CDATAMANAGER_H
#define PROJECTS_DRIVER4_DATA_CDATAMANAGER_H

struct IChunkBuffer : IInterface {
	IChunkBuffer& operator=();
	IChunkBuffer();
	IChunkBuffer();
	/* vtable[1] */ virtual IChunkBuffer(IChunkBuffer*, int, void);
	/* vtable[2] */ virtual IChunkBuffer* Initialise();
	/* vtable[3] */ virtual void RegisterData();
	/* vtable[4] */ virtual void RegisterData();
	/* vtable[5] */ virtual void UnregisterData();
	/* vtable[6] */ virtual void Activate();
	/* vtable[7] */ virtual void Deactivate();
	/* vtable[8] */ virtual void* GetDataBuffer();
	/* vtable[9] */ virtual bool AreYouDoneYet();
	/* vtable[10] */ virtual bool IsInUse();
	/* vtable[11] */ virtual bool IsIdle();
	/* vtable[12] */ virtual bool IsUnregistering();
};

struct IDataManager : IInterface {
	IDataManager& operator=();
	IDataManager();
	IDataManager();
	/* vtable[1] */ virtual IDataManager(IDataManager*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Load();
	/* vtable[4] */ virtual void Unload();
	/* vtable[5] */ virtual bool AreYouDoneYet();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CDataManager::SLifeEventData,fuz::fixed_list_node_pointers> *data;
};

struct CAutoPtr<IChunkDataManager,int> {
	IChunkDataManager *m_pPointer;
	
	CAutoPtr<IChunkDataManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IChunkDataManager,int>& operator=();
	IChunkDataManager* operator->();
	IChunkDataManager* operator IChunkDataManager *();
	bool operator<();
};

extern MAreal g_PlayerVehicleBulletScaler;
extern bool VehicleDayNightCycleStubs::g_bNightLightsOn;
extern bool VehicleDayNightCycleStubs::g_bLitInstancesRequired;
extern bool VehicleDayNightCycleStubs::g_bShadowsRequired;
extern bool VehicleDayNightCycleStubs::g_bBlobShadowsRequired;
extern bool VehicleDayNightCycleStubs::g_bHeadlightFlaresRequired;
extern bool VehicleDayNightCycleStubs::g_bHeadlightBeamsRequired;
extern bool VehicleDayNightCycleStubs::g_bLampBlursRequired;
extern float VehicleDayNightCycleStubs::g_dimLights;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CDataManager virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFileChunker CChunkFile::m_cFileChunker;
extern CSingleton<CDataManager,ESingletonType_DataManager,ECageType_End> singleton_dataManager;
extern PHengine *g_physics_engine;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void CDataManager::~CDataManager(int __in_chrg);
tVehicleModelUID nVehicleGameSpoolingStubs::GameNominateVehicleToPush(tVehicleModelUID *pLoadedList, uint loadednum, tVehicleModelUID notthisone);
void nVehicleWeaponStubs::FireTankGun(MAv4ref point, MAv4ref direction, PHobject *pObj);
tVehicleModelUID FindBestSwapMatchBySize(tVehicleModelUID matchme);
uint FindMatchingTint(tVehicleModelUID typein, uint tintin, tVehicleModelUID typeout);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
MAreal GetPlayerVehicleBulletImmunity();
eVehicleType nVSpecTemporaryHacks::GetVehicleType(CAutoPtr<const IVehicleSpecification,int> piSpec);
void GetVehicleNameFromID(tVehicleModelUID muid, char *buffer, size_t buffer_size);
tVehicleModelUID GetVehicleIDFromPartialNameInsensitive(char *in);
bool nVehicleGameSpoolingStubs::GameHasNoInstancesRemaining(tVehicleModelUID t);
bool nVehicleGameSpoolingStubs::AnyRareVehicleIsLoadedAsPreferred();
void nVehicleGameSpoolingStubs::SignalReadyForPreferredLoad();
tVehicleModelUID nVehicleGameSpoolingStubs::Game_NominateReleaseEntryID_Vehicle(uint16_t type, ESpoolPriority pri, bool immediate);
void nVehicleGameSpoolingStubs::Game_CancelNominatedRelease_Vehicle();
bool nVehicleGameSpoolingStubs::Game_EmergencyGetRidOfVehicle(CAutoPtr<IVehicle,int> piVehicle);
void nVehicleGameSpoolingStubs::Game_EmergencyGetRidOfVehicle(uint16_t type);
void nVehicleRumbleStubs::BumpySurfaceRumble(MAreal bumpiness);
void VehicleDayNightCycleStubs::SetNightLightsDefaultOn(bool b);
bool VehicleDayNightCycleStubs::NightLightsDefaultOn();
void VehicleDayNightCycleStubs::SetLitInstancesRequired(bool b);
bool VehicleDayNightCycleStubs::LitInstancesRequired();
void VehicleDayNightCycleStubs::SetShadowsRequired(bool b);
bool VehicleDayNightCycleStubs::ShadowsRequired();
void VehicleDayNightCycleStubs::SetBlobShadowsRequired(bool b);
bool VehicleDayNightCycleStubs::BlobShadowsRequired();
void VehicleDayNightCycleStubs::SetHeadlightFlaresRequired(bool b);
bool VehicleDayNightCycleStubs::HeadlightFlaresRequired();
void VehicleDayNightCycleStubs::SetHeadlightBeamsRequired(bool b);
bool VehicleDayNightCycleStubs::HeadlightBeamsRequired();
void VehicleDayNightCycleStubs::SetLampBlursRequired(bool b);
bool VehicleDayNightCycleStubs::LampBlursRequired();
void VehicleDayNightCycleStubs::SetDimLightsValue(MAreal value);
float VehicleDayNightCycleStubs::DimLightValue();
void VehicleDayNightCycleStubs::Reset();
bool VehicleDayNightCycleStubs::TimeIsDay();
bool VehicleDayNightCycleStubs::TimeIsDusk();
bool VehicleDayNightCycleStubs::TimeIsNight();
bool VehicleDayNightCycleStubs::TimeIsDawn();
MAm4 Game_GetCameraMatrix();
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
void void hamster::DeleteSingletonObjectVar<CGameSoundManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGameOverlayManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IDriveTypeLookup>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<Id3phys>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<LitterManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CSkyManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CParticleEffectManager>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CDataManager, IDataManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Data_CDataManager.cpp8Kaaaa();

#endif // PROJECTS_DRIVER4_DATA_CDATAMANAGER_H
