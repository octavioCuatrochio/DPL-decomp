// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Source/CGameRepository.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Source/CGameRepository.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x28a0c0 CGameRepository::~CGameRepository
CGameRepository::~CGameRepository() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  void *this_00;

  void_hamster__DeleteSingletonObjectVar_CLifeEnvironment_(ESingletonType_LifeEnvironment);
  this_00 = _7hamster_g_aSingletons[0x4c];
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Vehicles, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(0x0)});
  void_hamster__DeleteSingletonObjectVar_IVehicleManager_(ESingletonType_VehicleManager);
  void_hamster__DeleteSingletonObjectVar_IDataManager_(ESingletonType_DataManager);
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Audio, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(0x0)});
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Localisation, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(0x0)});
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_CharacterSkins, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(0x0)});
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_CharacterAnimations, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(0x0)});
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Missions, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(0x0)});
  void_hamster__DeleteSingletonObjectVar_SpoolableResourceManager_(ESingletonType_SpoolableResourceManager);
  void_hamster__DeleteSingletonObjectVar_CGameTime_(ESingletonType_Time);
  void_hamster__DeleteSingletonObjectVar_IRuntimeModelManager_(ESingletonType_RuntimeModelManager);
  void_hamster__DeleteSingletonObjectVar_AttractorManager_(ESingletonType_AttractorManager);
  void_hamster__DeleteSingletonObjectVar_CLifeEventDataManager_(ESingletonType_LifeEventDataManager);
  void_hamster__DeleteSingletonObjectVar_IChunkDataCoordinator_(ESingletonType_SpoolableTextDataCoordinator);
  void_hamster__DeleteSingletonObjectVar_IChunkDataCoordinator_(ESingletonType_SpoolableAudioDataCoordinator);
  void_hamster__DeleteSingletonObjectVar_CCharacterCategoryManager_(ESingletonType_CharacterCategoryManager);
  void_hamster__DeleteSingletonObjectVar_HAnimSystem_(ESingletonType_HAnimSystem);

  return;
}

// 0x28a1e8 CGameRepository::Initialise
struct CAutoPtr_IGameRepository_int_ CGameRepository::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct CGameRepository *pToCopy;
	// struct CGameRepository *from;
	// struct CGameRepository *p;
	// struct IGameRepository *from;
  int iVar1;
  void *this_00;
  void *pvVar2;
  CLifeEnvironment *this_01;
  char *moodFilename;
  CLifeProgression *this_02;
  CAutoPtr_IChunkDataCoordinator_int_ coordinator;
  
  ((CBuildInfo *)(&g_buildInfo))->CBuildInfo::ClearBuildInfoData();
  pvVar2 = _7hamster_g_aSingletons[0x4e];
  _7hamster_g_aSingletons[0x1a] = hamster__CreateObject(ESingletonType_HAnimSystem);
  ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->HAnimSystem::Initialise();
  _7hamster_g_aSingletons[0x72] = hamster__CreateObject(ESingletonType_CharacterCategoryManager);
  _7hamster_g_aSingletons[0x47] = hamster__CreateObject(ESingletonType_SpoolableAudioDataCoordinator)
  ;
  _7hamster_g_aSingletons[0x48] = hamster__CreateObject(ESingletonType_SpoolableTextDataCoordinator);
  _7hamster_g_aSingletons[0xa9] = hamster__CreateObject(ESingletonType_LifeEventDataManager);
  _7hamster_g_aSingletons[0x30] = hamster__CreateObject(ESingletonType_AttractorManager);
  ((AttractorManager *)(_7hamster_g_aSingletons[0x30]))->AttractorManager::Initialise();
  _7hamster_g_aSingletons[6] = hamster__CreateObject(ESingletonType_RuntimeModelManager);
  _7hamster_g_aSingletons[0x25] = hamster__CreateObject(ESingletonType_Time);
  ((CGameTime *)(_7hamster_g_aSingletons[0x25]))->CGameTime::Reset();
  _7hamster_g_aSingletons[0x4c] = hamster__CreateObject(ESingletonType_SpoolableResourceManager);
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::Initialise();
  this_00 = _7hamster_g_aSingletons[0x4c];
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_CharacterAnimations, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(_7hamster_g_aSingletons[0x18])});
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_CharacterSkins, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(_7hamster_g_aSingletons[0x72])});
  coordinator.m_pPointer = ((IChunkDataCoordinator *)((CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9])));
  if (_7hamster_g_aSingletons[0xa9] == 0) {
    coordinator.m_pPointer = (IChunkDataCoordinator *)0x0;
  }
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Missions, coordinator)
  ;
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Audio, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(_7hamster_g_aSingletons[0x47])});
  ((SpoolableResourceManager *)(this_00))->SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType_Localisation, CAutoPtr_IChunkDataCoordinator_int_{(decltype(CAutoPtr_IChunkDataCoordinator_int_::m_pPointer))(_7hamster_g_aSingletons[0x48])});
  _7hamster_g_aSingletons[0xb6] = hamster__CreateObject(ESingletonType_LifeSystemSpoolCentre);
  ((CLifeSystemSpoolCentre *)(_7hamster_g_aSingletons[0xb6]))->CLifeSystemSpoolCentre::Initialise();
  _7hamster_g_aSingletons[0x31] = hamster__CreateObject(ESingletonType_DataManager);
  ((CDataManager *)(_7hamster_g_aSingletons[0x31]))->Initialise();
  this_01 = (CLifeEnvironment *)(hamster__CreateObject(ESingletonType_LifeEnvironment));
  iVar1 = *(int *)pvVar2;
  _7hamster_g_aSingletons[0xaf] = this_01;
  moodFilename = (char *)((CInitialisationData *)(pvVar2))->GetMood();
  ((CLifeEnvironment *)(this_01))->CLifeEnvironment::Initialise(moodFilename);
  CLifeProgression &__rv932748 = (GetLifeProgression());
  this_02 = &__rv932748;
  ((CLifeProgression *)(this_02))->CLifeProgression::Initialise();
  return CAutoPtr_IGameRepository_int_{(decltype(CAutoPtr_IGameRepository_int_::m_pPointer))((IGameRepository *)this)};
}

