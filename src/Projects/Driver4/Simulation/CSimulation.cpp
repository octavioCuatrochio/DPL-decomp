// STATUS: PORTED untested: 0x219d60(Initialise: PS2 does not return on random input; reviewed vs asm twice) 0x21a258(Draw: PS2 null-derefs on every trial; reviewed vs asm twice)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/CSimulation.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/CSimulation.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "ps2_libc.h"
#include <new>

// 0x219be8 CSimulation::~CSimulation
CSimulation::~CSimulation() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  _11nSimulation_g_bSimulationValid = false;
  AIManagerDelete(this->m_AIManagerAutoPtr);
  void_hamster__DeleteSingletonObjectVar_IFelonyManager_(ESingletonType_FelonyManager);
  void_hamster__DeleteSingletonObjectVar_ICopCarAIManager_(ESingletonType_CopCarAIManager);
  hamster__DeleteCageObject(ECageType_Helicopter);
  hamster__DeleteCageObject(ECageType_FelonyVirtualVehicle);
  hamster__DeleteCageObject(ECageType_PatrolVehicle);
  hamster__DeleteCageObject(ECageType_PatrolCharacter);
  hamster__DeleteCageObject(ECageType_FelonyManager);
  hamster__DeleteCageObject(ECageType_CopCarAIManager);
  hamster__DeleteCageObject(ECageType_CopCarAI);
  hamster__DeleteCageObject(ECageType_ChaseTarget);
  hamster__DeleteCageObject(ECageType_ChaseAntiTarget);
  hamster__DeleteCageObject(ECageType_ChasePursuer);
  hamster__DeleteCageObject(ECageType_ChaseCarCoordinator);
  void_hamster__DeleteSingletonObjectVar_AIPedestrianManager_(ESingletonType_AIPedestrianManager);
  void_hamster__DeleteSingletonObjectVar_AITrafficlightSingletonClass_(ESingletonType_Trafficlight_Singleton);
  void_hamster__DeleteSingletonObjectVar_CCharacterManager_(ESingletonType_CharacterManager);
  void_hamster__DeleteSingletonObjectVar_CCharacterTargetManager_(ESingletonType_CharacterTargetManager);
  void_hamster__DeleteSingletonObjectVar_IWeaponsStore_(ESingletonType_WeaponsStore);
  void_hamster__DeleteSingletonObjectVar_CParticleEffectSearchManager_(ESingletonType_ParticleEffectSearchManager);
  void_hamster__DeleteSingletonObjectVar_CTrafficLightManager_(ESingletonType_TrafficLightManager);
  void_hamster__DeleteSingletonObjectVar_Ikillkillkill_(ESingletonType_killkillkill);
  void_hamster__DeleteSingletonObjectVar_CTerrainSearch_(ESingletonType_TerrainSearch);
  void_hamster__DeleteSingletonObjectVar_StaticInstanceManager_(ESingletonType_StaticInstanceManager);
  void_hamster__DeleteSingletonObjectVar_AnimatedObjectManager_(ESingletonType_AnimatedObjectManager);
  void_hamster__DeleteSingletonObjectVar_FragmentManager_(ESingletonType_FragmentManager);
  void_hamster__DeleteSingletonObjectVar_LightingEnvironment_(ESingletonType_LightingEnvironment);
  void_hamster__DeleteSingletonObjectVar_PropManager_(ESingletonType_PropManager);
  void_hamster__DeleteSingletonObjectVar_IInputManager_detail_(ESingletonType_InputManager_Simulation);
  void_hamster__DeleteSingletonObjectVar_CWaterManager_(ESingletonType_WaterManager);
  void_hamster__DeleteSingletonObjectVar_CProjectedMeshManager_(ESingletonType_ProjectedMeshManager);
  void_hamster__DeleteSingletonObjectVar_MovingObjectManagerClass_(ESingletonType_movingObjectManager);
  if (this->m_vehicleAcquisitionAutoPtr != (VehicleAcquisitionAutoPtrClass)0x0) {
    vehicleAcquisitionDelete(this->m_vehicleAcquisitionAutoPtr);
  }
  AI__Game__release();

  return;
}

// 0x219d60 CSimulation::Initialise
void CSimulation::Initialise() {
	phReInit(g_physics_engine);
	phEnginePreCollisionCallBackSet(g_physics_engine, staticCallBackFromPhysics);
	Driver4__Class *driver4 = AI__Game__driver4Ptr();
	if (driver4 == nullptr) {
		this->m_AIAtlasPtr = nullptr;
	} else {
		this->m_AIAtlasPtr = &driver4->m_AIAtlas;
	}
	this->m_AIManagerAutoPtr = nullptr;
	this->m_vehicleAcquisitionAutoPtr = nullptr;
	// temporary AI::Cop::Class built on the stack, assigned to AI::Cop::manager, then destroyed
	alignas(16) unsigned char copStorage[sizeof(AI__Cop__Class)];
	AI__Cop__Class *copTemp = new (copStorage) AI__Cop__Class(this->m_constructionTime);
	_Q22AI3Cop_manager = *copTemp;
	copTemp->~AI__Cop__Class();
	AI__Game__initialise();
	ResidentAreaAutoPtrClass residentArea = residentAreaGetSingleton();
	residentArea->residentAreaInitialise();
	this->m_vehicleAcquisitionAutoPtr = vehicleAcquisitionNew();
	_7hamster_g_aSingletons[0x6f] = hamster__CreateObject(ESingletonType_movingObjectManager);
	_7hamster_g_aSingletons[0x58] = hamster__CreateObject(ESingletonType_PropManager);
	((PropManager *)_7hamster_g_aSingletons[0x58])->Initialise();
	_7hamster_g_aSingletons[0x5c] = hamster__CreateObject(ESingletonType_LightingEnvironment);
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Initialise();
	_7hamster_g_aSingletons[0x59] = hamster__CreateObject(ESingletonType_FragmentManager);
	((void_FragmentManager *)_7hamster_g_aSingletons[0x59])->Initialise();
	_7hamster_g_aSingletons[0x5a] = hamster__CreateObject(ESingletonType_AnimatedObjectManager);
	((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->Initialise();
	_7hamster_g_aSingletons[0x57] = hamster__CreateObject(ESingletonType_StaticInstanceManager);
	((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->Initialise();
	_7hamster_g_aSingletons[0x5b] = hamster__CreateObject(ESingletonType_TerrainSearch);
	((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->Initialise();
	_7hamster_g_aSingletons[0x6b] = hamster__CreateObject(ESingletonType_killkillkill);
	_7hamster_g_aSingletons[0x74] = hamster__CreateObject(ESingletonType_InputManager_Simulation);
	((SimulationInputManager *)_7hamster_g_aSingletons[0x74])->Initialise();
	_7hamster_g_aSingletons[0x41] = hamster__CreateObject(ESingletonType_WaterManager);
	((CWaterManager *)_7hamster_g_aSingletons[0x41])->Initialise();
	_7hamster_g_aSingletons[0x6a] = hamster__CreateObject(ESingletonType_WeaponsStore);
	((IWeaponsStore *)_7hamster_g_aSingletons[0x6a])->Initialise();
	_7hamster_g_aSingletons[0x73] = hamster__CreateObject(ESingletonType_CharacterTargetManager);
	_7hamster_g_aSingletons[0x71] = hamster__CreateObject(ESingletonType_CharacterManager);
	((CCharacterManager *)_7hamster_g_aSingletons[0x71])->Initialise();
	_7hamster_g_aSingletons[0x26] = hamster__CreateObject(ESingletonType_AIPedestrianManager);
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->initialise();
	_7hamster_g_aSingletons[0x28] = hamster__CreateObject(ESingletonType_Trafficlight_Singleton);
	hamster__CreateCageObject(ECageType_CopCarAI, 5);
	hamster__CreateCageObject(ECageType_ChaseTarget, 0x14);
	hamster__CreateCageObject(ECageType_ChaseAntiTarget, 0x14);
	hamster__CreateCageObject(ECageType_ChasePursuer, 0x14);
	hamster__CreateCageObject(ECageType_ChaseCarCoordinator, 6);
	hamster__CreateCageObject(ECageType_CopCarAIManager, 1);
	hamster__CreateCageObject(ECageType_FelonyManager, 1);
	hamster__CreateCageObject(ECageType_PatrolCharacter, 10);
	hamster__CreateCageObject(ECageType_PatrolVehicle, 5);
	hamster__CreateCageObject(ECageType_FelonyVirtualVehicle, 10);
	hamster__CreateCageObject(ECageType_Helicopter, 1);
	_7hamster_g_aSingletons[0x2a] = hamster__CreateObject(ESingletonType_CopCarAIManager);
	_7hamster_g_aSingletons[0x2b] = hamster__CreateObject(ESingletonType_FelonyManager);
	_7hamster_g_aSingletons[0x79] = hamster__CreateObject(ESingletonType_TrafficLightManager);
	((CTrafficLightManager *)_7hamster_g_aSingletons[0x79])->Initialise();
	_7hamster_g_aSingletons[0x78] = hamster__CreateObject(ESingletonType_ProjectedMeshManager);
	((CProjectedMeshManager *)_7hamster_g_aSingletons[0x78])->Initialise();
	_7hamster_g_aSingletons[0x7b] = hamster__CreateObject(ESingletonType_ParticleEffectSearchManager);
	CAutoPtr_SpoolCentre_int_ spoolCentre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	MAv2 centre = spoolCentre.m_pPointer->GetSpoolCentre();
	((LitterManager *)_7hamster_g_aSingletons[0x6d])->Initialise(centre);
	bool valid = true;
	if (this->m_AIAtlasPtr != nullptr) {
		int hamsterRandomSeed = ps2_rand();
		this->m_AIManagerAutoPtr = AIManagerNew(hamsterRandomSeed, *this->m_AIAtlasPtr, 0x20, 0x20, 4, 2, 5, 4, 4, 4, 5,
		                                        vu0_from_bits(0x43480000u), vu0_from_bits(0x43520000u),
		                                        vu0_from_bits(0x42680000u), vu0_from_bits(0x429c0000u));
	}
	_11nSimulation_g_bSimulationValid = valid;
}

// 0x21a090 CSimulation::Step
void CSimulation::Step(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked) {
	if (g_SimulationPaused) {
		return;
	}
	((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame += 1;
	((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->Step();
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->step();
	((IWeaponsStore *)_7hamster_g_aSingletons[0x6a])->Step();
	reinterpret_cast<InputManager *>(&((SimulationInputManager *)_7hamster_g_aSingletons[0x74])->m_manager.m_buffer)->Step();
	((SpoolManager *)_7hamster_g_aSingletons[0x4b])->ResidentAreaStep();
	((PropManager *)_7hamster_g_aSingletons[0x58])->Step();
	((void_FragmentManager *)_7hamster_g_aSingletons[0x59])->Step();
	((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->Step();
	((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->Step();
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Step();
	((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->Step();
	((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Step(true);
	((IFelonyManager *)_7hamster_g_aSingletons[0x2b])->Step(*this->m_AIAtlasPtr);
	((ICopCarAIManager *)_7hamster_g_aSingletons[0x2a])->Step();
	((Id3phys *)_7hamster_g_aSingletons[0x22])->update(0);
	((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->PostPhysicsStep();
	((CCharacterManager *)_7hamster_g_aSingletons[0x71])->Step();
	((CWaterManager *)_7hamster_g_aSingletons[0x41])->Step();
	((CParticleEffectSearchManager *)_7hamster_g_aSingletons[0x7b])->Step();
	((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->Step();
	this->m_AIManagerAutoPtr->step(vehicleSpecificationAutoPtrVectorDriving, vehicleSpecificationAutoPtrVectorParked, *this->m_AIAtlasPtr);
	((AITrafficlightSingletonClass *)_7hamster_g_aSingletons[0x28])->step();
	((CTrafficLightManager *)_7hamster_g_aSingletons[0x79])->Step();
	AI__Game__step();
	unsigned int characterManagerDrawStepCounter = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->m_characterManagerStepCounter;
	ECCMEra era = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->GetEra();
	_Q22AI3Cop_manager.step(characterManagerDrawStepCounter, era == ECCMEra_Now);
	CAutoPtr_SpoolCentre_int_ spoolCentre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	MAv2 centre = spoolCentre.m_pPointer->GetSpoolCentre();
	((LitterManager *)_7hamster_g_aSingletons[0x6d])->Step(centre);
}

// 0x21a258 CSimulation::Draw
void CSimulation::Draw(struct MAm4 &m4CameraMatrix, struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	CAutoPtr_IViewport_int_ viewportPtr;
	viewportPtr.m_pPointer = (decltype(viewportPtr.m_pPointer))piViewport.m_pPointer;
	((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->Draw(m4CameraMatrix, piViewport);
	((PropManager *)_7hamster_g_aSingletons[0x58])->Draw(m4CameraMatrix, piViewport);
	((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->Draw(piViewport);
	((CCharacterManager *)_7hamster_g_aSingletons[0x71])->Draw(piViewport);
	((void_FragmentManager *)_7hamster_g_aSingletons[0x59])->Draw(m4CameraMatrix, piViewport);
	((CWaterManager *)_7hamster_g_aSingletons[0x41])->Draw(m4CameraMatrix, viewportPtr);
	((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->Draw(m4CameraMatrix, viewportPtr);
	((CTrafficLightManager *)_7hamster_g_aSingletons[0x79])->Draw(piViewport);
	this->m_AIManagerAutoPtr->draw(piViewport);
	IDebugFontManager *debugFontManager = (IDebugFontManager *)_7hamster_g_aSingletons[10];
	AI__Game__draw(piViewport, *debugFontManager);
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->draw(piViewport, *debugFontManager);
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[0x2b];
	if (felony->GetNumChaseHelicopters((AIFelonySystemPatrolCarTypeEnum)0) != 0) {
		CAutoPtr_AIHelicopterClass_int_ helicopter = felony->GetChaseHelicopter(0, (AIFelonySystemPatrolCarTypeEnum)0);
		helicopter.m_pPointer->Draw(piViewport);
	}
	((LitterManager *)_7hamster_g_aSingletons[0x6d])->Draw(piViewport, m4CameraMatrix);
}

// 0x3b1820 CSimulation::AIManagerMaximisePopulationOfVehicles
void CSimulation::AIManagerMaximisePopulationOfVehicles(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked) {
	auto *vehicleSpecificationAutoPtrVectorDriving__p = &vehicleSpecificationAutoPtrVectorDriving;
	auto *vehicleSpecificationAutoPtrVectorParked__p = &vehicleSpecificationAutoPtrVectorParked;
  if (this->m_AIManagerAutoPtr != (AIManagerClass *)0x0) {
    ((AIManagerClass *)(this->m_AIManagerAutoPtr))->AIManagerClass::maximisePopulationOfAIVehicles(*(vehicleSpecificationAutoPtrVectorDriving__p), *(vehicleSpecificationAutoPtrVectorParked__p));
  }
  return;
}

// 0x3b1848 CSimulation::constructionTime
struct time &CSimulation::constructionTime() {
  return this->m_constructionTime;
}

