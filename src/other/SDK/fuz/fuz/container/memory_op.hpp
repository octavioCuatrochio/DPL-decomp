// STATUS: PORTED (per-TU static inits = si_0xADDR helpers) untested: 0x15c558 0x16e170 0x170408 0x1a3280 0x1a52b8 0x1d9b28 0x1da848(tester: reference result without an object) 0x17f3d8(PS2 OOB on garbage) // note: 0x17ef68 2/40 garbage trials (SetDefaults table vs test pointer); 0x27e1a0 boxSize[3] = PS2 stack garbage in MakeGrenadePrimitive (unwritten lane)
// bucket: vecmath   PS2 file: other/SDK/fuz/fuz/container/memory_op.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/container/memory_op.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


// moved here from Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h (the PS2 copy lives there; its caller is in this file)
void si_0x15c3f0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AttractorManager__AttractorManager___Create, ESingletonType_AttractorManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AttractorSuperRegionDataManager__AttractorSuperRegionDataManager___Create, ESingletonType_AttractorSuperRegionDataManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AttractorRegionDataManager__AttractorRegionDataManager___Create, ESingletonType_AttractorRegionDataManager);
	}
}

// moved here from other/SDK/fuz/fuz/container/aligned_array_generator.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x1a5250(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNodeCollection_1024___ILifeNodeCollection__29___Create, EFactoryType_LifeNodeCollection);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeNodeCollection, sizeof(CLifeNodeCollection_1024_), alignof(CLifeNodeCollection_1024_) > 4 ? alignof(CLifeNodeCollection_1024_) : 4); // PS2: 0x3008, 4 (PS2 sizeof)
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNodeCollection_1024___ILifeNodeCollection__29___Create, EFactoryType_ActiveLifeNodeCollection);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeNodeCollection, sizeof(CLifeNodeCollection_1024_), alignof(CLifeNodeCollection_1024_) > 4 ? alignof(CLifeNodeCollection_1024_) : 4); // PS2: 0x3008, 4 (PS2 sizeof)
	}
}

// moved here from Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h (the PS2 copy lives there; its caller is in this file)
void si_0x1a3240(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActorCollection_1024___ILifeActorCollection__28___Create, EFactoryType_LifeActorCollection);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeActorCollection, sizeof(CLifeActorCollection_1024_), alignof(CLifeActorCollection_1024_) > 4 ? alignof(CLifeActorCollection_1024_) : 4); // PS2: 0x1008, 4 (PS2 sizeof)
	}
}

// moved here from Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h (the PS2 copy lives there; its caller is in this file)
void si_0x1d9ad8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Frontend__IState___Create, EStateType_Frontend);
	}
}

// moved here from Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h (the PS2 copy lives there; its caller is in this file)
void si_0x1da818(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Main__IState___Create, EStateType_Main);
	}
}

// moved here from other/SDK/fuz/fuz/container/aligned_array_generator.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x170398(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Spooling__IState___Create, EStateType_Spooling);
	}
}

// moved here from Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h (the PS2 copy lives there; its caller is in this file)
void si_0x16e0e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Game__IState___Create, EStateType_Game);
	}
}

// 0x112a58 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x112a58(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		CLifeActor_TrainPtrList.m_end.prev = &CLifeActor_TrainPtrList.m_end;
		CLifeActor_TrainPtrList.m_allocator.m_num_freed = 0;
		CLifeActor_TrainPtrList.m_allocator.m_size = 0;
		CLifeActor_TrainPtrList.m_allocator.m_next_free = (fixed_list_node_pointers *)&CLifeActor_TrainPtrList.m_allocator.m_array[0];
		CLifeActor_TrainPtrList.m_end.next = &CLifeActor_TrainPtrList.m_end;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		for (int i = 0; i < 7; i++) { // asm 0x112a58: the 7 AIManagerAttractorPtrListArray lists
			auto &l = AIManagerAttractorPtrListArray[i];
			l.m_allocator.m_next_free = (fixed_list_node_pointers *)&l.m_allocator.m_array[0];
			l.m_end.next = &l.m_end;
			l.m_end.prev = &l.m_end;
			l.m_allocator.m_num_freed = 0;
			l.m_allocator.m_size = 0;
		}
		AIManagerCharacterAutoPtr.m_pPointer = nullptr;
		AIManagerVirtualVehicleDrawOrderList.m_end.prev = &AIManagerVirtualVehicleDrawOrderList.m_end;
		AIManagerVirtualVehicleDrawOrderList.m_allocator.m_num_freed = 0;
		AIManagerVirtualVehicleDrawOrderList.m_allocator.m_size = 0;
		AIManagerVirtualVehicleDrawOrderList.m_allocator.m_next_free = (fixed_list_node_pointers *)&AIManagerVirtualVehicleDrawOrderList.m_allocator.m_array[0];
		AIManagerVirtualVehicleDrawOrderList.m_end.next = &AIManagerVirtualVehicleDrawOrderList.m_end;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AIManagerClass__AIManagerClass___Create, ESingletonType_AIManager);
	}
}


// 0x113b90 _GLOBAL_$I$z__Projects_Driver4_Ai_Manager_AIManager.cppenbaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Manager_AIManager_cppenbaaa() {
                    /* end of inlined section */
  si_0x112a58(1, 0xffff);
  return;
}

// 0x1227d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1227d0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CCagedObjectCreator_AICopCarCoordinatorClass__AICopCarCoordinatorClass__14___Create, EFactoryType_ChaseCarCoordinator);
		hamster__cage_detail__RegisterCagedType(ECageType_ChaseCarCoordinator, sizeof(AICopCarCoordinatorClass), alignof(AICopCarCoordinatorClass) > 0x10 ? alignof(AICopCarCoordinatorClass) : 0x10); // PS2: 0x1c50, 0x10 (PS2 sizeof)
	}
}


// 0x122918 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinator.cpprDaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinator_cpprDaaaa() {
                    /* end of inlined section */
  si_0x1227d0(1, 0xffff);
  return;
}

// 0x139088 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x139088(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
	}
}


// 0x1391a8 _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_FelonySystem_AIFelonySystemChaseCarAllocation_AIFelonySystemChaseCarAllocation.cppJNaaaa
void _GLOBAL__I_allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_FelonySystem_AIFelonySystemChaseCarAllocation_AIFelonySystemChaseCarAllocation_cppJNaaaa() {
                    /* end of inlined section */
  si_0x139088(1, 0xffff);
  return;
}

// 0x13f650 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x13f650(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&_Q22AI4Game_trainCivilianJourneyArray[0]) AI__Civilian__Journey__Class();
		new ((void *)&_Q22AI4Game_trainCivilianJourneyArray[1]) AI__Civilian__Journey__Class();
		float fStack_850, fStack_84c, fStack_848, fStack_844;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[1].m_Vector)[0] = -1454.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[1].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[1].m_Vector)[2] = 2641.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[1].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[2].m_Vector)[0] = -1542.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[2].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[2].m_Vector)[2] = 2640.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[2].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[3].m_Vector)[0] = -1601.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[3].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[3].m_Vector)[2] = 2407.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[3].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[4].m_Vector)[2] = 2147.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[4].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[4].m_Vector)[0] = -1658.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[4].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[5].m_Vector)[2] = 2145.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[5].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[5].m_Vector)[0] = -1731.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[5].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[6].m_Vector)[2] = 2018.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[6].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[6].m_Vector)[0] = -1781.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[6].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[7].m_Vector)[2] = 1824.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[7].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[7].m_Vector)[0] = -1849.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[7].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[8].m_Vector)[2] = 1776.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[8].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[8].m_Vector)[0] = -1997.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[8].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[9].m_Vector)[0] = -2374.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[9].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[9].m_Vector)[2] = 1785.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[9].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[10].m_Vector)[2] = 1626.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[10].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[10].m_Vector)[0] = -2519.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[10].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xb].m_Vector)[2] = 1484.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xb].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xb].m_Vector)[0] = -2541.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xb].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xc].m_Vector)[2] = 1459.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xc].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xc].m_Vector)[0] = -2573.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xc].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xd].m_Vector)[2] = 1273.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xd].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xd].m_Vector)[0] = -2600.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xd].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xe].m_Vector)[2] = 1089.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xe].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xe].m_Vector)[0] = -2587.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xe].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xf].m_Vector)[2] = 1276.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xf].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xf].m_Vector)[0] = -2560.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0xf].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x10].m_Vector)[2] = 1087.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x10].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x10].m_Vector)[0] = -2417.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x10].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x11].m_Vector)[2] = 1000.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x11].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x11].m_Vector)[0] = -2211.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x11].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x12].m_Vector)[2] = 929.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x12].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x12].m_Vector)[0] = -2110.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x12].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x14].m_Vector)[2] = 525.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x14].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x14].m_Vector)[0] = -2000.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x14].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x15].m_Vector)[2] = 399.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x15].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x15].m_Vector)[0] = -1980.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x15].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x16].m_Vector)[2] = 620.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x16].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x16].m_Vector)[0] = -1867.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x16].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x17].m_Vector)[2] = 881.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x17].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x17].m_Vector)[0] = -1686.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x17].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x18].m_Vector)[2] = 850.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x18].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x18].m_Vector)[0] = -1586.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x18].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x19].m_Vector)[0] = -1494.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x19].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x19].m_Vector)[2] = 782.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x19].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1a].m_Vector)[2] = 707.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1a].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1a].m_Vector)[0] = -1442.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1a].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1b].m_Vector)[2] = 920.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1b].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1b].m_Vector)[0] = -1391.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1b].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1d].m_Vector)[2] = 1232.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1d].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1d].m_Vector)[0] = -1431.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1d].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1e].m_Vector)[2] = 1298.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1e].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1e].m_Vector)[0] = -1489.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1e].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1f].m_Vector)[2] = 1552.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1f].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1f].m_Vector)[0] = -1521.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1f].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x20].m_Vector)[2] = 1761.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x20].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x20].m_Vector)[0] = -1520.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x20].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0].m_Vector)[0] = -1351.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1c].m_Vector)[0] = -1392.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1c].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1c].m_Vector)[2] = 1200.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x1c].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0].m_Vector)[2] = 2640.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x22].m_Vector)[2] = 2180.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x22].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x22].m_Vector)[0] = -1524.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x22].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x23].m_Vector)[0] = -1365.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x23].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0].m_Vector)[2] = 1372.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0].m_Vector)[0] = 208.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[1].m_Vector)[0] = 211.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[1].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[1].m_Vector)[2] = 1200.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[1].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[3].m_Vector)[2] = 1109.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[3].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[3].m_Vector)[0] = 474.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[3].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[4].m_Vector)[0] = 569.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[4].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[4].m_Vector)[2] = 1106.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[4].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[5].m_Vector)[0] = 591.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[5].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[5].m_Vector)[2] = 1078.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[5].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[6].m_Vector)[2] = 1060.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[6].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[6].m_Vector)[0] = 552.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[6].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[7].m_Vector)[2] = 866.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[7].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[7].m_Vector)[0] = 485.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[7].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[8].m_Vector)[2] = 719.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[8].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[8].m_Vector)[0] = 339.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[8].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[9].m_Vector)[2] = 714.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[9].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[9].m_Vector)[0] = 151.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[9].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[10].m_Vector)[2] = 614.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[10].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[10].m_Vector)[0] = 80.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[10].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xb].m_Vector)[2] = 599.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xb].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xb].m_Vector)[0] = 181.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xb].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xc].m_Vector)[2] = 404.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xc].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xc].m_Vector)[0] = 261.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xc].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xd].m_Vector)[2] = 241.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xd].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xd].m_Vector)[0] = 136.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xd].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xe].m_Vector)[0] = 82.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xe].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xe].m_Vector)[2] = 216.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xe].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xf].m_Vector)[2] = 56.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xf].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xf].m_Vector)[0] = 95.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0xf].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x13].m_Vector)[0] = -1999.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x13].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x13].m_Vector)[2] = 782.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x13].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x11].m_Vector)[0] = 113.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x11].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x11].m_Vector)[2] = -369.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x11].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x12].m_Vector)[2] = -428.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x12].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x12].m_Vector)[0] = 158.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x12].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x10].m_Vector)[0] = 113.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x10].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x14].m_Vector)[0] = 239.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x14].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x18].m_Vector)[0] = 716.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x18].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x19].m_Vector)[0] = 760.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x19].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1a].m_Vector)[0] = 817.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1a].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[2].m_Vector)[0] = 319.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[2].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x13].m_Vector)[0] = 240.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x13].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x16].m_Vector)[0] = 398.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x16].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x21].m_Vector)[0] = -1522.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x21].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x21].m_Vector)[2] = 1988.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x21].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x23].m_Vector)[2] = 2441.0f;
		AP_F4(_Q42AI4Game2GP9NewJersey_positionArray[0x23].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[2].m_Vector)[2] = 1106.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[2].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x10].m_Vector)[2] = -174.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x10].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x13].m_Vector)[2] = -362.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x13].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x14].m_Vector)[2] = -230.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x14].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x15].m_Vector)[0] = 285.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x15].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x15].m_Vector)[2] = -175.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x15].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x16].m_Vector)[2] = -175.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x16].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x17].m_Vector)[0] = 572.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x17].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x17].m_Vector)[2] = -175.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x17].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x18].m_Vector)[2] = -147.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x18].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x19].m_Vector)[2] = -100.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x19].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1a].m_Vector)[2] = 231.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1a].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1b].m_Vector)[0] = 812.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1b].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1b].m_Vector)[2] = 594.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1b].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1c].m_Vector)[0] = 781.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1c].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1c].m_Vector)[2] = 688.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1c].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1d].m_Vector)[0] = 725.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1d].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1d].m_Vector)[2] = 700.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1d].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1e].m_Vector)[0] = 721.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1e].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1e].m_Vector)[2] = 951.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1e].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x20].m_Vector)[0] = 656.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x20].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x20].m_Vector)[2] = 1220.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x20].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1f].m_Vector)[0] = 699.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1f].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1f].m_Vector)[2] = 1202.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x1f].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x21].m_Vector)[0] = 654.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x21].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x21].m_Vector)[2] = 1292.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x21].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x22].m_Vector)[0] = 654.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x22].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x22].m_Vector)[2] = 1425.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x22].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x23].m_Vector)[0] = 654.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x23].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x23].m_Vector)[2] = 1658.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x23].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x24].m_Vector)[0] = 608.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x24].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x24].m_Vector)[2] = 1774.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x24].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x25].m_Vector)[0] = 481.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x25].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x25].m_Vector)[2] = 1774.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x25].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x26].m_Vector)[0] = 327.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x26].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x26].m_Vector)[2] = 1774.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x26].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x27].m_Vector)[0] = 274.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x27].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x27].m_Vector)[2] = 1632.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x27].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x28].m_Vector)[0] = 240.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x28].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x28].m_Vector)[2] = 1510.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x28].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x29].m_Vector)[0] = 86.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x29].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x29].m_Vector)[2] = 177.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x29].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2a].m_Vector)[0] = 74.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2a].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2a].m_Vector)[2] = 95.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2a].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0].m_Vector)[0] = 2685.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0].m_Vector)[2] = 3583.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[1].m_Vector)[0] = 2585.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[1].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[2].m_Vector)[0] = 2400.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[2].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[3].m_Vector)[0] = 2224.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[3].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[4].m_Vector)[0] = 2078.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[4].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[5].m_Vector)[0] = 1815.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[5].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[6].m_Vector)[2] = 3766.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[6].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[6].m_Vector)[0] = 1534.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[6].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[7].m_Vector)[0] = 1536.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[7].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[8].m_Vector)[0] = 1524.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[8].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[9].m_Vector)[0] = 1410.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[9].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xb].m_Vector)[0] = 1245.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xb].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xc].m_Vector)[0] = 1119.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xc].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xd].m_Vector)[0] = 956.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xd].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xe].m_Vector)[0] = 1049.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xe].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xf].m_Vector)[0] = 1409.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xf].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x10].m_Vector)[0] = 1446.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x10].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[10].m_Vector)[0] = 1245.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[10].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2c].m_Vector)[0] = 115.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2c].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2c].m_Vector)[2] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2c].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2b].m_Vector)[0] = 84.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2b].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2b].m_Vector)[2] = 1.0f;
		AP_F4(_Q42AI4Game2GP9Manhattan_positionArray[0x2b].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x12].m_Vector)[0] = 2328.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x12].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x12].m_Vector)[2] = 4116.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x12].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xf].m_Vector)[2] = 4450.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xf].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x10].m_Vector)[2] = 4374.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x10].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xe].m_Vector)[2] = 4546.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xe].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[1].m_Vector)[2] = 3584.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[1].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[2].m_Vector)[2] = 3582.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[2].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[3].m_Vector)[2] = 3593.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[3].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[4].m_Vector)[2] = 3594.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[4].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[5].m_Vector)[2] = 3670.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[5].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[7].m_Vector)[2] = 3933.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[7].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[8].m_Vector)[2] = 4013.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[8].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[9].m_Vector)[2] = 4011.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[9].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[10].m_Vector)[2] = 4075.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[10].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xb].m_Vector)[2] = 4279.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xb].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xc].m_Vector)[2] = 4400.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xc].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xd].m_Vector)[2] = 4480.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0xd].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x11].m_Vector)[0] = 1819.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x11].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x11].m_Vector)[2] = 4197.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x11].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x13].m_Vector)[0] = 2571.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x13].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x13].m_Vector)[2] = 4114.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x13].m_Vector)[3] = 1.0f;
		fStack_850 = 2481.0f; fStack_84c = 0.0f; fStack_848 = 4745.0f; fStack_844 = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x14].m_Vector)[0] = 2321.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x14].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x17].m_Vector)[0] = fStack_850;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x17].m_Vector)[1] = fStack_84c;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x17].m_Vector)[2] = fStack_848;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x17].m_Vector)[3] = fStack_844;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x15].m_Vector)[0] = 2255.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x15].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x24].m_Vector)[0] = 2915.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x24].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x16].m_Vector)[0] = 2480.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x16].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x18].m_Vector)[0] = 2539.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x18].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x19].m_Vector)[0] = 2713.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x19].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1a].m_Vector)[0] = 2859.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1a].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1b].m_Vector)[0] = 2987.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1b].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1c].m_Vector)[0] = 3117.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1c].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1d].m_Vector)[0] = 3313.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1d].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1e].m_Vector)[0] = 3211.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1e].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1f].m_Vector)[0] = 2986.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1f].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x20].m_Vector)[0] = 3008.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x20].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x27].m_Vector)[0] = 2373.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x27].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x27].m_Vector)[2] = 4863.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x27].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x14].m_Vector)[2] = 4424.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x14].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x15].m_Vector)[2] = 4825.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x15].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x16].m_Vector)[2] = 4829.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x16].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x18].m_Vector)[2] = 4690.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x18].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x19].m_Vector)[2] = 4688.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x19].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1a].m_Vector)[2] = 4689.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1a].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1b].m_Vector)[2] = 4680.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1b].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1c].m_Vector)[2] = 4686.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1c].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1d].m_Vector)[2] = 4621.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1d].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1e].m_Vector)[2] = 4544.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1e].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1f].m_Vector)[2] = 4346.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x1f].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x20].m_Vector)[2] = 4156.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x20].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x21].m_Vector)[0] = 3041.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x21].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x21].m_Vector)[2] = 3964.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x21].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x22].m_Vector)[0] = 3041.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x22].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x22].m_Vector)[2] = 3766.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x22].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x23].m_Vector)[0] = 3040.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x23].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x23].m_Vector)[2] = 3619.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x23].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x24].m_Vector)[2] = 3583.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x24].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x25].m_Vector)[0] = 2748.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x25].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x25].m_Vector)[2] = 3583.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x25].m_Vector)[3] = 1.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x26].m_Vector)[0] = 2426.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x26].m_Vector)[1] = 0.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x26].m_Vector)[2] = 4863.0f;
		AP_F4(_Q42AI4Game2GP8Brooklyn_positionArray[0x26].m_Vector)[3] = 1.0f;
	}
}


// 0x1410c0 _GLOBAL_$I$z__Projects_Driver4_Ai_Game_AIGame.cppTCaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Game_AIGame_cppTCaaaa() {
                    /* end of inlined section */
  si_0x13f650(1, 0xffff);
  return;
}

// 0x148020 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x148020(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
	}
}


// 0x148418 _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_Character_AICopCharacter.cppFGaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Cop_Character_AICopCharacter_cppFGaaaa() {
                    /* end of inlined section */
  si_0x148020(1, 0xffff);
  return;
}

// 0x148c08 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x148c08(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
	}
}


// 0x148f90 _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_Felon_AICopFelon.cpp9Aaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Cop_Felon_AICopFelon_cpp9Aaaaa() {
                    /* end of inlined section */
  si_0x148c08(1, 0xffff);
  return;
}

// 0x14b850 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x14b850(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4TailRotorOffset.m_Vector)[0] = 0.286452f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4TailRotorOffset.m_Vector)[1] = 0.750164f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4WeaponOffset.m_Vector)[0] = 0.0f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4WeaponOffset.m_Vector)[1] = -1.36871f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4SpotLightOffset.m_Vector)[0] = 0.0f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4SpotLightOffset.m_Vector)[1] = -1.756239f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4EngineSmokeOffset.m_Vector)[0] = -0.00725082f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4EngineSmokeOffset.m_Vector)[1] = -0.404941f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4MainRotorOffset.m_Vector)[0] = -0.004776f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4MainRotorOffset.m_Vector)[1] = 2.96631f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4TailRotorOffset.m_Vector)[0] = -0.259145f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4TailRotorOffset.m_Vector)[1] = 2.23835f;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4MainRotorOffset.m_Vector)[0] = 0.0f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4MainRotorOffset.m_Vector)[1] = 1.87031f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4MainRotorOffset.m_Vector)[2] = 0.452065f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4MainRotorOffset.m_Vector)[3] = 0.0f;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4TailRotorOffset.m_Vector)[2] = -6.28914f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4TailRotorOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4WeaponOffset.m_Vector)[2] = 2.8479f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4WeaponOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4SpotLightOffset.m_Vector)[2] = 2.249344f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4SpotLightOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4EngineSmokeOffset.m_Vector)[2] = -2.35407f;
		AP_F4(_Q42d46assets6gadget13HelicopterNow_v4EngineSmokeOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4MainRotorOffset.m_Vector)[2] = 1.00737f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4MainRotorOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4TailRotorOffset.m_Vector)[2] = -5.76109f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4TailRotorOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4WeaponOffset.m_Vector)[0] = 2.50244e-05f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4WeaponOffset.m_Vector)[1] = 0.398529f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4WeaponOffset.m_Vector)[2] = 3.08122f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4WeaponOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4SpotLightOffset.m_Vector)[0] = 0.000787353f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4SpotLightOffset.m_Vector)[1] = 0.0246587f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4SpotLightOffset.m_Vector)[2] = 1.76032f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4SpotLightOffset.m_Vector)[3] = 0.0f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4EngineSmokeOffset.m_Vector)[0] = 0.0321222f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4EngineSmokeOffset.m_Vector)[1] = 0.795174f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4EngineSmokeOffset.m_Vector)[2] = 0.193185f;
		AP_F4(_Q42d46assets6gadget14HelicopterThen_v4EngineSmokeOffset.m_Vector)[3] = 0.0f;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIHelicopterClass__AIHelicopterClass__19___Create, EFactoryType_Helicopter);
		hamster__cage_detail__RegisterCagedType(ECageType_Helicopter, sizeof(AIHelicopterClass), alignof(AIHelicopterClass) > 0x10 ? alignof(AIHelicopterClass) : 0x10); // PS2: 0x1d0, 0x10 (PS2 sizeof)
	}
}


// 0x14bf98 _GLOBAL_$I$z__Projects_Driver4_Ai_AIHelicopter_AIHelicopter.cppbJaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_AIHelicopter_AIHelicopter_cppbJaaaa() {
                    /* end of inlined section */
  si_0x14b850(1, 0xffff);
  return;
}

// 0x156f60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x156f60(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AIPedestrianManager__AIPedestrianManager___Create, ESingletonType_AIPedestrianManager);
		hamster__RegisterObject(hamster__CCagedObjectCreator_ChamferArc__ChamferArc__7___Create, EFactoryType_CurveSegment);
		hamster__cage_detail__RegisterCagedType(ECageType_CurveSegment, sizeof(ChamferArc), alignof(ChamferArc) > 0x10 ? alignof(ChamferArc) : 0x10); // PS2: 0x50, 0x10 (PS2 sizeof)
		hamster__RegisterObject(hamster__CCagedObjectCreator_StraightSection__StraightSection__8___Create, EFactoryType_StraightSegment);
		hamster__cage_detail__RegisterCagedType(ECageType_StraightSegment, sizeof(StraightSection), alignof(StraightSection) > 0x10 ? alignof(StraightSection) : 0x10); // PS2: 0x40, 0x10 (PS2 sizeof)
		hamster__RegisterObject(hamster__CCagedObjectCreator_GenericPavementWrapper__GenericPavementWrapper__9___Create, EFactoryType_GenericPavement);
		hamster__cage_detail__RegisterCagedType(ECageType_GenericPavement, sizeof(GenericPavementWrapper), alignof(GenericPavementWrapper) > 4 ? alignof(GenericPavementWrapper) : 4); // PS2: 0x1c, 4 (PS2 sizeof)
	}
}


// 0x157778 _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianManager.cppzHaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianManager_cppzHaaaa() {
                    /* end of inlined section */
  si_0x156f60(1, 0xffff);
  return;
}

// 0x158780 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x158780(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_PersonalityClass__PersonalityClass___Create, ESingletonType_AIPersonalityManager);
	}
}


// 0x1588d8 _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianState.cppFHaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianState_cppFHaaaa() {
                    /* end of inlined section */
  si_0x158780(1, 0xffff);
  return;
}

// 0x15bf18 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15bf18(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		INVALID_ATTRACTOR_HANDLE.m_element = nullptr;
		INVALID_ATTRACTOR_HANDLE.m_issue = 0;
	}
}


// 0x15c000 _GLOBAL_$I$z__Projects_Driver4_Attractor_AttractorDynamicMap.cppWFaaaa
void _GLOBAL__I_z__Projects_Driver4_Attractor_AttractorDynamicMap_cppWFaaaa() {
                    /* end of inlined section */
  si_0x15bf18(1, 0xffff);
  return;
}

// 0x15c558 _GLOBAL_$I$z__Projects_Driver4_Attractor_AttractorManager.cppaJaaaa
void _GLOBAL__I_z__Projects_Driver4_Attractor_AttractorManager_cppaJaaaa() {
                    /* end of inlined section */
  si_0x15c3f0(1, 0xffff);
  return;
}

// 0x15e4f8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15e4f8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		new ((void *)&_10CChunkFile_m_cFileChunker) CFileChunker();
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CDataManager__IDataManager___Create, ESingletonType_DataManager);
	}
}


// 0x15eaa0 _GLOBAL_$I$z__Projects_Driver4_Data_CDataManager.cpp8Kaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_CDataManager_cpp8Kaaaa() {
                    /* end of inlined section */
  si_0x15e4f8(1, 0xffff);
  return;
}

// 0x164360 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x164360(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		g_CSpooledVehicleSoundModuleList.m_vModules.m_size = 0;
	}
}


// 0x164448 _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModuleList.cppOAaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModuleList_cppOAaaaa() {
                    /* end of inlined section */
  si_0x164360(1, 0xffff);
  return;
}

// 0x16e170 _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Game.cppwJaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CState_Game_cppwJaaaa() {
                    /* end of inlined section */
  si_0x16e0e0(1, 0xffff);
  return;
}

// 0x170408 _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Spooling.cppxRaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CState_Spooling_cppxRaaaa() {
                    /* end of inlined section */
  si_0x170398(1, 0xffff);
  return;
}

// 0x170d60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x170d60(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameState_Retry__IState___Create, EStateType_GameRetry);
	}
}


// 0x170eb0 _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_retry.cpp4Daaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_gamestate_retry_cpp4Daaaa() {
                    /* end of inlined section */
  si_0x170d60(1, 0xffff);
  return;
}

// 0x17e678 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x17e678(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		_12garage_store_piModVehicle.m_pPointer = nullptr;
		_12garage_store_modprops.SetDefaults();
		// PS2 vptr store (C++ sets the vptr of the global): _12garage_store_shortstop.__vtable = (cCatchModVehicleDeletion__vtable *)garage_store__cCatchModVehicleDeletion_virtual_table;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameState_VEdit__IState___Create, EStateType_VEdit);
	}
}


// 0x17ef68 _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_vedit.cpphGaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_gamestate_vedit_cpphGaaaa() {
                    /* end of inlined section */
  si_0x17e678(1, 0xffff);
  return;
}

// 0x17f318 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x17f318(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		g_buildInfo.m_buildInfo.m_end.prev = &g_buildInfo.m_buildInfo.m_end;
		g_buildInfo.m_buildInfo.m_allocator.m_num_freed = 0;
		g_buildInfo.m_buildInfo.m_allocator.m_size = 0;
		g_buildInfo.m_buildInfo.m_allocator.m_next_free = (fixed_list_node_pointers *)&g_buildInfo.m_buildInfo.m_allocator.m_array[0];
		g_buildInfo.m_buildInfo.m_end.next = &g_buildInfo.m_buildInfo.m_end;
	}
}


// 0x17f3d8 _GLOBAL_$I$z__Projects_Driver4_InitialisationData_BuildInfo.cppxFaaaa
void _GLOBAL__I_z__Projects_Driver4_InitialisationData_BuildInfo_cppxFaaaa() {
                    /* end of inlined section */
  si_0x17f318(1, 0xffff);
  return;
}

// 0x180458 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x180458(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&gs_LevelList) CLevelList();
	}
}


// 0x180900 _GLOBAL_$I$z__Projects_Driver4_InitialisationData_LevelList.cpprtaaaa
void _GLOBAL__I_z__Projects_Driver4_InitialisationData_LevelList_cpprtaaaa() {
                    /* end of inlined section */
  si_0x180458(1, 0xffff);
  return;
}

// 0x182490 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x182490(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCollisionWatchList__CCollisionWatchList___Create, ESingletonType_CollisionWatchList);
	}
}


// 0x1824e0 _GLOBAL_$I$z__Projects_Driver4_Life_CollisionWatchList.cpp8Laaaa
void _GLOBAL__I_z__Projects_Driver4_Life_CollisionWatchList_cpp8Laaaa() {
                    /* end of inlined section */
  si_0x182490(1, 0xffff);
  return;
}

// 0x183db0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x183db0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CDependencyList__CDependencyList__42___Create, EFactoryType_DependencyList);
		hamster__cage_detail__RegisterCagedType(ECageType_DependencyList, sizeof(CDependencyList), alignof(CDependencyList) > 0x10 ? alignof(CDependencyList) : 0x10); // PS2: 0xe0, 0x10 (PS2 sizeof)
	}
}


// 0x184170 _GLOBAL_$I$z__Projects_Driver4_Life_DependencyList.cppdNaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_DependencyList_cppdNaaaa() {
                    /* end of inlined section */
  si_0x183db0(1, 0xffff);
  return;
}

// 0x187b20 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x187b20(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&g_lifeInstances) CLifeInstances();
	}
}


// 0x187e58 _GLOBAL_$I$z__Projects_Driver4_Life_LifeInstances.cppoSaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeInstances_cppoSaaaa() {
                    /* end of inlined section */
  si_0x187b20(1, 0xffff);
  return;
}

// 0x18c538 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18c538(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSystem__CLifeSystem___Create, ESingletonType_LifeSystem);
	}
}


// 0x18c848 _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystem.cpphHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeSystem_cpphHaaaa() {
                    /* end of inlined section */
  si_0x18c538(1, 0xffff);
  return;
}

// 0x1a3280 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorCollection.cppapaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_ActorCollection_cppapaaaa() {
                    /* end of inlined section */
  si_0x1a3240(1, 0xffff);
  return;
}

// 0x1a3e28 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a3e28(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeEntityManager__CLifeEntityManager___Create, ESingletonType_LifeEntityManager);
	}
}


// 0x1a3f70 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_LifeEntityManager.cppDQaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_LifeEntityManager_cppDQaaaa() {
                    /* end of inlined section */
  si_0x1a3e28(1, 0xffff);
  return;
}

// 0x1a52b8 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NodeCollection.cppRJaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_NodeCollection_cppRJaaaa() {
                    /* end of inlined section */
  si_0x1a5250(1, 0xffff);
  return;
}

// 0x1a6478 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a6478(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifePermanentSoundBankTable__CLifePermanentSoundBankTable___Create, EFactoryType_LifePermanentSoundBankTable);
	}
}


// 0x1a64a8 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_PermanentSoundBankTable.cppsKaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_PermanentSoundBankTable_cppsKaaaa() {
                    /* end of inlined section */
  si_0x1a6478(1, 0xffff);
  return;
}

// 0x1c47b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c47b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_IGCS__ILifeNode__38___Create, EFactoryType_LifeNode_IGCS);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_IGCS), alignof(CLifeNode_IGCS) > 8 ? alignof(CLifeNode_IGCS) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c4a40 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_Igcs_LifeNode_IGCS.cppVpaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Progression_Igcs_LifeNode_IGCS_cppVpaaaa() {
                    /* end of inlined section */
  si_0x1c47b8(1, 0xffff);
  return;
}

// 0x1c5d50 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c5d50(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_ObjectiveControl__ILifeNode__38___Create, EFactoryType_LifeNode_ObjectiveControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_ObjectiveControl), alignof(CLifeNode_ObjectiveControl) > 0x10 ? alignof(CLifeNode_ObjectiveControl) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1c5e28 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Objective_LifeNode_ObjectiveControl.cpp3Gaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Objective_LifeNode_ObjectiveControl_cpp3Gaaaa() {
                    /* end of inlined section */
  si_0x1c5d50(1, 0xffff);
  return;
}

// 0x1cc3a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cc3a0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSceneData__CLifeSceneData___Create, EFactoryType_LifeSceneData);
	}
}


// 0x1cc3e0 _GLOBAL_$I$z__Projects_Driver4_Life_Data_LifeSceneData.cppaHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Data_LifeSceneData_cppaHaaaa() {
                    /* end of inlined section */
  si_0x1cc3a0(1, 0xffff);
  return;
}

// 0x1d18a8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d18a8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_LifeAcquirableVehicleManagerClass__LifeAcquirableVehicleManagerClass___Create, ESingletonType_lifeAcquirableVehicleManager);
	}
}


// 0x1d1930 _GLOBAL_$I$create_node__Q22rit9singleton1Z19SLifeEventDebuggingz__Projects_Driver4_Life_AcquirableVehicleManager_lifeAcquirableVehicleManager.cppqDaaaa
void _GLOBAL__I_create_node__Q22rit9singleton1Z19SLifeEventDebuggingz__Projects_Driver4_Life_AcquirableVehicleManager_lifeAcquirableVehicleManager_cppqDaaaa() {
                    /* end of inlined section */
  si_0x1d18a8(1, 0xffff);
  return;
}

// 0x1d9b28 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Frontend.cppyIaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_Frontend_cppyIaaaa() {
                    /* end of inlined section */
  si_0x1d9ad8(1, 0xffff);
  return;
}

// 0x1da848 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Main.cppYGaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_Main_cppYGaaaa() {
                    /* end of inlined section */
  si_0x1da818(1, 0xffff);
  return;
}

// 0x2193b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x21a398 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21a398(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSimulation__ISimulation___Create, ESingletonType_Simulation);
	}
}


// 0x21a4d8 _GLOBAL_$I$z__Projects_Driver4_Simulation_CSimulation.cppqCaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_CSimulation_cppqCaaaa() {
                    /* end of inlined section */
  si_0x21a398(1, 0xffff);
  return;
}

// 0x232818 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x232818(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCharacterCategoryManager__CCharacterCategoryManager___Create, ESingletonType_CharacterCategoryManager);
		for (int i = 0; i < 7; i++) new ((void *)&_25CCharacterCategoryManager_m_a_animGeneric[i]) HAnimClip();
	}
}


// 0x232fb0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterCategoryManager.cppfDaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_CCharacterCategoryManager_cppfDaaaa() {
                    /* end of inlined section */
  si_0x232818(1, 0xffff);
  return;
}

// 0x238998 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x238998(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		_19CCharacterRendering_Static_p_Speedup.m_pPointer = nullptr;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// (empty nested element-constructor loops in the PS2 code: trivial constructors)
	}
}


// 0x238c08 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterRendering.cppUzaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_CCharacterRendering_cppUzaaaa() {
                    /* end of inlined section */
  si_0x238998(1, 0xffff);
  return;
}

// 0x270078 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x270078(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTerrainSearch__CTerrainSearch___Create, ESingletonType_TerrainSearch);
	}
}


// 0x270200 _GLOBAL_$I$z__Projects_Driver4_Simulation_Terrain_CTerrainSearch.cppCdaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Terrain_CTerrainSearch_cppCdaaaa() {
                    /* end of inlined section */
  si_0x270078(1, 0xffff);
  return;
}

// 0x276168 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x276168(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_Ckillkillkill__Ikillkillkill___Create, ESingletonType_killkillkill);
	}
}


// 0x276428 _GLOBAL_$I$z__Projects_Driver4_Simulation_Shooting_killkillkill.cppCIaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Shooting_killkillkill_cppCIaaaa() {
                    /* end of inlined section */
  si_0x276168(1, 0xffff);
  return;
}

// 0x27b020 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x27b020(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_PropManager__PropManager___Create, ESingletonType_PropManager);
		_4prop_InvalidHandle.m_runtime_prop = nullptr;
		_4prop_InvalidHandle.m_issue_number = 0;
	}
}


// 0x27b360 _GLOBAL_$I$z__Projects_Driver4_Simulation_Prop_PropManager.cppcBaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Prop_PropManager_cppcBaaaa() {
                    /* end of inlined section */
  si_0x27b020(1, 0xffff);
  return;
}

// 0x27e100 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x27e100(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		new ((void *)&_8fragment_g_grenade_prim) PHprimitive(fragment__MakeGrenadePrimitive()); // hidden result pointer = &g_grenade_prim itself (C++17 elision: unwritten bytes keep their value, as on PS2)
	}
}


// 0x27e1a0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Grenade.cppiBaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Fragments_Types_Grenade_cppiBaaaa() {
                    /* end of inlined section */
  si_0x27e100(1, 0xffff);
  return;
}

// 0x27f140 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x27f140(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// PS2 vptr store (C++ sets the vptr of the global): g_post_collision_CB_handler.__vtable = (IPostCollisionCallBack__vtable *)FragmentCBHandler__IPostCollisionCallBack_virtual_table;
		// PS2 vptr store (C++ sets the vptr of the global): g_post_collision_CB_handler.__vtable = (FragmentCBHandler__vtable *)FragmentCBHandler_virtual_table;
	}
}


// 0x27f330 _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Physical.cppnNaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Fragments_Types_Physical_cppnNaaaa() {
                    /* end of inlined section */
  si_0x27f140(1, 0xffff);
  return;
}

// 0x2887f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x28a398 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x28a398(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameRepository__IGameRepository___Create, ESingletonType_GameRepository);
	}
}


// 0x28a3c8 _GLOBAL_$I$z__Projects_Driver4_Source_CGameRepository.cppmCaaaa
void _GLOBAL__I_z__Projects_Driver4_Source_CGameRepository_cppmCaaaa() {
                    /* end of inlined section */
  si_0x28a398(1, 0xffff);
  return;
}

// 0x28f390 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x290ef0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x2960f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2960f0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SpoolManager__SpoolManager___Create, ESingletonType_SpoolManager);
	}
}


// 0x296c10 _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolManager.cppL8aaaa
void _GLOBAL__I_z__Projects_Driver4_Spooling_SpoolManager_cppL8aaaa() {
                    /* end of inlined section */
  si_0x2960f0(1, 0xffff);
  return;
}

// 0x2a4b60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2a4b60(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CWipeManager__CWipeManager___Create, ESingletonType_WipeManager);
	}
}


// 0x2a4d00 _GLOBAL_$I$z__Projects_Driver4_Wipes_CWipeManager.cppXRaaaa
void _GLOBAL__I_z__Projects_Driver4_Wipes_CWipeManager_cppXRaaaa() {
                    /* end of inlined section */
  si_0x2a4b60(1, 0xffff);
  return;
}

// 0x2b6968 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2b6968(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CChunkBuffer__IChunkBuffer___Create, EFactoryType_ChunkBuffer);
	}
}


// 0x2b7340 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_FileChunker_Source_FileChunker.cppVwaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_FileChunker_Source_FileChunker_cppVwaaaa() {
                    /* end of inlined section */
  si_0x2b6968(1, 0xffff);
  return;
}

// 0x2f6f90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2f6f90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[1] = 1.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[0] = -0.1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[1] = 0.95;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[1] = 1.3;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Standing.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[1] = 0.6;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Crouched.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_Seated.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[1] = 0.2;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: TargetPositionOffset_DeadOnFloor.m_Vector[3] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVehicle__IVehicle___Create, EFactoryType_Vehicle);
	}
}


// 0x2f86d8 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicle.cppFNaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicle_cppFNaaaa() {
                    /* end of inlined section */
  si_0x2f6f90(1, 0xffff);
  return;
}

// 0x30efd0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x30efd0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_allocator.m_num_freed = 0;
		_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_end.prev = &_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_end;
		_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_allocator.m_size = 0;
		_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_allocator.m_next_free = (fixed_list_node_pointers *)&_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList;
		_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_end.next = &_Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList.m_end;
	}
}


// 0x30f168 _GLOBAL_$I$z__Projects_Ai_Dev_Ai_Road_Lane_Junction_AIRoadLaneJunction.cppJMaaaa
void _GLOBAL__I_z__Projects_Ai_Dev_Ai_Road_Lane_Junction_AIRoadLaneJunction_cppJMaaaa() {
                    /* end of inlined section */
  si_0x30efd0(1, 0xffff);
  return;
}

// 0x38f8f8 void fuz::memory_op::resolve_trivial<false>::destruct_iterator_range<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >
void void_fuz__memory_op__resolve_trivial_false___destruct_iterator_range_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____(struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from, struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderCellMapPortalClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// PS2: each element's destructor is the nested fixed_list's destructor, which only walks its nodes.
	while (from.debug.ptr != to.debug.ptr) {
		fixed_list_node_pointers *next = from.debug.ptr->next;
		fixed_list_node_pointers *nested_end = &from.debug.data->value.m_PortalStateList.m_end;
		if (nested_end->next != nested_end) {
			for (fixed_list_node_pointers *p = nested_end->next->next; p != nested_end; p = p->next) {
			}
		}
		from.debug.ptr = next;
	}
}

// 0x3b2830 void fuz::memory_op::resolve_trivial<false>::destruct_iterator_range<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >
void void_fuz__memory_op__resolve_trivial_false___destruct_iterator_range_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class__5__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____(struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from, struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// PS2: each element's destructor is the nested fixed_list's destructor, which only walks its nodes.
	while (from.debug.ptr != to.debug.ptr) {
		fixed_list_node_pointers *next = from.debug.ptr->next;
		fixed_list_node_pointers *nested_end = &from.debug.data->value.m_characterDataList.m_end;
		if (nested_end->next != nested_end) {
			for (fixed_list_node_pointers *p = nested_end->next->next; p != nested_end; p = p->next) {
			}
		}
		from.debug.ptr = next;
	}
}

