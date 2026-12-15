// STATUS: AUTO autoport r8
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester: CCagedObjectCreator<AICopCarAIManagerClass,ICopCarAIManager,11>::Create 0x38fc00 = AllocateCageSlot + placement-new of AICopCarAIManagerClass; PS2 raw slot bytes (PS2 vptr/layout, mocked ctor) vs PC-constructed object differ in the raw-bytes object (vptr and 8-byte pointers); all other creators pass/untested
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CCagedObjectCreator.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CCagedObjectCreator.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38f810 hamster::CCagedObjectCreator<AICopCarAIClass, AICopCarAIClass, 13>::Create
creator_function_return_type hamster__CCagedObjectCreator_AICopCarAIClass__AICopCarAIClass__13___Create() {
  AICopCarAIClass *pAVar1;
  
  pAVar1 = (AICopCarAIClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_CopCarAI));
  pAVar1 = new ((void *)(pAVar1)) AICopCarAIClass();
  return pAVar1;
}

// 0x38fc00 hamster::CCagedObjectCreator<AICopCarAIManagerClass, ICopCarAIManager, 11>::Create
creator_function_return_type hamster__CCagedObjectCreator_AICopCarAIManagerClass__ICopCarAIManager__11___Create() {
  AICopCarAIManagerClass *pAVar1;
  
  pAVar1 = (AICopCarAIManagerClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_CopCarAIManager));
  pAVar1 = new ((void *)(pAVar1)) AICopCarAIManagerClass();
  return pAVar1;
}

// 0x390060 hamster::CCagedObjectCreator<AIChaseTargetClass, AIChaseTargetClass, 15>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIChaseTargetClass__AIChaseTargetClass__15___Create() {
	// PS2: no constructor call, only these stores
	AIChaseTargetClass *object = (AIChaseTargetClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_ChaseTarget));
	object->eTargetType = (TargetTypeEnum)3;
	object->m_rAttractionStrength = BITCAST(float, 0x42700000);
	object->m_piTargetCharacter.m_pPointer = nullptr;
	object->m_piTargetMovingObject.m_pPointer = nullptr;
	object->m_ui8BehaviourFlags = 0;
	return object;
}

// 0x3900a0 hamster::CCagedObjectCreator<AIChasePursuerClass, AIChasePursuerClass, 17>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIChasePursuerClass__AIChasePursuerClass__17___Create() {
	AIChasePursuerClass *pursuer = static_cast<AIChasePursuerClass *>(hamster__cage_detail__AllocateCageSlot(ECageType_ChasePursuer));
	pursuer->ePursuerType = E_PURSUERTYPE_UNINITIALISED;
	pursuer->eChaseCarType = E_CHASECARTYPE_MISSION;
	pursuer->m_ePursuerStatus = E_PURSUESTATUS_UNINITIALISED;
	pursuer->m_bCanChase = true;
	pursuer->m_ui8StepsSinceDevirtualisationCountdown = 0x78;
	pursuer->m_rDesiredChaseSpeed = 60.0f;
	pursuer->m_rHOGMultiplier = 1.0f;
	pursuer->m_piPursuerCharacter.m_pPointer = nullptr;
	pursuer->m_piPursuerVirtualVehicle.m_pPointer = nullptr;
	pursuer->m_piPursuerHelicopter.m_pPointer = nullptr;
	pursuer->m_bAtTarget = false;
	pursuer->m_bDriveAsCiv = false;
	pursuer->m_pCivilianCarPtr = nullptr;
	pursuer->m_rDesiredChaseDistance = 0.0f;
	pursuer->m_ui8PermittedRoadTypeFlags = 0;
	pursuer->m_rAccelerationMultiplier = 1.0f;
	pursuer->m_rTractionMultiplier = 1.0f;
	pursuer->m_eCheatSettings = eNone;
	return pursuer;
}

// 0x390130 hamster::CCagedObjectCreator<AIChaseAntiTargetClass, AIChaseAntiTargetClass, 16>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIChaseAntiTargetClass__AIChaseAntiTargetClass__16___Create() {
	// PS2: no constructor call, only these stores
	AIChaseAntiTargetClass *object = (AIChaseAntiTargetClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_ChaseAntiTarget));
	object->m_piAntiTargetCharacter.m_pPointer = nullptr;
	object->eAntiTargetType = (AntiTargetTypeEnum)3;
	object->m_piAntiTargetMovingObject.m_pPointer = nullptr;
	return object;
}

// 0x390578 hamster::CCagedObjectCreator<AICopCarCoordinatorClass, AICopCarCoordinatorClass, 14>::Create
creator_function_return_type hamster__CCagedObjectCreator_AICopCarCoordinatorClass__AICopCarCoordinatorClass__14___Create() {
  AICopCarCoordinatorClass *pAVar1;
  
  pAVar1 = (AICopCarCoordinatorClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_ChaseCarCoordinator));
  pAVar1 = new ((void *)(pAVar1)) AICopCarCoordinatorClass();
  return pAVar1;
}

// 0x395128 hamster::CCagedObjectCreator<AIFelonySystemFelonyManagerClass, IFelonyManager, 12>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIFelonySystemFelonyManagerClass__IFelonyManager__12___Create() {
  AIFelonySystemFelonyManagerClass *pAVar1;
  
  pAVar1 = (AIFelonySystemFelonyManagerClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_FelonyManager));
  pAVar1 = new ((void *)(pAVar1)) AIFelonySystemFelonyManagerClass();
  return pAVar1;
}

// 0x395c40 hamster::CCagedObjectCreator<CVirtualVehicle, CVirtualVehicle, 18>::Create
creator_function_return_type hamster__CCagedObjectCreator_CVirtualVehicle__CVirtualVehicle__18___Create() {
  CVirtualVehicle *pCVar1;
  
  pCVar1 = (CVirtualVehicle *)(hamster__cage_detail__AllocateCageSlot(ECageType_FelonyVirtualVehicle));
  pCVar1 = new ((void *)(pCVar1)) CVirtualVehicle();
  return pCVar1;
}

// 0x395eb8 hamster::CCagedObjectCreator<AIFelonySystemPatrolCharacterClass, AIFelonySystemPatrolCharacterClass, 20>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIFelonySystemPatrolCharacterClass__AIFelonySystemPatrolCharacterClass__20___Create() {
	AIFelonySystemPatrolCharacterClass *patrol = static_cast<AIFelonySystemPatrolCharacterClass *>(hamster__cage_detail__AllocateCageSlot(ECageType_PatrolCharacter));
	patrol->m_eStatus = E_PCS_UNITIALISED;
	patrol->m_ui16DeathTimer = 0x960;
	patrol->m_bIsStillCiv = true;
	patrol->m_theChasePurser.m_pPointer = nullptr;
	patrol->m_piPatrolVehicle.m_pPointer = nullptr;
	patrol->m_bIsEnteringVehicle = false;
	patrol->m_bIsExitingVehicle = false;
	patrol->m_bStealthModeOn = false;
	return patrol;
}

// 0x395f08 hamster::CCagedObjectCreator<AIFelonySystemPatrolVehicleClass, AIFelonySystemPatrolVehicleClass, 21>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIFelonySystemPatrolVehicleClass__AIFelonySystemPatrolVehicleClass__21___Create() {
	AIFelonySystemPatrolVehicleClass *patrol = static_cast<AIFelonySystemPatrolVehicleClass *>(hamster__cage_detail__AllocateCageSlot(ECageType_PatrolVehicle));
	patrol->m_piVehicle.m_pPointer = nullptr;
	patrol->m_bIsStillCiv = true;
	patrol->m_piVehicleDriver.m_pPointer = nullptr;
	patrol->m_piVehiclePassenger.m_pPointer = nullptr;
	patrol->m_bIsBorrowed = false;
	patrol->m_bIsSecondaryVehicleType = false;
	patrol->m_bIsWaitingForPassenger = false;
	return patrol;
}

// 0x396b10 hamster::CCagedObjectCreator<AIHelicopterClass, AIHelicopterClass, 19>::Create
creator_function_return_type hamster__CCagedObjectCreator_AIHelicopterClass__AIHelicopterClass__19___Create() {
  AIHelicopterClass *pAVar1;
  
  pAVar1 = (AIHelicopterClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_Helicopter));
  pAVar1 = new ((void *)(pAVar1)) AIHelicopterClass();
  return pAVar1;
}

// 0x396df8 hamster::CCagedObjectCreator<PedestrianClass, PedestrianClass, 10>::Create
creator_function_return_type hamster__CCagedObjectCreator_PedestrianClass__PedestrianClass__10___Create() {
  PedestrianClass *pPVar1;
  
  pPVar1 = (PedestrianClass *)(hamster__cage_detail__AllocateCageSlot(ECageType_AIPedestrianCage));
  pPVar1 = new ((void *)(pPVar1)) PedestrianClass();
  return pPVar1;
}

// 0x396fc8 hamster::CCagedObjectCreator<StraightSection, StraightSection, 8>::Create
creator_function_return_type hamster__CCagedObjectCreator_StraightSection__StraightSection__8___Create() {
	StraightSection *section = new (hamster__cage_detail__AllocateCageSlot(ECageType_StraightSegment)) StraightSection;
	section->ePavementPieceType = PavementPieceTypeNumberOf;
	AP_SET4(section->m_v4ExtremityStart.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(section->m_v4Tangent.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	section->m_rLength = 0.0f;
	section->m_rreciprocalLength = 0.0f;
	return section;
}

// 0x397418 hamster::CCagedObjectCreator<ChamferArc, ChamferArc, 7>::Create
creator_function_return_type hamster__CCagedObjectCreator_ChamferArc__ChamferArc__7___Create() {
	return ChamferArc___hamster__CreateCageSlotObject_ChamferArc_(ECageType_CurveSegment);
}

// 0x397438 hamster::CCagedObjectCreator<GenericPavementWrapper, GenericPavementWrapper, 9>::Create
creator_function_return_type hamster__CCagedObjectCreator_GenericPavementWrapper__GenericPavementWrapper__9___Create() {
	// PS2: no constructor call, only these stores
	GenericPavementWrapper *object = (GenericPavementWrapper *)(hamster__cage_detail__AllocateCageSlot(ECageType_GenericPavement));
	object->m_rLowParamaterBlockage = BITCAST(float, 0xc11e6666);
	object->m_rHighParamaterBlockage = BITCAST(float, 0x411e6666);
	object->eRoadSegmentType = (GenericPavementWrapper_WrappedType)3;
	object->m_bDirectionWith = true;
	object->pPavementSegment.m_pPointer = nullptr;
	object->pPavementLane.m_pPointer = nullptr;
	object->m_rStartParameter = 0.0f;
	return object;
}

// 0x39f080 hamster::CCagedObjectCreator<CInputMap_Pause, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_Pause__IDefineInputMap__27___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_Pause;
}

// 0x39f5c8 hamster::CCagedObjectCreator<CDependencyList, CDependencyList, 42>::Create
creator_function_return_type hamster__CCagedObjectCreator_CDependencyList__CDependencyList__42___Create() {
	CDependencyList *list = new (hamster__cage_detail__AllocateCageSlot(ECageType_DependencyList)) CDependencyList;
	// inlined TObjectList (fuz::fixed_list) constructor: empty list, all nodes free
	list->m_objects.m_allocator.m_next_free = &list->m_objects.m_allocator.m_array[0].pointers;
	list->m_objects.m_end.prev = &list->m_objects.m_end;
	list->m_objects.m_allocator.m_num_freed = 0;
	list->m_objects.m_allocator.m_size = 0;
	list->m_objects.m_end.next = &list->m_objects.m_end;
	list->m_bAwaitingCreation = false;
	return list;
}

// 0x3a0860 hamster::CCagedObjectCreator<CLifeEventList, CLifeEventList, 41>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeEventList__CLifeEventList__41___Create() {
	// PS2: no constructor call, only these stores
	CLifeEventList *object = (CLifeEventList *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeProgressionEvent));
	object->m_bRequestedSpooling = false;
	object->m_bRestartPositionSet = false;
	return object;
}

// 0x3a1430 hamster::CCagedObjectCreator<CLifeActor_Character, ILifeActor, 32>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Character__ILifeActor__32___Create() {
  CLifeActor_Character *pCVar1;
  
  pCVar1 = (CLifeActor_Character *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Large));
  pCVar1 = new ((void *)(pCVar1)) CLifeActor_Character();
  return pCVar1;
}

// 0x3a1b70 hamster::CCagedObjectCreator<CLifeActor_Vehicle, ILifeActor, 31>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Vehicle__ILifeActor__31___Create() {
  CLifeActor_Vehicle *pCVar1;
  
  pCVar1 = (CLifeActor_Vehicle *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Medium));
  pCVar1 = new ((void *)(pCVar1)) CLifeActor_Vehicle();
  return pCVar1;
}

// 0x3a1c10 hamster::CCagedObjectCreator<CLifeActor_LifeEventLoad, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_LifeEventLoad__ILifeActor__30___Create() {
  CLifeActor_LifeEventLoad *pCVar1;
  
  pCVar1 = (CLifeActor_LifeEventLoad *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small));
  pCVar1 = new ((void *)(pCVar1)) CLifeActor_LifeEventLoad();
  return pCVar1;
}

// 0x3a1c40 hamster::CCagedObjectCreator<CLifeActor_OnlineLobby, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_OnlineLobby__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_OnlineLobby;
}

// 0x3a1c78 hamster::CCagedObjectCreator<Life::Actor::Path::Class, ILifeActor, 31>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Actor__Path__Class__ILifeActor__31___Create() {
	Life__Actor__Path__Class *path = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Medium)) Life__Actor__Path__Class;
	AP_SET4(path->m_startPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	path->m_UID = 0;
	path->m_AISplineLineArraySize = 0;
	for (int i = 0; i < 31; i++) {
		AI__Spline__LineClass &line = path->m_AISplineLineArray[i];
		line.m_orientationX = 0.0f;
		line.m_orientationY = 0.0f;
		line.m_orientationZ = 0.0f;
		line.m_orientationW = 1.0f;
		line.m_length = 0.0f;
	}
	path->m_length = 0.0f;
	path->m_reciprocalLength = 0.0f;
	return path;
}

// 0x3a1df0 hamster::CCagedObjectCreator<CLifeActor_Marker, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Marker__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Marker;
}

// 0x3a1e78 hamster::CCagedObjectCreator<CLifeActor_TestVolume, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_TestVolume__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_TestVolume;
}

// 0x3a1f30 hamster::CCagedObjectCreator<CLifeActor_Collectable, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Collectable__ILifeActor__30___Create() {
	CLifeActor_Collectable *collectable = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Collectable;
	collectable->m_attractorHandle.m_element = nullptr;
	collectable->m_attractorHandle.m_issue = 0;
	return collectable;
}

// 0x3a1fe8 hamster::CCagedObjectCreator<CLifeActor_Prop, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Prop__ILifeActor__30___Create() {
  CLifeActor_Prop *pCVar1;
  
  pCVar1 = (CLifeActor_Prop *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small));
  pCVar1 = new ((void *)(pCVar1)) CLifeActor_Prop();
  return pCVar1;
}

// 0x3a2020 hamster::CCagedObjectCreator<CLifeActor_Camera, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Camera__ILifeActor__30___Create() {
	CLifeActor_Camera *camera = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Camera;
	camera->m_created = false;
	return camera;
}

// 0x3a2558 hamster::CCagedObjectCreator<CLifeActor_WorldProp, ILifeActor, 31>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_WorldProp__ILifeActor__31___Create() {
  CLifeActor_WorldProp *pCVar1;
  
  pCVar1 = (CLifeActor_WorldProp *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Medium));
  pCVar1 = new ((void *)(pCVar1)) CLifeActor_WorldProp();
  return pCVar1;
}

// 0x3a25f0 hamster::CCagedObjectCreator<CLifeActor_RestartPoint, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_RestartPoint__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_RestartPoint;
}

// 0x3a2670 hamster::CCagedObjectCreator<CLifeActor_AmbientAudio, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_AmbientAudio__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_AmbientAudio;
}

// 0x3a26a8 hamster::CCagedObjectCreator<CLifeActor_Helicopter, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Helicopter__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Helicopter;
}

// 0x3a27a8 hamster::CCagedObjectCreator<CLifeActor_Train, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Train__ILifeActor__30___Create() {
  CLifeActor_Train *pCVar1;
  
  pCVar1 = (CLifeActor_Train *)(hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small));
  pCVar1 = new ((void *)(pCVar1)) CLifeActor_Train();
  return pCVar1;
}

// 0x3a27f0 hamster::CCagedObjectCreator<CLifeActor_SpecialEffect, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_SpecialEffect__ILifeActor__30___Create() {
	CLifeActor_SpecialEffect *effect = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_SpecialEffect;
	effect->m_particleEffectHandle.m_pEffect = nullptr;
	effect->m_particleEffectHandle.m_uiEffectIssueNum = 0;
	return effect;
}

// 0x3a2888 hamster::CCagedObjectCreator<CLifeActor_Switch, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Switch__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Switch;
}

// 0x3a2908 hamster::CCagedObjectCreator<CLifeActor_Cop, ILifeActor, 30>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActor_Cop__ILifeActor__30___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Cop;
}

// 0x3a2988 hamster::CCagedObjectCreator<CLifeInstance_Area, ILifeInstance, 35>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeInstance_Area__ILifeInstance__35___Create() {
	CLifeInstance_Area *instance = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystem_SmallInstances)) CLifeInstance_Area;
	return static_cast<ILifeInstance *>(instance);
}

// 0x3a31f8 hamster::CCagedObjectCreator<CLifeInstance_Character, ILifeInstance, 33>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeInstance_Character__ILifeInstance__33___Create() {
	CLifeInstance_Character *instance = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystem_CharacterInstances)) CLifeInstance_Character;
	return static_cast<ILifeInstance *>(instance);
}

// 0x3a36a8 hamster::CCagedObjectCreator<LifeInstance_Vehicle::PossiblyStealable, ILifeInstance, 34>::Create
creator_function_return_type hamster__CCagedObjectCreator_LifeInstance_Vehicle__PossiblyStealable__ILifeInstance__34___Create() {
	LifeInstance_Vehicle__PossiblyStealable *instance = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystem_VehicleInstances)) LifeInstance_Vehicle__PossiblyStealable;
	return static_cast<ILifeInstance *>(instance);
}

// 0x3a3d20 hamster::CCagedObjectCreator<CLifeInstance_Volume, ILifeInstance, 35>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeInstance_Volume__ILifeInstance__35___Create() {
	CLifeInstance_Volume *instance = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystem_SmallInstances)) CLifeInstance_Volume;
	return static_cast<ILifeInstance *>(instance);
}

// 0x3a4280 hamster::CCagedObjectCreator<CLifeActorCollection<1024>, ILifeActorCollection, 28>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeActorCollection_1024___ILifeActorCollection__28___Create() {
	CLifeActorCollection_1024_ *collection = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeActorCollection)) CLifeActorCollection_1024_;
	collection->m_Collection.m_size = 0;
	return collection;
}

// 0x3a4730 hamster::CCagedObjectCreator<CLifeNodeCollection<1024>, ILifeNodeCollection, 29>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNodeCollection_1024___ILifeNodeCollection__29___Create() {
	CLifeNodeCollection_1024_ *collection = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeNodeCollection)) CLifeNodeCollection_1024_;
	collection->m_Collection.m_size = 0;
	return collection;
}

// 0x3a4d18 hamster::CCagedObjectCreator<CActorCreationNode, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CActorCreationNode__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CActorCreationNode vtable, then the member ctors (the implicit constructor)
	CActorCreationNode *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CActorCreationNode;
	return static_cast<ILifeNode *>(node);
}

// 0x3a4da8 hamster::CCagedObjectCreator<CAreaWatchNode, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CAreaWatchNode__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CAreaWatchNode vtable, then the member ctors (the implicit constructor)
	CAreaWatchNode *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CAreaWatchNode;
	return static_cast<ILifeNode *>(node);
}

// 0x3a4e20 hamster::CCagedObjectCreator<CProximityCheckNode, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CProximityCheckNode__ILifeNode__38___Create() {
	CProximityCheckNode *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CProximityCheckNode;
	node->m_iCheckType = -1;
	node->m_ePreviousState = EnumState_Invalid;
	node->m_piActor1.m_pPointer = nullptr;
	node->m_piActor2.m_pPointer = nullptr;
	node->m_iFlags = 0;
	node->m_fThreshold = 0.0f;
	node->m_bHasBeenUsed = false;
	node->m_eCurrentState = EnumState_Invalid;
	return node;
}

// 0x3a4ed8 hamster::CCagedObjectCreator<CStatusControlNode, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CStatusControlNode__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CStatusControlNode vtable, then the member ctors (the implicit constructor)
	CStatusControlNode *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CStatusControlNode;
	return static_cast<ILifeNode *>(node);
}

// 0x3a4f68 hamster::CCagedObjectCreator<CStatusWatchNode, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CStatusWatchNode__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CStatusWatchNode vtable, then the member ctors (the implicit constructor)
	CStatusWatchNode *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CStatusWatchNode;
	node->m_stateChanger.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a4fc0 hamster::CCagedObjectCreator<Life::Node::Character::DrawWeapon::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__DrawWeapon__Class__ILifeNode__38___Create() {
	Life__Node__Character__DrawWeapon__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Character__DrawWeapon__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a5088 hamster::CCagedObjectCreator<Life::Node::Character::Shoot::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__Shoot__Class__ILifeNode__39___Create() {
	Life__Node__Character__Shoot__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) Life__Node__Character__Shoot__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_hamsterRandom.seed(0);
	node->m_numberOfLifeActorCharacterStepsUntilShoot = 0;
	node->m_actorCharacterShoot = true;
	node->m_characterToFireSuccessFor = 0;
	node->m_charactersWhoHaveCheckedCallback = 0;
	return node;
}

// 0x3a5118 hamster::CCagedObjectCreator<Life::Node::Character::GetInToVehicle::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__GetInToVehicle__Class__ILifeNode__39___Create() {
  Life__Node__Character__GetInToVehicle__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__GetInToVehicle__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__GetInToVehicle__Class();
  return pCVar1;
}

// 0x3a5158 hamster::CCagedObjectCreator<Life::Node::Character::GetOutOfVehicle::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__GetOutOfVehicle__Class__ILifeNode__39___Create() {
  Life__Node__Character__GetOutOfVehicle__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__GetOutOfVehicle__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__GetOutOfVehicle__Class();
  return pCVar1;
}

// 0x3a5190 hamster::CCagedObjectCreator<Life::Node::Character::Target::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__Target__Class__ILifeNode__39___Create() {
  Life__Node__Character__Target__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__Target__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__Target__Class();
  return pCVar1;
}

// 0x3a51b8 hamster::CCagedObjectCreator<Life::Node::Character::Face::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__Face__Class__ILifeNode__38___Create() {
	Life__Node__Character__Face__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Character__Face__Class;
	node->targetType = eTargetTypeIsNotAvailable;
	node->m_lifeActor_characterPtr.m_pPointer = nullptr;
	node->m_targetActor.m_pPointer = nullptr;
	node->m_lifeActor_targetCharacterPtr.m_pPointer = nullptr;
	node->m_lifeActor_targetVehiclePtr.m_pPointer = nullptr;
	node->m_initialGameStepIndex = 0;
	node->m_initialActorCharacterHeading = 0.0f;
	node->m_actorCharacterHeadingChangePerGameStep = 0.0f;
	return node;
}

// 0x3a5248 hamster::CCagedObjectCreator<Life::Node::Character::Crouch::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__Crouch__Class__ILifeNode__38___Create() {
	Life__Node__Character__Crouch__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Character__Crouch__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	return node;
}

// 0x3a52d0 hamster::CCagedObjectCreator<Life::Node::Character::PathMove::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__PathMove__Class__ILifeNode__39___Create() {
  Life__Node__Character__PathMove__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__PathMove__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__PathMove__Class();
  return pCVar1;
}

// 0x3a5340 hamster::CCagedObjectCreator<Life::Node::Character::PathAttack::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__PathAttack__Class__ILifeNode__39___Create() {
  Life__Node__Character__PathAttack__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__PathAttack__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__PathAttack__Class();
  return pCVar1;
}

// 0x3a5388 hamster::CCagedObjectCreator<Life::Node::Character::FaceDrawTargetShoot::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__FaceDrawTargetShoot__Class__ILifeNode__39___Create() {
  Life__Node__Character__FaceDrawTargetShoot__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__FaceDrawTargetShoot__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__FaceDrawTargetShoot__Class();
  return pCVar1;
}

// 0x3a53c8 hamster::CCagedObjectCreator<Life::Node::Character::FaceDrawTarget::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__FaceDrawTarget__Class__ILifeNode__39___Create() {
  Life__Node__Character__FaceDrawTarget__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__FaceDrawTarget__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__FaceDrawTarget__Class();
  return pCVar1;
}

// 0x3a53f0 hamster::CCagedObjectCreator<Life::Node::Character::Animation::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__Animation__Class__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the Life__Node__Character__Animation__Class vtable, then the member ctors (the implicit constructor)
	Life__Node__Character__Animation__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Character__Animation__Class;
	node->m_lifeActor_characterPtr.m_pPointer = nullptr;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5490 hamster::CCagedObjectCreator<Life::Node::Character::Attack::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__Attack__Class__ILifeNode__39___Create() {
  Life__Node__Character__Attack__Class *pCVar1;
  
  pCVar1 = (Life__Node__Character__Attack__Class *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) Life__Node__Character__Attack__Class();
  return pCVar1;
}

// 0x3a54b8 hamster::CCagedObjectCreator<Life::Node::Character::SoundControl::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Character__SoundControl__Class__ILifeNode__39___Create() {
	Life__Node__Character__SoundControl__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) Life__Node__Character__SoundControl__Class;
	node->m_activity = Enum__244_9643__numberOf;
	return node;
}

// 0x3a5548 hamster::CCagedObjectCreator<CLifeNode_Accumulator, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Accumulator__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Accumulator vtable, then the member ctors (the implicit constructor)
	CLifeNode_Accumulator *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Accumulator;
	return static_cast<ILifeNode *>(node);
}

// 0x3a55d8 hamster::CCagedObjectCreator<CLifeNode_Converter, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Converter__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Converter vtable, then the member ctors (the implicit constructor)
	CLifeNode_Converter *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Converter;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5670 hamster::CCagedObjectCreator<CLifeNode_CounterControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CounterControl__ILifeNode__38___Create() {
	CLifeNode_CounterControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CounterControl;
	return node;
}

// 0x3a5710 hamster::CCagedObjectCreator<CLifeNode_CounterWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CounterWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CounterWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_CounterWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CounterWatch;
	return static_cast<ILifeNode *>(node);
}

// 0x3a57a8 hamster::CCagedObjectCreator<CLifeNode_GroupBroadcast, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_GroupBroadcast__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_GroupBroadcast vtable, then the member ctors (the implicit constructor)
	CLifeNode_GroupBroadcast *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_GroupBroadcast;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5838 hamster::CCagedObjectCreator<CLifeNode_Iterator, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Iterator__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Iterator vtable, then the member ctors (the implicit constructor)
	CLifeNode_Iterator *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Iterator;
	return static_cast<ILifeNode *>(node);
}

// 0x3a58c8 hamster::CCagedObjectCreator<CLifeNode_Random, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Random__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Random vtable, then the member ctors (the implicit constructor)
	CLifeNode_Random *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Random;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5958 hamster::CCagedObjectCreator<CLifeNode_Tally, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Tally__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Tally vtable, then the member ctors (the implicit constructor)
	CLifeNode_Tally *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Tally;
	return static_cast<ILifeNode *>(node);
}

// 0x3a59e8 hamster::CCagedObjectCreator<CLifeNode_Timer, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Timer__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Timer vtable, then the member ctors (the implicit constructor)
	CLifeNode_Timer *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Timer;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5a50 hamster::CCagedObjectCreator<CLifeNode_RandomTimer, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_RandomTimer__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_RandomTimer vtable, then the member ctors (the implicit constructor)
	CLifeNode_RandomTimer *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_RandomTimer;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5ab0 hamster::CCagedObjectCreator<CLifeNode_LogicStart, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_LogicStart__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_LogicStart vtable, then the member ctors (the implicit constructor)
	CLifeNode_LogicStart *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_LogicStart;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5b10 hamster::CCagedObjectCreator<CLifeNode_LogicStop, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_LogicStop__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_LogicStop vtable, then the member ctors (the implicit constructor)
	CLifeNode_LogicStop *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_LogicStop;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5b50 hamster::CCagedObjectCreator<CLifeNode_MissionComplete, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_MissionComplete__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_MissionComplete vtable, then the member ctors (the implicit constructor)
	CLifeNode_MissionComplete *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_MissionComplete;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5b98 hamster::CCagedObjectCreator<CLifeNode_MissionFailed, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_MissionFailed__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_MissionFailed vtable, then the member ctors (the implicit constructor)
	CLifeNode_MissionFailed *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_MissionFailed;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5be8 hamster::CCagedObjectCreator<CLifeNode_MissionStart, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_MissionStart__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_MissionStart vtable, then the member ctors (the implicit constructor)
	CLifeNode_MissionStart *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_MissionStart;
	return static_cast<ILifeNode *>(node);
}

// 0x3a5c78 hamster::CCagedObjectCreator<Life::Node::Watch::Crouched::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__Crouched__Class__ILifeNode__38___Create() {
	Life__Node__Watch__Crouched__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__Crouched__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a5cc8 hamster::CCagedObjectCreator<Life::Node::Watch::TargetedByPlayer::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__TargetedByPlayer__Class__ILifeNode__38___Create() {
	Life__Node__Watch__TargetedByPlayer__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__TargetedByPlayer__Class;
	node->targetType = eTargetTypeIsNotAvailable;
	node->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul = 0x79;
	node->m_targetedActor.m_pPointer = nullptr;
	node->m_lifeActor_Targeter.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a5e88 hamster::CCagedObjectCreator<Life::Node::Watch::FacedByPlayer::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__FacedByPlayer__Class__ILifeNode__38___Create() {
	Life__Node__Watch__FacedByPlayer__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__FacedByPlayer__Class;
	node->m_lifeActor_Targeted.m_pPointer = nullptr;
	node->m_lifeActor_Targeter.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a5ee0 hamster::CCagedObjectCreator<Life::Node::Watch::WeaponDrawn::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__WeaponDrawn__Class__ILifeNode__38___Create() {
	Life__Node__Watch__WeaponDrawn__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__WeaponDrawn__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	node->m_value = false;
	return node;
}

// 0x3a5f80 hamster::CCagedObjectCreator<CLifeNode_IsInVehicle, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_IsInVehicle__ILifeNode__38___Create() {
	CLifeNode_IsInVehicle *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_IsInVehicle;
	node->m_pCharacterActor.m_pPointer = nullptr;
	node->m_pVehicleActor.m_pPointer = nullptr;
	node->m_vehicleClass = None;
	node->m_singleShot = false;
	node->m_includeInitialSuccess = false;
	node->m_includeInitialFail = false;
	node->m_seatPosition = 0;
	node->m_includeEnteringOrExiting = false;
	node->m_includeOnTopOf = false;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a5ff0 hamster::CCagedObjectCreator<Life::Node::Watch::LineOfSight::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__LineOfSight__Class__ILifeNode__38___Create() {
	Life__Node__Watch__LineOfSight__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__LineOfSight__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a6040 hamster::CCagedObjectCreator<Life::Node::Watch::Reloading::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__Reloading__Class__ILifeNode__38___Create() {
	Life__Node__Watch__Reloading__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__Reloading__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a6090 hamster::CCagedObjectCreator<Life::Node::Watch::Alerted::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__Alerted__Class__ILifeNode__39___Create() {
	Life__Node__Watch__Alerted__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) Life__Node__Watch__Alerted__Class;
	node->m_lifeActor_CharacterPtrPatroler.m_pPointer = nullptr;
	node->m_lifeActor_CharacterPtrTarget.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a60f0 hamster::CCagedObjectCreator<Life::Node::Watch::IsShooting::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Watch__IsShooting__Class__ILifeNode__38___Create() {
	Life__Node__Watch__IsShooting__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__IsShooting__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_secondsSinceLastFired = 0.0f;
	node->m_stateChanger.m_bInitialised = false;
	node->m_value = false;
	return node;
}

// 0x3a6148 hamster::CCagedObjectCreator<Life::Node::Vehicle::PathMove::Class, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Vehicle__PathMove__Class__ILifeNode__39___Create() {
	Life__Node__Vehicle__PathMove__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) Life__Node__Vehicle__PathMove__Class;
	node->m_actorCharacterPtr.m_pPointer = nullptr;
	node->m_actorPathPtr.m_pPointer = nullptr;
	node->m_speed = 0.0f;
	node->m_stopAtEnd = false;
	node->m_handBrake = false;
	node->m_infiniteMass = false;
	node->m_analogueStopAtEnd = false;
	node->m_rollingStart = false;
	node->m_real = true;
	node->m_realStartedTohandBrake = false;
	node->m_realStoppingAtEnd = false;
	node->m_virtualParameter = 0.0f;
	node->m_virtualActualSpeed = 0.0f;
	node->m_virtualHandBrakeDistance = 0.0f;
	AP_SET4(node->m_virtualPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	return node;
}

// 0x3a61f0 hamster::CCagedObjectCreator<CLifeNode_VehicleAIGoto, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAIGoto__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAIGoto vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAIGoto *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleAIGoto;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6238 hamster::CCagedObjectCreator<CLifeNode_VehicleAIChase, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAIChase__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAIChase vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAIChase *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleAIChase;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6278 hamster::CCagedObjectCreator<CLifeNode_VehicleAIWander, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAIWander__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAIWander vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAIWander *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleAIWander;
	return static_cast<ILifeNode *>(node);
}

// 0x3a62b8 hamster::CCagedObjectCreator<CLifeNode_VehicleAIAvoid, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAIAvoid__ILifeNode__38___Create() {
	CLifeNode_VehicleAIAvoid *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleAIAvoid;
	return node;
}

// 0x3a6308 hamster::CCagedObjectCreator<CLifeNode_VehicleAIRaceTrack, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAIRaceTrack__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAIRaceTrack vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAIRaceTrack *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleAIRaceTrack;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6368 hamster::CCagedObjectCreator<CLifeNode_VehicleAIStop, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAIStop__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAIStop vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAIStop *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleAIStop;
	return static_cast<ILifeNode *>(node);
}

// 0x3a63a8 hamster::CCagedObjectCreator<CLifeNode_VehicleAiConvoy, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAiConvoy__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAiConvoy vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAiConvoy *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_VehicleAiConvoy;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6488 hamster::CCagedObjectCreator<CLifeNode_VehicleAINegotiator, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleAINegotiator__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleAINegotiator vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleAINegotiator *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_VehicleAINegotiator;
	return static_cast<ILifeNode *>(node);
}

// 0x3a64d0 hamster::CCagedObjectCreator<Life::Node::Helicopter::PathMove::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Helicopter__PathMove__Class__ILifeNode__38___Create() {
	Life__Node__Helicopter__PathMove__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Helicopter__PathMove__Class;
	node->m_actorHelicopterPtr.m_pPointer = nullptr;
	node->m_actorPathPtr.m_pPointer = nullptr;
	node->m_bSuccessFired = false;
	return node;
}

// 0x3a6568 hamster::CCagedObjectCreator<CLifeNode_DebugText, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_DebugText__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_DebugText vtable, then the member ctors (the implicit constructor)
	CLifeNode_DebugText *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_DebugText;
	return static_cast<ILifeNode *>(node);
}

// 0x3a65b0 hamster::CCagedObjectCreator<CLifeNode_DisplayMessage, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_DisplayMessage__ILifeNode__38___Create() {
	CLifeNode_DisplayMessage *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_DisplayMessage;
	return node;
}

// 0x3a6600 hamster::CCagedObjectCreator<CLifeNode_PlayAudio, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PlayAudio__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PlayAudio vtable, then the member ctors (the implicit constructor)
	CLifeNode_PlayAudio *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_PlayAudio;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6668 hamster::CCagedObjectCreator<CLifeNode_InputWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_InputWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_InputWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_InputWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_InputWatch;
	node->m_stateChangeHelper.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6760 hamster::CCagedObjectCreator<CLifeNode_TutorialMessage, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_TutorialMessage__ILifeNode__39___Create() {
  CLifeNode_TutorialMessage *pCVar1;
  
  pCVar1 = (CLifeNode_TutorialMessage *)(hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium));
  pCVar1 = new ((void *)(pCVar1)) CLifeNode_TutorialMessage();
  return pCVar1;
}

// 0x3a6788 hamster::CCagedObjectCreator<CLifeNode_HUDBarControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDBarControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_HUDBarControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_HUDBarControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDBarControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a67c8 hamster::CCagedObjectCreator<CLifeNode_HUDBarInitialise, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDBarInitialise__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_HUDBarInitialise vtable, then the member ctors (the implicit constructor)
	CLifeNode_HUDBarInitialise *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_HUDBarInitialise;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6830 hamster::CCagedObjectCreator<CLifeNode_HUDBarWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDBarWatch__ILifeNode__38___Create() {
	CLifeNode_HUDBarWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDBarWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a6878 hamster::CCagedObjectCreator<CLifeNode_HUDClockControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDClockControl__ILifeNode__38___Create() {
	CLifeNode_HUDClockControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDClockControl;
	return node;
}

// 0x3a68e0 hamster::CCagedObjectCreator<CLifeNode_HUDClockWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDClockWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_HUDClockWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_HUDClockWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDClockWatch;
	node->m_stateChanger.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6928 hamster::CCagedObjectCreator<CLifeNode_HUDDistanceControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDDistanceControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_HUDDistanceControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_HUDDistanceControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDDistanceControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6af8 hamster::CCagedObjectCreator<CLifeNode_HUDLapCounterControl, ILifeNode, 40>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDLapCounterControl__ILifeNode__40___Create() {
	CLifeNode_HUDLapCounterControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Large)) CLifeNode_HUDLapCounterControl;
	return node;
}

// 0x3a6b90 hamster::CCagedObjectCreator<CLifeNode_HUDLapCounterWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDLapCounterWatch__ILifeNode__38___Create() {
	CLifeNode_HUDLapCounterWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDLapCounterWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a6bf8 hamster::CCagedObjectCreator<CLifeNode_HUDItemFlash, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HUDItemFlash__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_HUDItemFlash vtable, then the member ctors (the implicit constructor)
	CLifeNode_HUDItemFlash *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HUDItemFlash;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6c38 hamster::CCagedObjectCreator<CLifeNode_MotionBlur, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_MotionBlur__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_MotionBlur vtable, then the member ctors (the implicit constructor)
	CLifeNode_MotionBlur *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_MotionBlur;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6c78 hamster::CCagedObjectCreator<CLifeNode_PlayStreamedAudio, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PlayStreamedAudio__ILifeNode__39___Create() {
	CLifeNode_PlayStreamedAudio *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_PlayStreamedAudio;
	node->m_playList.nEntries = 0;
	node->m_playList.nCurrent = 0;
	node->m_playList.playOrder[0] = 0xff;
	node->m_playList.pEntries = nullptr;
	return node;
}

// 0x3a6cf8 hamster::CCagedObjectCreator<CLifeNode_CountdownIntro, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CountdownIntro__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CountdownIntro vtable, then the member ctors (the implicit constructor)
	CLifeNode_CountdownIntro *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_CountdownIntro;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6d40 hamster::CCagedObjectCreator<CLifeNode_ScreenShake, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_ScreenShake__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_ScreenShake vtable, then the member ctors (the implicit constructor)
	CLifeNode_ScreenShake *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_ScreenShake;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6da0 hamster::CCagedObjectCreator<CLifeNode_AmbientMusic, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_AmbientMusic__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_AmbientMusic vtable, then the member ctors (the implicit constructor)
	CLifeNode_AmbientMusic *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_AmbientMusic;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6e00 hamster::CCagedObjectCreator<CLifeNode_MusicControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_MusicControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_MusicControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_MusicControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_MusicControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6e88 hamster::CCagedObjectCreator<CLifeNode_CharacterWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CharacterWatch__ILifeNode__38___Create() {
	CLifeNode_CharacterWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CharacterWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a6f20 hamster::CCagedObjectCreator<CLifeNode_VehicleWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleWatch;
	node->m_stateChanger.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a6fb8 hamster::CCagedObjectCreator<CLifeNode_VolumeWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VolumeWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VolumeWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_VolumeWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VolumeWatch;
	node->m_stateChanger.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7008 hamster::CCagedObjectCreator<CLifeNode_CollisionWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CollisionWatch__ILifeNode__38___Create() {
	CLifeNode_CollisionWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CollisionWatch;
	return node;
}

// 0x3a7080 hamster::CCagedObjectCreator<CLifeNode_PropWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PropWatch__ILifeNode__38___Create() {
	CLifeNode_PropWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PropWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a70e8 hamster::CCagedObjectCreator<CLifeNode_CollectableWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CollectableWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CollectableWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_CollectableWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CollectableWatch;
	node->m_stateChaneeHelper.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7150 hamster::CCagedObjectCreator<CLifeNode_SwitchWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_SwitchWatch__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_SwitchWatch vtable, then the member ctors (the implicit constructor)
	CLifeNode_SwitchWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_SwitchWatch;
	node->m_stateChangeHelper.m_bInitialised = false;
	return static_cast<ILifeNode *>(node);
}

// 0x3a71e0 hamster::CCagedObjectCreator<CLifeNode_HelicopterWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HelicopterWatch__ILifeNode__38___Create() {
	CLifeNode_HelicopterWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HelicopterWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a7250 hamster::CCagedObjectCreator<CLifeNode_ChaserWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_ChaserWatch__ILifeNode__38___Create() {
	CLifeNode_ChaserWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_ChaserWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a72e0 hamster::CCagedObjectCreator<CLifeNode_PlayFMV, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PlayFMV__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PlayFMV vtable, then the member ctors (the implicit constructor)
	CLifeNode_PlayFMV *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PlayFMV;
	return static_cast<ILifeNode *>(node);
}

// 0x3a74d8 hamster::CCagedObjectCreator<CLifeNode_ScreenFade, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_ScreenFade__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_ScreenFade vtable, then the member ctors (the implicit constructor)
	CLifeNode_ScreenFade *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_ScreenFade;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7520 hamster::CCagedObjectCreator<CLifeNode_IGCS, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_IGCS__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_IGCS vtable, then the member ctors (the implicit constructor)
	CLifeNode_IGCS *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_IGCS;
	return static_cast<ILifeNode *>(node);
}

// 0x3a75a8 hamster::CCagedObjectCreator<CLifeNode_PlayerProfileControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PlayerProfileControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PlayerProfileControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_PlayerProfileControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PlayerProfileControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7610 hamster::CCagedObjectCreator<CLifeNode_PlayerProfileWatch, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PlayerProfileWatch__ILifeNode__38___Create() {
	CLifeNode_PlayerProfileWatch *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PlayerProfileWatch;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a7678 hamster::CCagedObjectCreator<CLifeNode_GiveWeapon, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_GiveWeapon__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_GiveWeapon vtable, then the member ctors (the implicit constructor)
	CLifeNode_GiveWeapon *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_GiveWeapon;
	return static_cast<ILifeNode *>(node);
}

// 0x3a76b8 hamster::CCagedObjectCreator<CLifeNode_ObjectiveControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_ObjectiveControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_ObjectiveControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_ObjectiveControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_ObjectiveControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7720 hamster::CCagedObjectCreator<CLifeNode_VehicleControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehicleControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehicleControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehicleControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehicleControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7780 hamster::CCagedObjectCreator<CLifeNode_Teleport, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_Teleport__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_Teleport vtable, then the member ctors (the implicit constructor)
	CLifeNode_Teleport *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_Teleport;
	return static_cast<ILifeNode *>(node);
}

// 0x3a77e0 hamster::CCagedObjectCreator<CLifeNode_FelonyControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_FelonyControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_FelonyControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_FelonyControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_FelonyControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7868 hamster::CCagedObjectCreator<CLifeNode_ActorSet, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_ActorSet__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_ActorSet vtable, then the member ctors (the implicit constructor)
	CLifeNode_ActorSet *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_ActorSet;
	return static_cast<ILifeNode *>(node);
}

// 0x3a78d0 hamster::CCagedObjectCreator<CLifeNode_CharacterHealth, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CharacterHealth__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CharacterHealth vtable, then the member ctors (the implicit constructor)
	CLifeNode_CharacterHealth *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CharacterHealth;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7930 hamster::CCagedObjectCreator<CLifeNode_PropControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PropControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PropControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_PropControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PropControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7970 hamster::CCagedObjectCreator<CLifeNode_PropHide, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PropHide__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PropHide vtable, then the member ctors (the implicit constructor)
	CLifeNode_PropHide *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PropHide;
	return static_cast<ILifeNode *>(node);
}

// 0x3a79d0 hamster::CCagedObjectCreator<CLifeNode_PropAnimation, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PropAnimation__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PropAnimation vtable, then the member ctors (the implicit constructor)
	CLifeNode_PropAnimation *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PropAnimation;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7a30 hamster::CCagedObjectCreator<CLifeNode_PropMove, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PropMove__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PropMove vtable, then the member ctors (the implicit constructor)
	CLifeNode_PropMove *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PropMove;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7a90 hamster::CCagedObjectCreator<CLifeNode_AttachObject, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_AttachObject__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_AttachObject vtable, then the member ctors (the implicit constructor)
	CLifeNode_AttachObject *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_AttachObject;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7af0 hamster::CCagedObjectCreator<CLifeNode_TrainMove, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_TrainMove__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_TrainMove vtable, then the member ctors (the implicit constructor)
	CLifeNode_TrainMove *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_TrainMove;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7b50 hamster::CCagedObjectCreator<CLifeNode_RandomActorEnable, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_RandomActorEnable__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_RandomActorEnable vtable, then the member ctors (the implicit constructor)
	CLifeNode_RandomActorEnable *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_RandomActorEnable;
	node->m_hamsterRandom.HamsterRandomClass::seed(0x1e22b);
	return static_cast<ILifeNode *>(node);
}

// 0x3a7bc0 hamster::CCagedObjectCreator<CLifeNode_HelicopterControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_HelicopterControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_HelicopterControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_HelicopterControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_HelicopterControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7c20 hamster::CCagedObjectCreator<CLifeNode_VehiclePartControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VehiclePartControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VehiclePartControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_VehiclePartControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VehiclePartControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7c80 hamster::CCagedObjectCreator<CLifeNode_DestroyActorsInVolume, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_DestroyActorsInVolume__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_DestroyActorsInVolume vtable, then the member ctors (the implicit constructor)
	CLifeNode_DestroyActorsInVolume *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_DestroyActorsInVolume;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7ce0 hamster::CCagedObjectCreator<CLifeNode_CopControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CopControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CopControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_CopControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CopControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7d48 hamster::CCagedObjectCreator<CLifeNode_CivilianTrafficControl, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CivilianTrafficControl__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CivilianTrafficControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_CivilianTrafficControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_CivilianTrafficControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7da8 hamster::CCagedObjectCreator<CLifeNode_CivilianTrafficOverride, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CivilianTrafficOverride__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CivilianTrafficOverride vtable, then the member ctors (the implicit constructor)
	CLifeNode_CivilianTrafficOverride *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CivilianTrafficOverride;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7de8 hamster::CCagedObjectCreator<Life::Node::Envrionment::TimeWatchNode::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Envrionment__TimeWatchNode__Class__ILifeNode__38___Create() {
	Life__Node__Envrionment__TimeWatchNode__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Envrionment__TimeWatchNode__Class;
	node->m_startHours = 0;
	node->m_startMins = 0;
	node->m_endHours = 0;
	node->m_endMins = 0;
	node->m_stateChanger.m_bInitialised = false;
	return node;
}

// 0x3a7e48 hamster::CCagedObjectCreator<Life::Node::Environment::SetTimeNode::Class, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_Life__Node__Environment__SetTimeNode__Class__ILifeNode__38___Create() {
	Life__Node__Environment__SetTimeNode__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Environment__SetTimeNode__Class;
	node->m_hours = 0;
	node->m_mins = 0;
	return node;
}

// 0x3a7ec0 hamster::CCagedObjectCreator<CLifeNode_VeditControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_VeditControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_VeditControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_VeditControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_VeditControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7f20 hamster::CCagedObjectCreator<CLifeNode_PedestrianDensity, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PedestrianDensity__ILifeNode__39___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PedestrianDensity vtable, then the member ctors (the implicit constructor)
	CLifeNode_PedestrianDensity *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_PedestrianDensity;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7f80 hamster::CCagedObjectCreator<CLifeNode_PedestrianDensityOverride, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_PedestrianDensityOverride__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_PedestrianDensityOverride vtable, then the member ctors (the implicit constructor)
	CLifeNode_PedestrianDensityOverride *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_PedestrianDensityOverride;
	return static_cast<ILifeNode *>(node);
}

// 0x3a7fe0 hamster::CCagedObjectCreator<CLifeNode_GoonVehicleControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_GoonVehicleControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_GoonVehicleControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_GoonVehicleControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_GoonVehicleControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a8040 hamster::CCagedObjectCreator<CLifeNode_DestroyCivilianTraffic, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_DestroyCivilianTraffic__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_DestroyCivilianTraffic vtable, then the member ctors (the implicit constructor)
	CLifeNode_DestroyCivilianTraffic *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_DestroyCivilianTraffic;
	return static_cast<ILifeNode *>(node);
}

// 0x3a80a0 hamster::CCagedObjectCreator<CLifeNode_DestroyPedestrians, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_DestroyPedestrians__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_DestroyPedestrians vtable, then the member ctors (the implicit constructor)
	CLifeNode_DestroyPedestrians *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_DestroyPedestrians;
	return static_cast<ILifeNode *>(node);
}

// 0x3a80e0 hamster::CCagedObjectCreator<CLifeNode_CivilianExclusion, ILifeNode, 39>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CivilianExclusion__ILifeNode__39___Create() {
	CLifeNode_CivilianExclusion *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_CivilianExclusion;
	node->m_lifeActor_TestVolumePtr = nullptr;
	node->m_testVolumeInstanceMovingObjectPtr = nullptr;
	return node;
}

// 0x3a8148 hamster::CCagedObjectCreator<CLifeNode_CivilianVehicleTypeControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CivilianVehicleTypeControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CivilianVehicleTypeControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_CivilianVehicleTypeControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CivilianVehicleTypeControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a81a8 hamster::CCagedObjectCreator<CLifeNode_CopDifficultyControl, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CopDifficultyControl__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CopDifficultyControl vtable, then the member ctors (the implicit constructor)
	CLifeNode_CopDifficultyControl *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CopDifficultyControl;
	return static_cast<ILifeNode *>(node);
}

// 0x3a81e8 hamster::CCagedObjectCreator<CLifeNode_CameraSelect, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_CameraSelect__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_CameraSelect vtable, then the member ctors (the implicit constructor)
	CLifeNode_CameraSelect *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_CameraSelect;
	return static_cast<ILifeNode *>(node);
}

// 0x3a8248 hamster::CCagedObjectCreator<CLifeNode_TamperedVehicle, ILifeNode, 38>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLifeNode_TamperedVehicle__ILifeNode__38___Create() {
	// PS2: BaseLifeNode ctor, the CLifeNode_TamperedVehicle vtable, then the member ctors (the implicit constructor)
	CLifeNode_TamperedVehicle *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) CLifeNode_TamperedVehicle;
	return static_cast<ILifeNode *>(node);
}

// 0x3a8c10 hamster::CCagedObjectCreator<CLife_AIAntiTarget, CLife_AIAntiTarget, 45>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLife_AIAntiTarget__CLife_AIAntiTarget__45___Create() {
	CLife_AIAntiTarget *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_Life_AIAntiTarget)) CLife_AIAntiTarget;
	node->m_pAITargetObject.m_pPointer = nullptr;
	node->m_pActor.m_pPointer = nullptr;
	node->m_pCharacter.m_pPointer = nullptr;
	node->m_refCount = 0;
	node->m_useSpoolHandler = false;
	return node;
}

// 0x3a8e00 hamster::CCagedObjectCreator<CLife_AIPursuer, CLife_AIPursuer, 43>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLife_AIPursuer__CLife_AIPursuer__43___Create() {
	CLife_AIPursuer *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_Life_AIPursuer)) CLife_AIPursuer;
	node->m_pPursuer.m_pPointer = nullptr;
	node->m_usedCount = 0;
	return node;
}

// 0x3a8e68 hamster::CCagedObjectCreator<CLife_AITarget, CLife_AITarget, 44>::Create
creator_function_return_type hamster__CCagedObjectCreator_CLife_AITarget__CLife_AITarget__44___Create() {
	CLife_AITarget *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_Life_AITarget)) CLife_AITarget;
	node->m_pAITargetObject.m_pPointer = nullptr;
	node->m_pActor.m_pPointer = nullptr;
	node->m_pCharacter.m_pPointer = nullptr;
	node->m_refCount = 0;
	node->m_useSpoolHandler = false;
	return node;
}

// 0x3a92e8 hamster::CCagedObjectCreator<CMoviePlayer, IMoviePlayer, 26>::Create
creator_function_return_type hamster__CCagedObjectCreator_CMoviePlayer__IMoviePlayer__26___Create() {
	CMoviePlayer *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MoviePlayer)) CMoviePlayer;
	node->m_sMovieDetails.materialHandle.handle_m = 0xcccccccc;
	return node;
}

// 0x3aacc0 hamster::CCagedObjectCreator<CInputMap_Driver3, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_Driver3__IDefineInputMap__27___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_Driver3;
}

// 0x3b5618 hamster::CCagedObjectCreator<CTarget, CTarget, 23>::Create
creator_function_return_type hamster__CCagedObjectCreator_CTarget__CTarget__23___Create() {
  CTarget *this_;
  
  this_ = (CTarget *)(hamster__cage_detail__AllocateCageSlot(ECageType_CharacterTarget));
  (this_->m_p_targetNext).m_pPointer = (CTarget *)0x0;
  (this_->m_p_targetPrev).m_pPointer = (CTarget *)0x0;
  ((CTarget *)(this_))->CTarget::Invalidate();
  return this_;
}

// 0x3b56f0 hamster::CCagedObjectCreator<CWeapon, IWeapon, 22>::Create
creator_function_return_type hamster__CCagedObjectCreator_CWeapon__IWeapon__22___Create() {
	CWeapon *weapon = new (hamster__cage_detail__AllocateCageSlot(ECageType_Weapon)) CWeapon;
	weapon->m_weaponData = nullptr;
	weapon->m_totalAmmo = 0;
	weapon->m_ammo = 0;
	weapon->m_bInfiniteClips = false;
	weapon->m_fireCounter = 0;
	weapon->m_accuracyCounter = 0;
	WeaponData &weaponData = static_cast<CWeaponsStore *>(_7hamster_g_aSingletons[0x6a])->weaponData(eWeapon70_Revolver);
	weapon->CWeapon::Initialise(&weaponData, 0, false, 0);
	return weapon;
}

// 0x3b5818 hamster::CCagedObjectCreator<CInputMap_Character, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_Character__IDefineInputMap__27___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_Character;
}

// 0x3b5878 hamster::CCagedObjectCreator<CInputMap_CharacterInVehicle, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_CharacterInVehicle__IDefineInputMap__27___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_CharacterInVehicle;
}

// 0x3b64f0 hamster::CCagedObjectCreator<CPlayerVehicleBehaviour, IPlayerVehicleBehaviour, 24>::Create
creator_function_return_type hamster__CCagedObjectCreator_CPlayerVehicleBehaviour__IPlayerVehicleBehaviour__24___Create() {
	CPlayerVehicleBehaviour *behaviour = new (hamster__cage_detail__AllocateCageSlot(ECageType_PlayerVehicleBehaviour)) CPlayerVehicleBehaviour;
	creator_function_return_type inputMap = hamster__CreateObject(EFactoryType_InputMap);
	hamster__GetFactoryName(EFactoryType_InputMap);
	behaviour->m_piInputMap.m_pPointer = static_cast<IInputMap *>(inputMap);
	return behaviour;
}

// 0x3c2bd0 hamster::CCagedObjectCreator<C3rdPersonCamera, ICharacterCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_C3rdPersonCamera__ICharacterCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) C3rdPersonCamera;
}

// 0x3c2c00 hamster::CCagedObjectCreator<CBonnetCamera, CBonnetCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CBonnetCamera__CBonnetCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CBonnetCamera;
}

// 0x3c2ce8 hamster::CCagedObjectCreator<CChaseCamera_WithOffset, IChaseCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CChaseCamera_WithOffset__IChaseCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CChaseCamera_WithOffset;
}

// 0x3c2d18 hamster::CCagedObjectCreator<CChaseCamera_LookAround, IVehicleCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CChaseCamera_LookAround__IVehicleCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CChaseCamera_LookAround;
}

// 0x3c31b8 hamster::CCagedObjectCreator<CDeadPlayerCamera, ICharacterCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CDeadPlayerCamera__ICharacterCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CDeadPlayerCamera;
}

// 0x3c3218 hamster::CCagedObjectCreator<CFixedCamera, CFixedCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CFixedCamera__CFixedCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CFixedCamera;
}

// 0x3c3288 hamster::CCagedObjectCreator<CFreeCamera, IFreeCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CFreeCamera__IFreeCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CFreeCamera;
}

// 0x3c3390 hamster::CCagedObjectCreator<CMatrixOffsetCamera, IMatrixOffsetCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CMatrixOffsetCamera__IMatrixOffsetCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CMatrixOffsetCamera;
}

// 0x3c33c0 hamster::CCagedObjectCreator<CThrillCamTM, IThrillCamTM, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CThrillCamTM__IThrillCamTM__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CThrillCamTM;
}

// 0x3c3420 hamster::CCagedObjectCreator<CTrackingCamera, CTrackingCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CTrackingCamera__CTrackingCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CTrackingCamera;
}

// 0x3c3480 hamster::CCagedObjectCreator<CTrackingCharacterCamera, CTrackingCharacterCamera, 25>::Create
creator_function_return_type hamster__CCagedObjectCreator_CTrackingCharacterCamera__CTrackingCharacterCamera__25___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_Cameras)) CTrackingCharacterCamera;
}

// 0x3c3f40 hamster::CCagedObjectCreator<camera::CFreeCamera_DefineInputMap, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_camera__CFreeCamera_DefineInputMap__IDefineInputMap__27___Create() {
	camera__CFreeCamera_DefineInputMap *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) camera__CFreeCamera_DefineInputMap;
	node->m_getButton.m_vInputs.m_size = 0;
	node->m_getStick.m_vInputs.m_size = 0;
	return node;
}

// 0x3c4c60 hamster::CCagedObjectCreator<CInputMap_ChaseCamera, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_ChaseCamera__IDefineInputMap__27___Create() {
	CInputMap_ChaseCamera *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_ChaseCamera;
	node->m_getStick.m_vInputs.m_size = 0;
	return node;
}

// 0x3c6460 hamster::CCagedObjectCreator<SubAnimation, SubAnimation, 2>::Create
creator_function_return_type hamster__CCagedObjectCreator_SubAnimation__SubAnimation__2___Create() {
	SubAnimation *animation = static_cast<SubAnimation *>(hamster__cage_detail__AllocateCageSlot(ECageType_GenericSubAnimation));
	for (int i = 0; i < 4; i++) {
		CAdditionalClip &clip = animation->m_AdditionalClips[i];
		clip.m_timeAlpha = -1.0f;
		clip.m_blendAlpha = 0.0f;
		clip.m_previousTimeAlpha = -1.0f;
		clip.m_previousBlendAlpha = 0.0f;
		clip.m_op = 2;
		clip.m_clip = nullptr;
		clip.m_timeAlphaUpdated = false;
		clip.m_blendAlphaUpdated = false;
	}
	animation->m_op = static_cast<t_AnimationOp>(0);
	animation->m_underlyingSkeleton.m_pPointer = nullptr;
	animation->m_nextSubAnimation.m_pPointer = nullptr;
	animation->m_nAdditionalClips = 0;
	animation->m_jointMap.m_jointMap = 0;
	animation->m_Clip = nullptr;
	return animation;
}

// 0x3c6b88 hamster::CCagedObjectCreator<CSubtitles, CSubtitles, 5>::Create
creator_function_return_type hamster__CCagedObjectCreator_CSubtitles__CSubtitles__5___Create() {
	CSubtitles *subtitles = new (hamster__cage_detail__AllocateCageSlot(ECageType_Subtitles)) CSubtitles;
	subtitles->m_hFile = -1;
	subtitles->m_bInitialised = false;
	subtitles->m_pBuffer = nullptr;
	subtitles->m_bFreeBuffer = false;
	subtitles->m_fCurrentTime = 0.0f;
	subtitles->m_hText = -1;
	for (unsigned int i = 0; i < 12; i++) {
		subtitles->m_pSubtitles[i] = nullptr;
	}
	return subtitles;
}

// 0x3c6c48 hamster::CCagedObjectCreator<CMovie, CMovie, 4>::Create
creator_function_return_type hamster__CCagedObjectCreator_CMovie__CMovie__4___Create() {
  CMovie *pCVar1;
  
  pCVar1 = (CMovie *)(hamster__cage_detail__AllocateCageSlot(ECageType_Movies));
  pCVar1 = new ((void *)(pCVar1)) CMovie();
  return pCVar1;
}

// 0x3c7b58 hamster::CCagedObjectCreator<CFilePS2, IFile, 0>::Create
creator_function_return_type hamster__CCagedObjectCreator_CFilePS2__IFile__0___Create() {
  CFilePS2 *pCVar1;
  
  pCVar1 = (CFilePS2 *)(hamster__cage_detail__AllocateCageSlot(ECageType_Files));
  pCVar1 = new ((void *)(pCVar1)) CFilePS2();
  return pCVar1;
}

// 0x3c8638 hamster::CCagedObjectCreator<CTextStrings, ITextStrings, 1>::Create
creator_function_return_type hamster__CCagedObjectCreator_CTextStrings__ITextStrings__1___Create() {
	CTextStrings *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_TextStrings)) CTextStrings;
	node->m_handle = -1;
	node->m_pLangBuf = nullptr;
	node->m_pStrings = nullptr;
	node->m_bAllocated = false;
	node->m_uStringCount = 0;
	return node;
}

// 0x3c9990 hamster::CCagedObjectCreator<HAnimControl, HAnimControl, 3>::Create
creator_function_return_type hamster__CCagedObjectCreator_HAnimControl__HAnimControl__3___Create() {
  HAnimControl *control = (HAnimControl *)(hamster__cage_detail__AllocateCageSlot(ECageType_HAnimControl));
  new ((void *)(&control->m_internal)) CAnimation();
  control->m_bBaseInitialised = false;
  control->m_piSkeleton.m_pPointer = nullptr;
  return control;
}

// 0x3c9f98 hamster::CCagedObjectCreator<CInputMap, IInputMap, 6>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap__IInputMap__6___Create() {
  CInputMap *pCVar1;
  
  pCVar1 = (CInputMap *)(hamster__cage_detail__AllocateCageSlot(ECageType_HamsterInputMaps));
  pCVar1 = new ((void *)(pCVar1)) CInputMap();
  return pCVar1;
}

// 0x3cf5f0 hamster::CCagedObjectCreator<CInputMap_Tank, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_Tank__IDefineInputMap__27___Create() {
	CInputMap_Tank *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_Tank;
	node->m_getButton.m_vInputs.m_size = 0;
	node->m_getStick.m_vInputs.m_size = 0;
	return node;
}

// 0x3cf628 hamster::CCagedObjectCreator<CTankBehaviour_InputMap, IVehicleBehaviour_InputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CTankBehaviour_InputMap__IVehicleBehaviour_InputMap__27___Create() {
	CTankBehaviour_InputMap *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CTankBehaviour_InputMap;
	node->m_piBase.m_pPointer = nullptr;
	node->m_piVehicle.m_pPointer = nullptr;
	node->m_fire = false;
	return node;
}

// 0x3d7e68 hamster::CCagedObjectCreator<CVehicleBehaviour_InputMap, IVehicleBehaviour_InputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CVehicleBehaviour_InputMap__IVehicleBehaviour_InputMap__27___Create() {
	return new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CVehicleBehaviour_InputMap;
}

// 0x3d8d38 hamster::CCagedObjectCreator<CInputMap_Vehicle, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_Vehicle__IDefineInputMap__27___Create() {
	CInputMap_Vehicle *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_Vehicle;
	node->m_getButton.m_vInputs.m_size = 0;
	node->m_getStick.m_vInputs.m_size = 0;
	return node;
}

// 0x3d9378 hamster::CCagedObjectCreator<CInputMap_VehicleBike, IDefineInputMap, 27>::Create
creator_function_return_type hamster__CCagedObjectCreator_CInputMap_VehicleBike__IDefineInputMap__27___Create() {
	CInputMap_VehicleBike *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CInputMap_VehicleBike;
	node->m_getButton.m_vInputs.m_size = 0;
	node->m_getStick.m_vInputs.m_size = 0;
	return node;
}

