// STATUS: PORTED (per-TU static inits = si_0xADDR helpers; RegisterCagedType gets PC sizeof/alignof) untested: 0x1656c0 0x165f60 0x166238(tester: reference result without an object)
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


// moved here from other/SDK/fuz/fuz/container/aligned_array_generator.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x165360(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SpooledSoundManager__SpooledSoundManager___Create, ESingletonType_SpooledSoundManager);
	}
}

// moved here from other/SDK/fuz/fuz/container/memory_op.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x28f390(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SpoolableResourceManager__SpoolableResourceManager___Create, ESingletonType_SpoolableResourceManager);
	}
}

// moved here from other/SDK/fuz/fuz/container/memory_op.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x2887f0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_LitterManager__LitterManager___Create, ESingletonType_LitterManager);
	}
}

// moved here from other/SDK/fuz/fuz/container/memory_op.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x290ef0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SpoolDataFactory__SpoolDataFactory___Create, ESingletonType_SpoolDataFactory);
	}
}

// moved here from other/SDK/fuz/fuz/container/aligned_array_generator.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x165d48(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_ProjectedMeshDataModule__ProjectedMeshDataModule___Create, EFactoryType_ProjectedMeshDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_ProjectedMeshDataManager__ProjectedMeshDataManager___Create, ESingletonType_ProjectedMeshDataManager);
	}
}

// moved here from other/SDK/fuz/fuz/container/memory_op.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x2193b8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CParticleEffectManager__CParticleEffectManager___Create, ESingletonType_ParticleEffectManager);
	}
}

// moved here from other/SDK/fuz/fuz/container/aligned_array_generator.hpp (the PS2 copy lives there; its caller is in this file)
void si_0x1660c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CWorldObjectReferencing__CWorldObjectReferencing___Create, ESingletonType_WorldObjectReferencingHandler);
	}
}

// 0x108528 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x108528(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		AP_F4(ShootPositionOffset_Standing.m_Vector)[0] = -0.1f;
		AP_F4(ShootPositionOffset_Standing.m_Vector)[1] = 1.7f;
		AP_F4(ShootPositionOffset_Standing.m_Vector)[2] = 0.0f;
		AP_F4(ShootPositionOffset_Standing.m_Vector)[3] = 0.0f;
		AP_F4(ShootPositionOffset_Crouched.m_Vector)[0] = -0.1f;
		AP_F4(ShootPositionOffset_Crouched.m_Vector)[1] = 0.95f;
		AP_F4(ShootPositionOffset_Crouched.m_Vector)[2] = 0.0f;
		AP_F4(ShootPositionOffset_Crouched.m_Vector)[3] = 0.0f;
		AP_F4(TargetPositionOffset_Standing.m_Vector)[0] = 0.0f;
		AP_F4(TargetPositionOffset_Standing.m_Vector)[1] = 1.3f;
		AP_F4(TargetPositionOffset_Standing.m_Vector)[2] = 0.0f;
		AP_F4(TargetPositionOffset_Standing.m_Vector)[3] = 0.0f;
		AP_F4(TargetPositionOffset_Crouched.m_Vector)[0] = 0.0f;
		AP_F4(TargetPositionOffset_Crouched.m_Vector)[1] = 0.6f;
		AP_F4(TargetPositionOffset_Crouched.m_Vector)[2] = 0.0f;
		AP_F4(TargetPositionOffset_Crouched.m_Vector)[3] = 0.0f;
		AP_F4(TargetPositionOffset_Seated.m_Vector)[0] = 0.0f;
		AP_F4(TargetPositionOffset_Seated.m_Vector)[1] = 0.7f;
		AP_F4(TargetPositionOffset_Seated.m_Vector)[2] = 0.0f;
		AP_F4(TargetPositionOffset_Seated.m_Vector)[3] = 0.0f;
		AP_F4(TargetPositionOffset_DeadOnFloor.m_Vector)[0] = 0.0f;
		AP_F4(TargetPositionOffset_DeadOnFloor.m_Vector)[1] = 0.2f;
		AP_F4(TargetPositionOffset_DeadOnFloor.m_Vector)[2] = 0.0f;
		AP_F4(TargetPositionOffset_DeadOnFloor.m_Vector)[3] = 0.0f;
		AP_F4(ShootPositionOffset_Seated.m_Vector)[0] = 0.0f;
		AP_F4(ShootPositionOffset_Seated.m_Vector)[1] = 0.7f;
		AP_F4(ShootPositionOffset_Seated.m_Vector)[2] = 0.0f;
		AP_F4(ShootPositionOffset_Seated.m_Vector)[3] = 0.0f;
		_12GadgetLookup_PI_HANDLE_INVALID.handle_m = 0xffff; // sh -1 via $gp
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AICivilianCarManagerClass__AICivilianCarManagerClass___Create, ESingletonType_AICivilianCarManager);
	}
}


// 0x108848 _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_Manager_AICivilianCarManager.cpppOaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Civilian_Car_Manager_AICivilianCarManager_cpppOaaaa() {
                    /* end of inlined section */
  si_0x108528(1, 0xffff);
  return;
}

// 0x108f30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x108f30(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		previousSpoolCentrePosition.m_Vector.v[0] = 0.0f; previousSpoolCentrePosition.m_Vector.v[1] = 0.0f;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AICivilianRoadMapClass__AICivilianRoadMapClass___Create, ESingletonType_AICivilianRoadMap);
	}
}


// 0x109228 _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_RoadMap_AICivilianRoadMap.cpp7Iaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Civilian_RoadMap_AICivilianRoadMap_cpp7Iaaaa() {
                    /* end of inlined section */
  si_0x108f30(1, 0xffff);
  return;
}

// 0x113f40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x113f40(int __initialize_p, int __priority) {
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
	}
}


// 0x1141f0 _GLOBAL_$I$z__Projects_Driver4_Ai_Manager_Character_AIManagerCharacter.cppwyaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Manager_Character_AIManagerCharacter_cppwyaaaa() {
                    /* end of inlined section */
  si_0x113f40(1, 0xffff);
  return;
}

// 0x11c7f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x11c7f0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_AICopCarAIClass__AICopCarAIClass__13___Create, EFactoryType_Behaviour_CopCarAI);
		hamster__cage_detail__RegisterCagedType(ECageType_CopCarAI, sizeof(AICopCarAIClass), alignof(AICopCarAIClass) > 4 ? alignof(AICopCarAIClass) : 4); // PS2: 0x8228, 4 (PS2 sizeof)
	}
}


// 0x11ca60 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAI_AICopCarAI.cpp8yaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAI_AICopCarAI_cpp8yaaaa() {
                    /* end of inlined section */
  si_0x11c7f0(1, 0xffff);
  return;
}

// 0x11dd38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x11dd38(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_AICopCarAIManagerClass__ICopCarAIManager__11___Create, ESingletonType_CopCarAIManager);
		hamster__cage_detail__RegisterCagedType(ECageType_CopCarAIManager, sizeof(AICopCarAIManagerClass), alignof(AICopCarAIManagerClass) > 4 ? alignof(AICopCarAIManagerClass) : 4); // PS2: 0x13030, 4 (PS2 sizeof)
	}
}


// 0x11e4e8 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManager.cppsQaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManager_cppsQaaaa() {
                    /* end of inlined section */
  si_0x11dd38(1, 0xffff);
  return;
}

// 0x11f1a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x11f1a0(int __initialize_p, int __priority) {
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


// 0x11f7b0 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseManager_AICopCarAIManagerChaseManager.cppdCaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseManager_AICopCarAIManagerChaseManager_cppdCaaaa() {
                    /* end of inlined section */
  si_0x11f1a0(1, 0xffff);
  return;
}

// 0x11fa08 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x11fa08(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIChaseTargetClass__AIChaseTargetClass__15___Create, EFactoryType_ChaseTarget);
		hamster__cage_detail__RegisterCagedType(ECageType_ChaseTarget, sizeof(AIChaseTargetClass), alignof(AIChaseTargetClass) > 0x10 ? alignof(AIChaseTargetClass) : 0x10); // PS2: 0x30, 0x10 (PS2 sizeof)
	}
}


// 0x11fc00 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseTarget_AICopCarAIManagerChaseTarget.cpp2Aaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseTarget_AICopCarAIManagerChaseTarget_cpp2Aaaaa() {
                    /* end of inlined section */
  si_0x11fa08(1, 0xffff);
  return;
}

// 0x11fc20 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x11fc20(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIChasePursuerClass__AIChasePursuerClass__17___Create, EFactoryType_ChasePursuer);
		hamster__cage_detail__RegisterCagedType(ECageType_ChasePursuer, sizeof(AIChasePursuerClass), alignof(AIChasePursuerClass) > 4 ? alignof(AIChasePursuerClass) : 4); // PS2: 0x40, 4 (PS2 sizeof)
	}
}


// 0x11fd68 _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChasePursuer_AICopCarAIManagerChasePursuer.cppeGaaaa
void _GLOBAL__I_allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChasePursuer_AICopCarAIManagerChasePursuer_cppeGaaaa() {
                    /* end of inlined section */
  si_0x11fc20(1, 0xffff);
  return;
}

// 0x11fd88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x11fd88(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIChaseAntiTargetClass__AIChaseAntiTargetClass__16___Create, EFactoryType_ChaseAntiTarget);
		hamster__cage_detail__RegisterCagedType(ECageType_ChaseAntiTarget, sizeof(AIChaseAntiTargetClass), alignof(AIChaseAntiTargetClass) > 0x10 ? alignof(AIChaseAntiTargetClass) : 0x10); // PS2: 0x30, 0x10 (PS2 sizeof)
	}
}


// 0x11fec0 _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseAntiTarget_AICopCarAIManagerChaseAntiTarget.cppZFaaaa
void _GLOBAL__I_allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseAntiTarget_AICopCarAIManagerChaseAntiTarget_cppZFaaaa() {
                    /* end of inlined section */
  si_0x11fd88(1, 0xffff);
  return;
}

// 0x128890 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x128890(int __initialize_p, int __priority) {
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
	}
}


// 0x128ab0 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchMicroPathFinder_AISearchMicroPathFinder.cppXCaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AISearchMicroPathFinder_AISearchMicroPathFinder_cppXCaaaa() {
                    /* end of inlined section */
  si_0x128890(1, 0xffff);
  return;
}

// 0x137e48 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x137e48(int __initialize_p, int __priority) {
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
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[2].m_ui8MinimumFelonyValue = 0x0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0].m_ui32FelonyStatusToggleTimerLimitOff = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0].m_ui8MaximumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[1].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[1].m_ui32FelonyStatusToggleTimerLimitOff = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[1].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[1].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[1].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[1].m_ui8MaximumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[2].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[2].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[2].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[2].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[2].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[3].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[3].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[3].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[3].m_ui8MinimumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[3].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[3].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[4].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[4].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[4].m_ui8MinimumFelonyValue = '#';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[4].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[6].m_ui8MaximumFelonyValue = 'P';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[4].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[7].m_ui8MaximumFelonyValue = '<';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[4].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[5].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[5].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[5].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[5].m_ui8MinimumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[5].m_ui8IncrementFelonyValue = 0x14;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[5].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[6].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[6].m_ui32FelonyStatusToggleTimerLimitOff = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[6].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[6].m_ui8MinimumFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[6].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[7].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[7].m_ui32FelonyStatusToggleTimerLimitOff = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[7].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[7].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[7].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[8].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[8].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[8].m_ui32FelonyStatusReOffendTimerLimit = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[8].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[8].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[8].m_ui8MaximumFelonyValue = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[9].m_ui32FelonyStatusToggleTimerLimitOn = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[9].m_ui32FelonyStatusToggleTimerLimitOff = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[9].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[9].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[9].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[9].m_ui8MaximumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xf].m_ui32FelonyStatusToggleTimerLimitOn = 300;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[10].m_ui32FelonyStatusToggleTimerLimitOn = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xd].m_ui32FelonyStatusToggleTimerLimitOff = 0x3c;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xe].m_ui8MaximumFelonyValue = '<';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[10].m_ui32FelonyStatusToggleTimerLimitOff = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[10].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[10].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[10].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[10].m_ui8MaximumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xb].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xb].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xb].m_ui32FelonyStatusReOffendTimerLimit = 0x69780;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xb].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xb].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xb].m_ui8MaximumFelonyValue = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xc].m_ui32FelonyStatusToggleTimerLimitOn = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xc].m_ui32FelonyStatusToggleTimerLimitOff = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xc].m_ui32FelonyStatusReOffendTimerLimit = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xc].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xc].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xc].m_ui8MaximumFelonyValue = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xd].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xd].m_ui32FelonyStatusReOffendTimerLimit = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xd].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xd].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xd].m_ui8MaximumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xe].m_ui32FelonyStatusToggleTimerLimitOn = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xe].m_ui32FelonyStatusToggleTimerLimitOff = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xe].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xe].m_ui8MinimumFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xe].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xf].m_ui32FelonyStatusToggleTimerLimitOff = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xf].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xf].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0x10].m_ui8IncrementFelonyValue = 0x01;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0x10].m_ui8MaximumFelonyValue = 0x14;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xf].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0xf].m_ui8MaximumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0x10].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0x10].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0x10].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemVehicleFelonyDataClassArray[0x10].m_ui8MinimumFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[2].m_ui8MaximumFelonyValue = '<';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[3].m_ui8MaximumFelonyValue = '<';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0].m_ui32FelonyStatusReOffendTimerLimit = 0x69780;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0].m_ui8IncrementFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0].m_ui8MaximumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[1].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[1].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[1].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[1].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[1].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[1].m_ui8MaximumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[2].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[2].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[2].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[2].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[2].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[3].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[3].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[3].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[3].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[3].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[4].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[4].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[5].m_ui8MaximumFelonyValue = 'P';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[6].m_ui8MinimumFelonyValue = '#';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[4].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[4].m_ui8MinimumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[4].m_ui8IncrementFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[4].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[5].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[5].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[5].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[5].m_ui8MinimumFelonyValue = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[5].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[6].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[6].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[6].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[6].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[6].m_ui8MaximumFelonyValue = 'Z';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[7].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[7].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[7].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[7].m_ui8MinimumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[7].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[7].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[8].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[8].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[8].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[8].m_ui8MinimumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[8].m_ui8IncrementFelonyValue = 0x14;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[8].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[9].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[9].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[9].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[9].m_ui8MinimumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[9].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[9].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xb].m_ui8MaximumFelonyValue = 'P';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xc].m_ui8MinimumFelonyValue = '#';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[10].m_ui32FelonyStatusToggleTimerLimitOff = 0xf0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[10].m_ui32FelonyStatusReOffendTimerLimit = 0x1e0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[10].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[10].m_ui8MinimumFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[10].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[10].m_ui8MaximumFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xb].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xb].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xb].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xb].m_ui8MinimumFelonyValue = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xb].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xc].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xc].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xc].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xc].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xc].m_ui8MaximumFelonyValue = 'Z';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xd].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xd].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xd].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xd].m_ui8MinimumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xd].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xd].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xe].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xe].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xe].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xe].m_ui8MinimumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xe].m_ui8IncrementFelonyValue = 0x14;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xe].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xf].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xf].m_ui32FelonyStatusToggleTimerLimitOff = 0x960;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xf].m_ui32FelonyStatusReOffendTimerLimit = 0x69780;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xf].m_ui8MinimumFelonyValue = 0x14;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x11].m_ui32FelonyStatusToggleTimerLimitOff = 0x960;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x11].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[0].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[0].m_ui32FelonyStatusReOffendTimerLimit = 0x69780;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xf].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0xf].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x10].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x10].m_ui32FelonyStatusToggleTimerLimitOff = 0x960;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x10].m_ui32FelonyStatusReOffendTimerLimit = 0x69780;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x10].m_ui8MinimumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x10].m_ui8IncrementFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x10].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x11].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x11].m_ui32FelonyStatusReOffendTimerLimit = 0x69780;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x11].m_ui8MinimumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemWeaponFelonyDataClassArray[0x11].m_ui8IncrementFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[0].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[0].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[0].m_ui8IncrementFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[0].m_ui8MaximumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[1].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[1].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[1].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[1].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[1].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[1].m_ui8MaximumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[2].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[2].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[2].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[2].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[2].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[2].m_ui8MaximumFelonyValue = '<';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[3].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[3].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[5].m_ui8MaximumFelonyValue = 'P';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[6].m_ui8MinimumFelonyValue = '#';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[3].m_ui8MinimumFelonyValue = 0x19;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[3].m_ui8IncrementFelonyValue = 0x02;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[3].m_ui8MaximumFelonyValue = '<';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[4].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[5].m_ui8MinimumFelonyValue = 0x1e;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[6].m_ui8MaximumFelonyValue = 'Z';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[7].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[8].m_ui8MinimumFelonyValue = '2';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[8].m_ui8IncrementFelonyValue = 0x14;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[3].m_ui32FelonyStatusReOffendTimerLimit = 0x168;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[4].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[4].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[4].m_ui8MinimumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[4].m_ui8IncrementFelonyValue = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[4].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[5].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[5].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[5].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[5].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[6].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[6].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[6].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[6].m_ui8IncrementFelonyValue = '\n';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[7].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[7].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[7].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[7].m_ui8MinimumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[7].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[8].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[8].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[8].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[8].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[9].m_ui32FelonyStatusReOffendTimerLimit = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[9].m_ui8MaximumFelonyValue = 'd';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[9].m_ui8MinimumFelonyValue = '(';
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[9].m_ui8IncrementFelonyValue = 0x05;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rChasePopulationDensity = 0.7f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rUseHelicopterFelonyCutoff = 0.8f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rNumberOfDesiredChasersFelonyCutoffArray[2] = 1.1f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rPursuerTopSpeed = 36.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rPursuitVehicleArmour = 2.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rPursuerTopSpeed = 41.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rPursuitVehicleArmour = 1.66f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rUseSecondaryVehicleTypeFelonyCutoff = 0.73f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rUseHelicopterFelonyCutoff = 0.85f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rNumberOfDesiredChasersFelonyCutoffArray[0] = 0.7f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rPursuerTopSpeed = 54.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rUseSecondaryVehicleTypeFelonyCutoff = 0.66f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rNumberOfDesiredChasersFelonyCutoffArray[0] = 0.5f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rPursuerTopSpeed = 58.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rPursuitVehicleArmour = 1.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[9].m_ui32FelonyStatusToggleTimerLimitOn = 0;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemInCarWeaponFelonyDataClassArray[9].m_ui32FelonyStatusToggleTimerLimitOff = 0x78;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rUseSecondaryVehicleTypeFelonyCutoff = 0.8f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rNumberOfDesiredChasersFelonyCutoffArray[1] = 1.1f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rNumberOfDesiredChasersFelonyCutoffArray[2] = 1.1f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rChasePopulationDensity = 0.8f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rNumberOfDesiredChasersFelonyCutoffArray[1] = 1.1f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[1].m_rNumberOfDesiredChasersFelonyCutoffArray[2] = 1.1f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rPursuitVehicleArmour = 1.1f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rUseHelicopterFelonyCutoff = 0.9f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[0].m_rNumberOfDesiredChasersFelonyCutoffArray[0] = 0.9f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rChasePopulationDensity = 0.9f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[2].m_rNumberOfDesiredChasersFelonyCutoffArray[1] = 0.9f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rChasePopulationDensity = 1.0f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rUseSecondaryVehicleTypeFelonyCutoff = 0.6f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rNumberOfDesiredChasersFelonyCutoffArray[2] = 0.9f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rUseHelicopterFelonyCutoff = 0.75f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rNumberOfDesiredChasersFelonyCutoffArray[0] = 0.3f;
		_32AIFelonySystemFelonyManagerClass_AIFelonySystemPursuitDifficultyParameterPacketArray[3].m_rNumberOfDesiredChasersFelonyCutoffArray[1] = 0.6f;
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIFelonySystemFelonyManagerClass__IFelonyManager__12___Create, ESingletonType_FelonyManager);
		hamster__cage_detail__RegisterCagedType(ECageType_FelonyManager, sizeof(AIFelonySystemFelonyManagerClass), alignof(AIFelonySystemFelonyManagerClass) > 0x10 ? alignof(AIFelonySystemFelonyManagerClass) : 0x10); // PS2: 0x1de0, 0x10 (PS2 sizeof)
	}
}


// 0x1388a8 _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonyManager_AIFelonySystemFelonyManager.cppuEaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonyManager_AIFelonySystemFelonyManager_cppuEaaaa() {
                    /* end of inlined section */
  si_0x137e48(1, 0xffff);
  return;
}

// 0x138ee0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x138ee0(int __initialize_p, int __priority) {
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


// 0x139068 _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonySuspect_AIFelonySystemFelonySuspectChaseStatus_AIFelonySystemFelonySuspectChaseStatus.cppnMaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonySuspect_AIFelonySystemFelonySuspectChaseStatus_AIFelonySystemFelonySuspectChaseStatus_cppnMaaaa() {
                    /* end of inlined section */
  si_0x138ee0(1, 0xffff);
  return;
}

// 0x13c178 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x13c178(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CVirtualVehicle__CVirtualVehicle__18___Create, EFactoryType_FelonyVirtualVehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_FelonyVirtualVehicle, sizeof(CVirtualVehicle), alignof(CVirtualVehicle) > 0x10 ? alignof(CVirtualVehicle) : 0x10); // PS2: 0xc0, 0x10 (PS2 sizeof)
	}
}


// 0x13c638 _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolData_AIFelonySystemPatrolData.cppEOaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolData_AIFelonySystemPatrolData_cppEOaaaa() {
                    /* end of inlined section */
  si_0x13c178(1, 0xffff);
  return;
}

// 0x13c658 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x13c658(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIFelonySystemPatrolCharacterClass__AIFelonySystemPatrolCharacterClass__20___Create, EFactoryType_PatrolCharacter);
		hamster__cage_detail__RegisterCagedType(ECageType_PatrolCharacter, sizeof(AIFelonySystemPatrolCharacterClass), alignof(AIFelonySystemPatrolCharacterClass) > 4 ? alignof(AIFelonySystemPatrolCharacterClass) : 4); // PS2: 0x14, 4 (PS2 sizeof)
	}
}


// 0x13c7f8 _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolCharacter_AIFelonySystemPatrolCharacter.cppGHaaaa
void _GLOBAL__I_allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolCharacter_AIFelonySystemPatrolCharacter_cppGHaaaa() {
                    /* end of inlined section */
  si_0x13c658(1, 0xffff);
  return;
}

// 0x13ee20 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x13ee20(int __initialize_p, int __priority) {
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
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[6].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[1].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[1].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[1].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[2].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[2].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[2].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[3].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[3].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[3].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[4].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[4].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[4].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[5].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[5].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[5].m_ui32Priority = 10;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[6].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[6].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[7].m_ui32MaxTimeSinceLastEventOccurance = 0xb4;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[7].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[7].m_ui32Priority = 5;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[8].m_ui32MaxTimeSinceLastEventOccurance = 0xb4;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[8].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[8].m_ui32Priority = 5;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[9].m_ui32MaxTimeSinceLastEventOccurance = 0xb4;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[9].m_ui32Priority = 5;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xc].m_ui32MaxTimeSinceLastEventOccurance = 0x4b0;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xd].m_ui32Priority = 8;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x10].m_ui32MaxTimeSinceLastEventOccurance = 0xf0;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x11].m_ui32MaxTimeSinceLastEventOccurance = 0x3c;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x11].m_ui32Priority = 9;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x13].m_ui32MaxTimeSinceLastEventOccurance = 0x78;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x13].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x13].m_ui32Priority = 7;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[9].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[10].m_ui32MaxTimeSinceLastEventOccurance = 0xf0;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[10].m_ui32MaxTimeSinceLastEventReportage = 0x4b0;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[10].m_ui32Priority = 3;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xb].m_ui32MaxTimeSinceLastEventOccurance = 0x4b0;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xb].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xb].m_ui32Priority = 3;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xc].m_ui32MaxTimeSinceLastEventReportage = 0x78;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xc].m_ui32Priority = 3;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xd].m_ui32MaxTimeSinceLastEventOccurance = 0x3c;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xd].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xe].m_ui32MaxTimeSinceLastEventOccurance = 0x78;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xe].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xe].m_ui32Priority = 9;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xf].m_ui32MaxTimeSinceLastEventOccurance = 0xf0;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xf].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0xf].m_ui32Priority = 9;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x10].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x10].m_ui32Priority = 9;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x11].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x12].m_ui32MaxTimeSinceLastEventOccurance = 0x78;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x12].m_ui32MaxTimeSinceLastEventReportage = 600;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x12].m_ui32Priority = 7;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x14].m_ui32MaxTimeSinceLastEventOccurance = 12000000;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x14].m_ui32Priority = 3;
		_40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray[0x14].m_ui32MaxTimeSinceLastEventReportage = 0x960;
	}
}


// 0x13f0a0 _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemCopRadioSampleManager_AIFelonySystemCopRadioSampleManager.cppQOaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemCopRadioSampleManager_AIFelonySystemCopRadioSampleManager_cppQOaaaa() {
                    /* end of inlined section */
  si_0x13ee20(1, 0xffff);
  return;
}

// 0x143b80 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x143b80(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		const float fVar1 = 0.0f, fVar2 = 0.0f;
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
		memset(&_Q22AI9Character_collisionGroundInfo, 0, sizeof(_Q22AI9Character_collisionGroundInfo)); // PS2: 0x80 bytes at 0x4599d0
		_Q22AI9Character_collisionGroundInfo.m_ground_found = true;
		_Q22AI9Character_collisionGroundInfo.m_material = -1;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_normal.m_Vector)[0] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_normal.m_Vector)[1] = 1.0f;
		_Q22AI9Character_collisionGroundInfo.m_water_intercept = -1.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_velocity.m_Vector)[0] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_velocity.m_Vector)[1] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_velocity.m_Vector)[0] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_velocity.m_Vector)[1] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_ang_velocity.m_Vector)[0] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_ang_velocity.m_Vector)[1] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_position.m_Vector)[0] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_position.m_Vector)[1] = 0.0f;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_normal.m_Vector)[2] = fVar1;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_normal.m_Vector)[3] = fVar2;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_velocity.m_Vector)[2] = fVar1;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_velocity.m_Vector)[3] = fVar2;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_ang_velocity.m_Vector)[2] = fVar1;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_floor_ang_velocity.m_Vector)[3] = fVar2;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_position.m_Vector)[2] = fVar1;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_position.m_Vector)[3] = fVar2;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_velocity.m_Vector)[2] = fVar1;
		AP_F4(_Q22AI9Character_collisionGroundInfo.m_relative_velocity.m_Vector)[3] = fVar2;
	}
}


// 0x143fe0 _GLOBAL_$I$z__Projects_Driver4_Ai_Character_AICharacter.cppeGaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Character_AICharacter_cppeGaaaa() {
                    /* end of inlined section */
  si_0x143b80(1, 0xffff);
  return;
}

// 0x145b38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x145b38(int __initialize_p, int __priority) {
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
		struct time startTime;
		startTime.time_ = AP_COP0_COUNT(); // asm 0x145c58: mfc0 Count
		new ((void *)&_Q22AI3Cop_manager) AI__Cop__Class(startTime);
	}
}


// 0x145ce8 _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_AICop.cppSzaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Cop_AICop_cppSzaaaa() {
                    /* end of inlined section */
  si_0x145b38(1, 0xffff);
  return;
}

// 0x14f3b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x14f3b8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_PedestrianClass__PedestrianClass__10___Create, EFactoryType_AIPedestrian);
		hamster__cage_detail__RegisterCagedType(ECageType_AIPedestrianCage, sizeof(PedestrianClass), alignof(PedestrianClass) > 0x10 ? alignof(PedestrianClass) : 0x10); // PS2: 0x1b0, 0x10 (PS2 sizeof)
	}
}


// 0x14f5e0 _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrian.cpppPaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_AIPedestrian_AIPedestrian_cpppPaaaa() {
                    /* end of inlined section */
  si_0x14f3b8(1, 0xffff);
  return;
}

// 0x15c3f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x15ec98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15ec98(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_RegionPhysicsDataModule__RegionPhysicsDataModule___Create, EFactoryType_RegionPhysicsDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_RegionPhysicsDataManager__RegionPhysicsDataManager___Create, ESingletonType_RegionPhysicsDataManager);
	}
}


// 0x15ecd8 _GLOBAL_$I$z__Projects_Driver4_Data_Physics_RegionPhysicsData.cppfMaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Physics_RegionPhysicsData_cppfMaaaa() {
                    /* end of inlined section */
  si_0x15ec98(1, 0xffff);
  return;
}

// 0x15eeb8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15eeb8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SuperRegionPhysicsDataModule__SuperRegionPhysicsDataModule___Create, EFactoryType_SuperRegionPhysicsDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SuperRegionPhysicsDataManager__SuperRegionPhysicsDataManager___Create, ESingletonType_SuperRegionPhysicsDataManager);
	}
}


// 0x15eef8 _GLOBAL_$I$z__Projects_Driver4_Data_Physics_SuperRegionPhysicsData.cppeMaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Physics_SuperRegionPhysicsData_cppeMaaaa() {
                    /* end of inlined section */
  si_0x15eeb8(1, 0xffff);
  return;
}

// 0x15f0a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15f0a0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_InstanceDataModule__InstanceDataModule___Create, EFactoryType_InstanceDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_InstanceDataManager__InstanceDataManager___Create, ESingletonType_InstanceDataManager);
	}
}


// 0x15f0e0 _GLOBAL_$I$z__Projects_Driver4_Data_Instances_InstanceData.cppuDaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Instances_InstanceData_cppuDaaaa() {
                    /* end of inlined section */
  si_0x15f0a0(1, 0xffff);
  return;
}

// 0x15f2d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15f2d0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_TerrainDataModule__TerrainDataModule___Create, EFactoryType_TerrainDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_TerrainDataManager__TerrainDataManager___Create, ESingletonType_TerrainDataManager);
	}
}


// 0x15f310 _GLOBAL_$I$z__Projects_Driver4_Data_Terrain_TerrainData.cppOCaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Terrain_TerrainData_cppOCaaaa() {
                    /* end of inlined section */
  si_0x15f2d0(1, 0xffff);
  return;
}

// 0x15f380 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15f380(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRegionRoutefindManager__ICopRoutefindMap___Create, ESingletonType_RegionRoutefindManager);
	}
}


// 0x15f528 _GLOBAL_$I$z__Projects_Driver4_Data_Routefind_CRegionRoutefindManager.cppWpaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Routefind_CRegionRoutefindManager_cppWpaaaa() {
                    /* end of inlined section */
  si_0x15f380(1, 0xffff);
  return;
}

// 0x15f548 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15f548(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRegionRoutefindModule__IChunkDataModule___Create, EFactoryType_RegionRoutefindModule);
	}
}


// 0x15f680 _GLOBAL_$I$z__Projects_Driver4_Data_Routefind_CRegionRoutefindModule.cpp1waaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Routefind_CRegionRoutefindModule_cpp1waaaa() {
                    /* end of inlined section */
  si_0x15f548(1, 0xffff);
  return;
}

// 0x15f840 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15f840(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_PropDataModule__PropDataModule___Create, EFactoryType_PropDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_PropDataManager__PropDataManager___Create, ESingletonType_PropDataManager);
	}
}


// 0x15f920 _GLOBAL_$I$z__Projects_Driver4_Data_Props_PropData.cppvzaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Props_PropData_cppvzaaaa() {
                    /* end of inlined section */
  si_0x15f840(1, 0xffff);
  return;
}

// 0x162d18 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x162d18(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CWaterManager__CWaterManager___Create, ESingletonType_WaterManager);
	}
}


// 0x163250 _GLOBAL_$I$z__Projects_Driver4_Data_Water_CWaterManager.cpp6Faaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Water_CWaterManager_cpp6Faaaa() {
                    /* end of inlined section */
  si_0x162d18(1, 0xffff);
  return;
}

// 0x1633e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1633e8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AnimatedObjectDataModule__AnimatedObjectDataModule___Create, EFactoryType_AnimatedObjectDataModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AnimatedObjectDataManager__AnimatedObjectDataManager___Create, ESingletonType_AnimatedObjectDataManager);
	}
}


// 0x163498 _GLOBAL_$I$z__Projects_Driver4_Data_AnimatedObjects_AnimatedObjectData.cpprEaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_AnimatedObjects_AnimatedObjectData_cpprEaaaa() {
                    /* end of inlined section */
  si_0x1633e8(1, 0xffff);
  return;
}

// 0x163a40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x163a40(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_InteriorSceneDataModule__InteriorSceneDataModule___Create, EFactoryType_InteriorSceneDataModule);
	}
}


// 0x163a70 _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_InteriorSceneDataModule.cppOKaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_SceneData_InteriorSceneDataModule_cppOKaaaa() {
                    /* end of inlined section */
  si_0x163a40(1, 0xffff);
  return;
}

// 0x163bd8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x163bd8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SceneDataManager__SceneDataManager___Create, ESingletonType_SceneDataManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SceneDataReceiver__SceneDataReceiver___Create, ESingletonType_SceneDataReceiver);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_InteriorSceneDataReceiver__InteriorSceneDataReceiver___Create, ESingletonType_InteriorSceneDataReceiver);
	}
}


// 0x163c98 _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_SceneDataManager.cppGIaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_SceneData_SceneDataManager_cppGIaaaa() {
                    /* end of inlined section */
  si_0x163bd8(1, 0xffff);
  return;
}

// 0x163e68 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x163e68(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SceneDataModule__SceneDataModule___Create, EFactoryType_SceneDataModule);
	}
}


// 0x163e98 _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_SceneDataModule.cpp2Maaaa
void _GLOBAL__I_z__Projects_Driver4_Data_SceneData_SceneDataModule_cpp2Maaaa() {
                    /* end of inlined section */
  si_0x163e68(1, 0xffff);
  return;
}

// 0x163eb8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x163eb8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSpooledVehicleSoundManager__IChunkDataManager___Create, ESingletonType_SpooledVehicleSoundManager);
	}
}


// 0x163f48 _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundManager.cppGxaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundManager_cppGxaaaa() {
                    /* end of inlined section */
  si_0x163eb8(1, 0xffff);
  return;
}

// 0x1656c0 _GLOBAL_$I$z__Projects_Driver4_Data_Sound_SpooledSoundManager.cppwyaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Sound_SpooledSoundManager_cppwyaaaa() {
                    /* end of inlined section */
  si_0x165360(1, 0xffff);
  return;
}

// 0x165a90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x165a90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SpoolingTextManager__IChunkDataManager___Create, ESingletonType_SpoolingTextManager);
	}
}


// 0x165c20 _GLOBAL_$I$z__Projects_Driver4_Data_Text_SpoolingTextManager.cppBCaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Text_SpoolingTextManager_cppBCaaaa() {
                    /* end of inlined section */
  si_0x165a90(1, 0xffff);
  return;
}

// 0x165f60 _GLOBAL_$I$z__Projects_Driver4_Data_ProjectedMeshes_ProjectedMeshData.cppwOaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_ProjectedMeshes_ProjectedMeshData_cppwOaaaa() {
                    /* end of inlined section */
  si_0x165d48(1, 0xffff);
  return;
}

// 0x165f80 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x165f80(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGadgetHandler__CGadgetHandler___Create, ESingletonType_GadgetHandler);
	}
}


// 0x1660a8 _GLOBAL_$I$z__Projects_Driver4_Data_Gadgets_GadgetHandler.cppyqaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Gadgets_GadgetHandler_cppyqaaaa() {
                    /* end of inlined section */
  si_0x165f80(1, 0xffff);
  return;
}

// 0x166238 _GLOBAL_$I$z__Projects_Driver4_Data_WorldObjectReferencing_WorldObjectReferencing.cppfPaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_WorldObjectReferencing_WorldObjectReferencing_cppfPaaaa() {
                    /* end of inlined section */
  si_0x1660c8(1, 0xffff);
  return;
}

// 0x167088 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x167088(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CDebugOptions__CDebugOptions___Create, ESingletonType_DebugOptions);
	}
}


// 0x1672e0 _GLOBAL_$I$z__Projects_Driver4_DevelopmentCode_CDebugOptions.cppcwaaaa
void _GLOBAL__I_z__Projects_Driver4_DevelopmentCode_CDebugOptions_cppcwaaaa() {
                    /* end of inlined section */
  si_0x167088(1, 0xffff);
  return;
}

// 0x167458 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x167458(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFrontendMusic__CFrontendMusic___Create, ESingletonType_FrontendMusic);
	}
}


// 0x167790 _GLOBAL_$I$z__Projects_Driver4_Frontend_CFrontendMusic.cpp3waaaa
void _GLOBAL__I_z__Projects_Driver4_Frontend_CFrontendMusic_cpp3waaaa() {
                    /* end of inlined section */
  si_0x167458(1, 0xffff);
  return;
}

// 0x167c50 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x167c50(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGlobalTextures__ITask___Create, ESingletonType_GlobalTextures);
	}
}


// 0x167ce8 _GLOBAL_$I$z__Projects_Driver4_Frontend_CGlobalTextures.cppDDaaaa
void _GLOBAL__I_z__Projects_Driver4_Frontend_CGlobalTextures_cppDDaaaa() {
                    /* end of inlined section */
  si_0x167c50(1, 0xffff);
  return;
}

// 0x167ef0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x167ef0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRendererTextures__ITask___Create, ESingletonType_RendererTextures);
	}
}


// 0x167f88 _GLOBAL_$I$z__Projects_Driver4_Frontend_CRendererTextures.cppMHaaaa
void _GLOBAL__I_z__Projects_Driver4_Frontend_CRendererTextures_cppMHaaaa() {
                    /* end of inlined section */
  si_0x167ef0(1, 0xffff);
  return;
}

// 0x16d7a8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x16d7a8(int __initialize_p, int __priority) {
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
	}
}


// 0x16d968 _GLOBAL_$I$z__Projects_Driver4_GameState_CInGameMenuHandler.cppDNaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CInGameMenuHandler_cppDNaaaa() {
                    /* end of inlined section */
  si_0x16d7a8(1, 0xffff);
  return;
}

// 0x16dbe0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x16dbe0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CInGameMovie__CInGameMovie___Create, ESingletonType_InGameMovie);
	}
}


// 0x16dc10 _GLOBAL_$I$z__Projects_Driver4_GameState_CInGameMovie.cppxOaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CInGameMovie_cppxOaaaa() {
                    /* end of inlined section */
  si_0x16dbe0(1, 0xffff);
  return;
}

// 0x16e0e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x16f738 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x16f738(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_GameRunning__IState___Create, EStateType_GameRunning);
	}
}


// 0x16fa38 _GLOBAL_$I$z__Projects_Driver4_GameState_CState_GameRunning.cppqGaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CState_GameRunning_cppqGaaaa() {
                    /* end of inlined section */
  si_0x16f738(1, 0xffff);
  return;
}

// 0x16fbc8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x16fbc8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_LifeEventLoading__IState___Create, EStateType_LifeEventLoading);
	}
}


// 0x16fcf8 _GLOBAL_$I$z__Projects_Driver4_CState_LifeEventLoading.cppGNaaaa
void _GLOBAL__I_z__Projects_Driver4_CState_LifeEventLoading_cppGNaaaa() {
                    /* end of inlined section */
  si_0x16fbc8(1, 0xffff);
  return;
}

// 0x170020 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x170020(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_LoadMission__IState___Create, EStateType_LoadMission);
	}
}


// 0x170078 _GLOBAL_$I$z__Projects_Driver4_GameState_CState_LoadMission.cppwEaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CState_LoadMission_cppwEaaaa() {
                    /* end of inlined section */
  si_0x170020(1, 0xffff);
  return;
}

// 0x170118 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x170118(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Release__IState___Create, EStateType_Release);
	}
}


// 0x1701a8 _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Release.cppHMaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CState_Release_cppHMaaaa() {
                    /* end of inlined section */
  si_0x170118(1, 0xffff);
  return;
}

// 0x1718b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1718b8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameState_Teleport__IState___Create, EStateType_Teleport);
	}
}


// 0x171b30 _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_teleport.cpp2Haaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_gamestate_teleport_cpp2Haaaa() {
                    /* end of inlined section */
  si_0x1718b8(1, 0xffff);
  return;
}

// 0x17f468 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x17f468(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CInitialisationData__IInitialisationData___Create, ESingletonType_InitialisationData);
	}
}


// 0x17f7c0 _GLOBAL_$I$z__Projects_Driver4_InitialisationData_CInitialisationData.cppCLaaaa
void _GLOBAL__I_z__Projects_Driver4_InitialisationData_CInitialisationData_cppCLaaaa() {
                    /* end of inlined section */
  si_0x17f468(1, 0xffff);
  return;
}

// 0x181e90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x181e90(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifePlayer__ILifePlayer___Create, EFactoryType_LifePlayer);
	}
}


// 0x1822a8 _GLOBAL_$I$z__Projects_Driver4_Life_CLifePlayer.cppuwaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_CLifePlayer_cppuwaaaa() {
                    /* end of inlined section */
  si_0x181e90(1, 0xffff);
  return;
}

// 0x1852a8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1852a8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeEnvironment__CLifeEnvironment___Create, ESingletonType_LifeEnvironment);
	}
}


// 0x1854e8 _GLOBAL_$I$z__Projects_Driver4_Life_LifeEnvironment.cppsyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeEnvironment_cppsyaaaa() {
                    /* end of inlined section */
  si_0x1852a8(1, 0xffff);
  return;
}

// 0x185d88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x185d88(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeEventData__CLifeEventData___Create, EFactoryType_LifeEventDataModule);
	}
}


// 0x185e88 _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventData.cppwLaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeEventData_cppwLaaaa() {
                    /* end of inlined section */
  si_0x185d88(1, 0xffff);
  return;
}

// 0x1864c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1864c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeEventDataManager__CLifeEventDataManager___Create, ESingletonType_LifeEventDataManager);
	}
}


// 0x186b28 _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventDataManager.cppxyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeEventDataManager_cppxyaaaa() {
                    /* end of inlined section */
  si_0x1864c0(1, 0xffff);
  return;
}

// 0x187ff8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x187ff8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeLogic__CLifeLogic___Create, EFactoryType_LifeLogic);
	}
}


// 0x188300 _GLOBAL_$I$z__Projects_Driver4_Life_LifeLogic.cpp0naaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeLogic_cpp0naaaa() {
                    /* end of inlined section */
  si_0x187ff8(1, 0xffff);
  return;
}

// 0x188dc0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x188dc0(int __initialize_p, int __priority) {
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
	}
}


// 0x188ed0 _GLOBAL_$I$z__Projects_Driver4_Life_LifePostCollisionCallback.cppIKaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifePostCollisionCallback_cppIKaaaa() {
                    /* end of inlined section */
  si_0x188dc0(1, 0xffff);
  return;
}

// 0x18ae28 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18ae28(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		m_spoolWaitingList.m_end.prev = &m_spoolWaitingList.m_end;
		m_spoolWaitingList.m_allocator.m_num_freed = 0;
		m_spoolWaitingList.m_allocator.m_size = 0;
		m_spoolWaitingList.m_allocator.m_next_free = (fixed_list_node_pointers *)&m_spoolWaitingList.m_allocator.m_array[0];
		m_spoolWaitingList.m_end.next = &m_spoolWaitingList.m_end;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeEventList__CLifeEventList__41___Create, EFactoryType_LifeProgressionEvent);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeProgressionEvent, sizeof(CLifeEventList), alignof(CLifeEventList) > 0x10 ? alignof(CLifeEventList) : 0x10); // PS2: 0x80, 0x10 (PS2 sizeof)
	}
}


// 0x18b5c0 _GLOBAL_$I$z__Projects_Driver4_Life_LifeProgression.cppsAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeProgression_cppsAaaaa() {
                    /* end of inlined section */
  si_0x18ae28(1, 0xffff);
  return;
}

// 0x18d198 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18d198(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSystemCommentLog__CLifeSystemCommentLog___Create, ESingletonType_LifeCommentLog);
		AP_F4(missionText_colour.m_Vector)[0] = 0.0f;
		AP_F4(missionText_colour.m_Vector)[1] = 0.0f;
		AP_F4(missionText_colour.m_Vector)[2] = 0.0f;
		AP_F4(missionText_colour.m_Vector)[3] = 0.5f;
	}
}


// 0x18d478 _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemCommentLog.cppuAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeSystemCommentLog_cppuAaaaa() {
                    /* end of inlined section */
  si_0x18d198(1, 0xffff);
  return;
}

// 0x18dc30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18dc30(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeVisuals__CLifeVisuals___Create, ESingletonType_LifeVisuals);
	}
}


// 0x18dd58 _GLOBAL_$I$z__Projects_Driver4_Life_LifeVisuals.cppeqaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeVisuals_cppeqaaaa() {
                    /* end of inlined section */
  si_0x18dc30(1, 0xffff);
  return;
}

// 0x18fc98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18fc98(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTargetManager__CTargetManager___Create, ESingletonType_TargetManager);
	}
}


// 0x18ff68 _GLOBAL_$I$z__Projects_Driver4_Life_TargetManager.cpplAbaaa
void _GLOBAL__I_z__Projects_Driver4_Life_TargetManager_cpplAbaaa() {
                    /* end of inlined section */
  si_0x18fc98(1, 0xffff);
  return;
}

// 0x1932c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1932c8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Character__ILifeActor__32___Create, EFactoryType_LifeActor_Character);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Large, sizeof(CLifeActor_Character), alignof(CLifeActor_Character) > 0x10 ? alignof(CLifeActor_Character) : 0x10); // PS2: 0x5c0, 0x10 (PS2 sizeof)
		_Q34Life5Actor9Character_AIColliderVector.m_size = 0;
	}
}


// 0x194208 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_CLifeActor_Character.cppWsaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_CLifeActor_Character_cppWsaaaa() {
                    /* end of inlined section */
  si_0x1932c8(1, 0xffff);
  return;
}

// 0x1952d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1952d0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Vehicle__ILifeActor__31___Create, EFactoryType_LifeActor_Vehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Medium, sizeof(CLifeActor_Vehicle), alignof(CLifeActor_Vehicle) > 0x10 ? alignof(CLifeActor_Vehicle) : 0x10); // PS2: 0xe0, 0x10 (PS2 sizeof)
	}
}


// 0x1955d8 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_CLifeActor_Vehicle.cppKEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_CLifeActor_Vehicle_cppKEaaaa() {
                    /* end of inlined section */
  si_0x1952d0(1, 0xffff);
  return;
}

// 0x1957e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1957e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_LifeEventLoad__ILifeActor__30___Create, EFactoryType_LifeActor_LifeEventLoad);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_LifeEventLoad), alignof(CLifeActor_LifeEventLoad) > 0x10 ? alignof(CLifeActor_LifeEventLoad) : 0x10); // PS2: 0x50, 0x10 (PS2 sizeof)
	}
}


// 0x1959d0 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_LifeActor_LifeEventLoad.cppkHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_LifeActor_LifeEventLoad_cppkHaaaa() {
                    /* end of inlined section */
  si_0x1957e0(1, 0xffff);
  return;
}

// 0x195c90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x195c90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_OnlineLobby__ILifeActor__30___Create, EFactoryType_LifeActor_OnlineLobby);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_OnlineLobby), alignof(CLifeActor_OnlineLobby) > 0x10 ? alignof(CLifeActor_OnlineLobby) : 0x10); // PS2: 0x40, 0x10 (PS2 sizeof)
	}
}


// 0x195db0 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_LifeActor_OnlineLobby.cppADaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_LifeActor_OnlineLobby_cppADaaaa() {
                    /* end of inlined section */
  si_0x195c90(1, 0xffff);
  return;
}

// 0x1960f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1960f0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Actor__Path__Class__ILifeActor__31___Create, EFactoryType_LifeActor_Path);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Medium, sizeof(Life__Actor__Path__Class), alignof(Life__Actor__Path__Class) > 0x10 ? alignof(Life__Actor__Path__Class) : 0x10); // PS2: 0x2a0, 0x10 (PS2 sizeof)
	}
}


// 0x196358 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Path_LifeActor_Path.cppSIaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Path_LifeActor_Path_cppSIaaaa() {
                    /* end of inlined section */
  si_0x1960f0(1, 0xffff);
  return;
}

// 0x196378 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x196378(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Marker__ILifeActor__30___Create, EFactoryType_LifeActor_Marker);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Marker), alignof(CLifeActor_Marker) > 0x10 ? alignof(CLifeActor_Marker) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1964b8 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_Marker_LifeActor_Marker.cppTwaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_Marker_LifeActor_Marker_cppTwaaaa() {
                    /* end of inlined section */
  si_0x196378(1, 0xffff);
  return;
}

// 0x196688 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x196688(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_TestVolume__ILifeActor__30___Create, EFactoryType_LifeActor_TestVolume);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_TestVolume), alignof(CLifeActor_TestVolume) > 8 ? alignof(CLifeActor_TestVolume) : 8); // PS2: 0x18, 8 (PS2 sizeof)
	}
}


// 0x1967e8 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_TestVolume_CLifeActor_TestVolume.cppbCaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_TestVolume_CLifeActor_TestVolume_cppbCaaaa() {
                    /* end of inlined section */
  si_0x196688(1, 0xffff);
  return;
}

// 0x196b90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x196b90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Collectable__ILifeActor__30___Create, EFactoryType_LifeActor_Collectable);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Collectable), alignof(CLifeActor_Collectable) > 0x10 ? alignof(CLifeActor_Collectable) : 0x10); // PS2: 0x90, 0x10 (PS2 sizeof)
	}
}


// 0x196db8 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Collectable_LifeActor_Collectable.cppqyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Collectable_LifeActor_Collectable_cppqyaaaa() {
                    /* end of inlined section */
  si_0x196b90(1, 0xffff);
  return;
}

// 0x197348 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x197348(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Prop__ILifeActor__30___Create, EFactoryType_LifeActor_Prop);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Prop), alignof(CLifeActor_Prop) > 0x10 ? alignof(CLifeActor_Prop) : 0x10); // PS2: 0x90, 0x10 (PS2 sizeof)
		g_propHack.m_runtime_prop = nullptr;
		g_propHack.m_issue_number = 0;
	}
}


// 0x197578 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Prop_LifeActor_Prop.cppaGaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Prop_LifeActor_Prop_cppaGaaaa() {
                    /* end of inlined section */
  si_0x197348(1, 0xffff);
  return;
}

// 0x197888 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x197888(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Camera__ILifeActor__30___Create, EFactoryType_LifeActor_Camera);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Camera), alignof(CLifeActor_Camera) > 0x10 ? alignof(CLifeActor_Camera) : 0x10); // PS2: 0x70, 0x10 (PS2 sizeof)
	}
}


// 0x197b48 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Camera_LifeActor_Camera.cppixaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Camera_LifeActor_Camera_cppixaaaa() {
                    /* end of inlined section */
  si_0x197888(1, 0xffff);
  return;
}

// 0x199200 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x199200(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_WorldProp__ILifeActor__31___Create, EFactoryType_LifeActor_WorldProp);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Medium, sizeof(CLifeActor_WorldProp), alignof(CLifeActor_WorldProp) > 0x10 ? alignof(CLifeActor_WorldProp) : 0x10); // PS2: 0xf0, 0x10 (PS2 sizeof)
	}
}


// 0x199488 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_WorldProp_LifeActor_WorldProp.cppoPaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_WorldProp_LifeActor_WorldProp_cppoPaaaa() {
                    /* end of inlined section */
  si_0x199200(1, 0xffff);
  return;
}

// 0x1994a8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1994a8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_RestartPoint__ILifeActor__30___Create, EFactoryType_LifeActor_RestartPoint);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_RestartPoint), alignof(CLifeActor_RestartPoint) > 8 ? alignof(CLifeActor_RestartPoint) : 8); // PS2: 0x10, 8 (PS2 sizeof)
	}
}


// 0x1995d8 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_RestartPoint_LifeActor_RestartPoint.cpp3Eaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_RestartPoint_LifeActor_RestartPoint_cpp3Eaaaa() {
                    /* end of inlined section */
  si_0x1994a8(1, 0xffff);
  return;
}

// 0x1997a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1997a0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_AmbientAudio__ILifeActor__30___Create, EFactoryType_LifeActor_AmbientAudio);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_AmbientAudio), alignof(CLifeActor_AmbientAudio) > 0x10 ? alignof(CLifeActor_AmbientAudio) : 0x10); // PS2: 0x70, 0x10 (PS2 sizeof)
	}
}


// 0x199a58 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_AmbientAudio_LifeActor_AmbientAudio.cppvraaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_AmbientAudio_LifeActor_AmbientAudio_cppvraaaa() {
                    /* end of inlined section */
  si_0x1997a0(1, 0xffff);
  return;
}

// 0x199b98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x199b98(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Helicopter__ILifeActor__30___Create, EFactoryType_LifeActor_Helicopter);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Helicopter), alignof(CLifeActor_Helicopter) > 0x10 ? alignof(CLifeActor_Helicopter) : 0x10); // PS2: 0x70, 0x10 (PS2 sizeof)
	}
}


// 0x199f20 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Helicopter_LifeActor_Helicopter.cpptIaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Helicopter_LifeActor_Helicopter_cpptIaaaa() {
                    /* end of inlined section */
  si_0x199b98(1, 0xffff);
  return;
}

// 0x19a8d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x19a8d0(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Train__ILifeActor__30___Create, EFactoryType_LifeActor_Train);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Train), alignof(CLifeActor_Train) > 0x10 ? alignof(CLifeActor_Train) : 0x10); // PS2: 0xa0, 0x10 (PS2 sizeof)
	}
}


// 0x19ae38 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Train_LifeActor_Train.cppHHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Train_LifeActor_Train_cppHHaaaa() {
                    /* end of inlined section */
  si_0x19a8d0(1, 0xffff);
  return;
}

// 0x19b2a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x19b2a0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_SpecialEffect__ILifeActor__30___Create, EFactoryType_LifeActor_SpecialEffect);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_SpecialEffect), alignof(CLifeActor_SpecialEffect) > 0x10 ? alignof(CLifeActor_SpecialEffect) : 0x10); // PS2: 0x90, 0x10 (PS2 sizeof)
	}
}


// 0x19b3f8 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_SpecialEffect_LifeActor_SpecialEffect.cppHJaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_SpecialEffect_LifeActor_SpecialEffect_cppHJaaaa() {
                    /* end of inlined section */
  si_0x19b2a0(1, 0xffff);
  return;
}

// 0x19b5c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x19b5c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Switch__ILifeActor__30___Create, EFactoryType_LifeActor_Switch);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Switch), alignof(CLifeActor_Switch) > 0x10 ? alignof(CLifeActor_Switch) : 0x10); // PS2: 0x70, 0x10 (PS2 sizeof)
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
	}
}


// 0x19b820 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Switch_LifeActor_Switch.cppwQaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Switch_LifeActor_Switch_cppwQaaaa() {
                    /* end of inlined section */
  si_0x19b5c8(1, 0xffff);
  return;
}

// 0x19b930 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x19b930(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeActor_Cop__ILifeActor__30___Create, EFactoryType_LifeActor_Cop);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystemActors_Small, sizeof(CLifeActor_Cop), alignof(CLifeActor_Cop) > 0x10 ? alignof(CLifeActor_Cop) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x19ba58 _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Cop_LifeActor_Cop.cpp1Faaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Actors_Cop_LifeActor_Cop_cpp1Faaaa() {
                    /* end of inlined section */
  si_0x19b930(1, 0xffff);
  return;
}

// 0x19be28 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x19be28(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeInstance_Area__ILifeInstance__35___Create, EFactoryType_LifeInstance_Area);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystem_SmallInstances, sizeof(CLifeInstance_Area), alignof(CLifeInstance_Area) > 0x10 ? alignof(CLifeInstance_Area) : 0x10); // PS2: 0x40, 0x10 (PS2 sizeof)
	}
}


// 0x19bf60 _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Area.cppaWaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Instances_CLifeInstance_Area_cppaWaaaa() {
                    /* end of inlined section */
  si_0x19be28(1, 0xffff);
  return;
}

// 0x19eaf0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x19eaf0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeInstance_Character__ILifeInstance__33___Create, EFactoryType_LifeInstance_Character);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystem_CharacterInstances, sizeof(CLifeInstance_Character), alignof(CLifeInstance_Character) > 0x10 ? alignof(CLifeInstance_Character) : 0x10); // PS2: 0x210, 0x10 (PS2 sizeof)
	}
}


// 0x19f8f8 _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Character.cppGEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Instances_CLifeInstance_Character_cppGEaaaa() {
                    /* end of inlined section */
  si_0x19eaf0(1, 0xffff);
  return;
}

// 0x1a1038 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a1038(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_LifeInstance_Vehicle__PossiblyStealable__ILifeInstance__34___Create, EFactoryType_LifeInstance_Vehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystem_VehicleInstances, sizeof(LifeInstance_Vehicle__PossiblyStealable), alignof(LifeInstance_Vehicle__PossiblyStealable) > 0x10 ? alignof(LifeInstance_Vehicle__PossiblyStealable) : 0x10); // PS2: 0x2f0, 0x10 (PS2 sizeof)
	}
}


// 0x1a21a8 _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Vehicle.cppcRaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Instances_CLifeInstance_Vehicle_cppcRaaaa() {
                    /* end of inlined section */
  si_0x1a1038(1, 0xffff);
  return;
}

// 0x1a2c98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a2c98(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeInstance_Volume__ILifeInstance__35___Create, EFactoryType_LifeInstance_Volume);
		hamster__cage_detail__RegisterCagedType(ECageType_LifeSystem_SmallInstances, sizeof(CLifeInstance_Volume), alignof(CLifeInstance_Volume) > 0x10 ? alignof(CLifeInstance_Volume) : 0x10); // PS2: 0xb0, 0x10 (PS2 sizeof)
	}
}


// 0x1a2dc0 _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Volume.cpp2Laaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Instances_CLifeInstance_Volume_cpp2Laaaa() {
                    /* end of inlined section */
  si_0x1a2c98(1, 0xffff);
  return;
}

// 0x1a3098 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a3098(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CActiveNodeCollectionManager__CActiveNodeCollectionManager___Create, ESingletonType_ActiveLifeNodeCollectionManager);
	}
}


// 0x1a3220 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActiveNodeCollectionManager.cppJyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_ActiveNodeCollectionManager_cppJyaaaa() {
                    /* end of inlined section */
  si_0x1a3098(1, 0xffff);
  return;
}

// 0x1a3240 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x1a3530 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a3530(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeActorFactory__CLifeActorFactory___Create, EFactoryType_LifeActorFactory);
	}
}


// 0x1a3710 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorFactory.cppeKaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_ActorFactory_cppeKaaaa() {
                    /* end of inlined section */
  si_0x1a3530(1, 0xffff);
  return;
}

// 0x1a4910 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a4910(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifePropertyStream__CLifePropertyStream___Create, EFactoryType_LifePropertyStreamInit);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifePropertyStream__CLifePropertyStream___Create, EFactoryType_LifeNodePropertyStream);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifePropertyStream__CLifePropertyStream___Create, EFactoryType_LifeActorPropertyStream);
	}
}


// 0x1a5188 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_LifePropertyStream.cppWOaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_LifePropertyStream_cppWOaaaa() {
                    /* end of inlined section */
  si_0x1a4910(1, 0xffff);
  return;
}

// 0x1a6188 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a6188(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		g_nodeBeingInitialised.m_pPointer = nullptr;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeNodeFactory__CLifeNodeFactory___Create, EFactoryType_LifeNodeFactory);
	}
}


// 0x1a6310 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NodeFactory.cppsNaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_NodeFactory_cppsNaaaa() {
                    /* end of inlined section */
  si_0x1a6188(1, 0xffff);
  return;
}

// 0x1a7c20 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a7c20(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CActorSets__CActorSets___Create, EFactoryType_ActorSets);
	}
}


// 0x1a7ca0 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorSets_ActorSets.cpp2Kaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_ActorSets_ActorSets_cpp2Kaaaa() {
                    /* end of inlined section */
  si_0x1a7c20(1, 0xffff);
  return;
}

// 0x1a7cc0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a7cc0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CActorCreationNode__ILifeNode__38___Create, EFactoryType_ActorCreationLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CActorCreationNode), alignof(CActorCreationNode) > 8 ? alignof(CActorCreationNode) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1a7f48 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorCreationNode.cppqFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorCreationNode_cppqFaaaa() {
                    /* end of inlined section */
  si_0x1a7cc0(1, 0xffff);
  return;
}

// 0x1a8120 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a8120(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CAreaWatchNode__ILifeNode__38___Create, EFactoryType_AreaWatchLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CAreaWatchNode), alignof(CAreaWatchNode) > 8 ? alignof(CAreaWatchNode) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1a82c8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_AreaWatchNode.cppztaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_AreaWatchNode_cppztaaaa() {
                    /* end of inlined section */
  si_0x1a8120(1, 0xffff);
  return;
}

// 0x1a8a18 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a8a18(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CProximityCheckNode__ILifeNode__38___Create, EFactoryType_ProximityCheckLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CProximityCheckNode), alignof(CProximityCheckNode) > 8 ? alignof(CProximityCheckNode) : 8); // PS2: 0x50, 8 (PS2 sizeof)
	}
}


// 0x1a8d18 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ProximityCheckNode.cppXzaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ProximityCheckNode_cppXzaaaa() {
                    /* end of inlined section */
  si_0x1a8a18(1, 0xffff);
  return;
}

// 0x1a8f38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a8f38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CStatusWatchNode__ILifeNode__38___Create, EFactoryType_StatusWatchNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CStatusWatchNode), alignof(CStatusWatchNode) > 8 ? alignof(CStatusWatchNode) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1a9128 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_StatusWatch.cpp5laaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_StatusWatch_cpp5laaaa() {
                    /* end of inlined section */
  si_0x1a8f38(1, 0xffff);
  return;
}

// 0x1a97c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a97c8(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
	}
}


// 0x1a9bc8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_lifeNodeCharacter.cppkOaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_lifeNodeCharacter_cppkOaaaa() {
                    /* end of inlined section */
  si_0x1a97c8(1, 0xffff);
  return;
}

// 0x1a9be8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a9be8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__DrawWeapon__Class__ILifeNode__38___Create, EFactoryType_CharacterDrawWeaponLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Character__DrawWeapon__Class), alignof(Life__Node__Character__DrawWeapon__Class) > 8 ? alignof(Life__Node__Character__DrawWeapon__Class) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1a9de8 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_Character_DrawWeapon_CharacterDrawWeaponNode.cppyBaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_Character_DrawWeapon_CharacterDrawWeaponNode_cppyBaaaa() {
                    /* end of inlined section */
  si_0x1a9be8(1, 0xffff);
  return;
}

// 0x1aa428 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1aa428(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__Shoot__Class__ILifeNode__39___Create, EFactoryType_CharacterShootLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__Shoot__Class), alignof(Life__Node__Character__Shoot__Class) > 8 ? alignof(Life__Node__Character__Shoot__Class) : 8); // PS2: 0xa0, 8 (PS2 sizeof)
	}
}


// 0x1aa4d0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Shoot_CharacterShootNode.cppKuaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Shoot_CharacterShootNode_cppKuaaaa() {
                    /* end of inlined section */
  si_0x1aa428(1, 0xffff);
  return;
}

// 0x1abf78 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1abf78(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__GetInToVehicle__Class__ILifeNode__39___Create, EFactoryType_CharacterGetInToVehicleLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__GetInToVehicle__Class), alignof(Life__Node__Character__GetInToVehicle__Class) > 0x10 ? alignof(Life__Node__Character__GetInToVehicle__Class) : 0x10); // PS2: 0xf0, 0x10 (PS2 sizeof)
	}
}


// 0x1ac1c0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_GetInToVehicle_CharacterGetIntoVehicleNode.cppwFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_GetInToVehicle_CharacterGetIntoVehicleNode_cppwFaaaa() {
                    /* end of inlined section */
  si_0x1abf78(1, 0xffff);
  return;
}

// 0x1ac958 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ac958(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__GetOutOfVehicle__Class__ILifeNode__39___Create, EFactoryType_CharacterGetOutOfVehicleLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__GetOutOfVehicle__Class), alignof(Life__Node__Character__GetOutOfVehicle__Class) > 0x10 ? alignof(Life__Node__Character__GetOutOfVehicle__Class) : 0x10); // PS2: 0xa0, 0x10 (PS2 sizeof)
	}
}


// 0x1aca88 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_GetOutOfVehicle_CharacterGetOutOfVehicleNode.cppZNaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_GetOutOfVehicle_CharacterGetOutOfVehicleNode_cppZNaaaa() {
                    /* end of inlined section */
  si_0x1ac958(1, 0xffff);
  return;
}

// 0x1ad128 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ad128(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__Target__Class__ILifeNode__39___Create, EFactoryType_CharacterTargetLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__Target__Class), alignof(Life__Node__Character__Target__Class) > 0x10 ? alignof(Life__Node__Character__Target__Class) : 0x10); // PS2: 0xa0, 0x10 (PS2 sizeof)
	}
}


// 0x1ad280 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Target_characterTargetNode.cpp8waaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Target_characterTargetNode_cpp8waaaa() {
                    /* end of inlined section */
  si_0x1ad128(1, 0xffff);
  return;
}

// 0x1ad738 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ad738(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__Face__Class__ILifeNode__38___Create, EFactoryType_CharacterFaceLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Character__Face__Class), alignof(Life__Node__Character__Face__Class) > 8 ? alignof(Life__Node__Character__Face__Class) : 8); // PS2: 0x58, 8 (PS2 sizeof)
	}
}


// 0x1ad948 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Face_characterFaceNode.cppJEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Face_characterFaceNode_cppJEaaaa() {
                    /* end of inlined section */
  si_0x1ad738(1, 0xffff);
  return;
}

// 0x1ad968 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ad968(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__Crouch__Class__ILifeNode__38___Create, EFactoryType_CharacterCrouchLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Character__Crouch__Class), alignof(Life__Node__Character__Crouch__Class) > 8 ? alignof(Life__Node__Character__Crouch__Class) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1adb88 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_Character_Crouch_CharacterCrouchNode.cpplNaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_Character_Crouch_CharacterCrouchNode_cpplNaaaa() {
                    /* end of inlined section */
  si_0x1ad968(1, 0xffff);
  return;
}

// 0x1ae7b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ae7b8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__PathMove__Class__ILifeNode__39___Create, EFactoryType_CharacterPathMoveLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__PathMove__Class), alignof(Life__Node__Character__PathMove__Class) > 0x10 ? alignof(Life__Node__Character__PathMove__Class) : 0x10); // PS2: 0x100, 0x10 (PS2 sizeof)
	}
}


// 0x1aea28 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Path_Move_CharacterPathMoveNode.cpperaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Path_Move_CharacterPathMoveNode_cpperaaaa() {
                    /* end of inlined section */
  si_0x1ae7b8(1, 0xffff);
  return;
}

// 0x1af9c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1af9c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__PathAttack__Class__ILifeNode__39___Create, EFactoryType_CharacterPathAttackLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__PathAttack__Class), alignof(Life__Node__Character__PathAttack__Class) > 0x10 ? alignof(Life__Node__Character__PathAttack__Class) : 0x10); // PS2: 0x160, 0x10 (PS2 sizeof)
	}
}


// 0x1afb28 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Path_Attack_CharacterPathAttackNode.cpphFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Path_Attack_CharacterPathAttackNode_cpphFaaaa() {
                    /* end of inlined section */
  si_0x1af9c8(1, 0xffff);
  return;
}

// 0x1b05f8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b05f8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__FaceDrawTargetShoot__Class__ILifeNode__39___Create, EFactoryType_CharacterFaceDrawTargetShootLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__FaceDrawTargetShoot__Class), alignof(Life__Node__Character__FaceDrawTargetShoot__Class) > 0x10 ? alignof(Life__Node__Character__FaceDrawTargetShoot__Class) : 0x10); // PS2: 0x100, 0x10 (PS2 sizeof)
	}
}


// 0x1b0708 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_FaceDrawTargetShoot_characterFaceDrawTargetShootNode.cppLzaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_FaceDrawTargetShoot_characterFaceDrawTargetShootNode_cppLzaaaa() {
                    /* end of inlined section */
  si_0x1b05f8(1, 0xffff);
  return;
}

// 0x1b0ff0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b0ff0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__FaceDrawTarget__Class__ILifeNode__39___Create, EFactoryType_CharacterFaceDrawTargetLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__FaceDrawTarget__Class), alignof(Life__Node__Character__FaceDrawTarget__Class) > 0x10 ? alignof(Life__Node__Character__FaceDrawTarget__Class) : 0x10); // PS2: 0xf0, 0x10 (PS2 sizeof)
	}
}


// 0x1b10f8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_FaceDrawTarget_characterFaceDrawTargetNode.cppcBaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_FaceDrawTarget_characterFaceDrawTargetNode_cppcBaaaa() {
                    /* end of inlined section */
  si_0x1b0ff0(1, 0xffff);
  return;
}

// 0x1b11e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b11e8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__Animation__Class__ILifeNode__38___Create, EFactoryType_CharacterAnimationLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Character__Animation__Class), alignof(Life__Node__Character__Animation__Class) > 8 ? alignof(Life__Node__Character__Animation__Class) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b1548 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Animation_characterAnimationNode.cppYFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Animation_characterAnimationNode_cppYFaaaa() {
                    /* end of inlined section */
  si_0x1b11e8(1, 0xffff);
  return;
}

// 0x1b1e28 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b1e28(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__Attack__Class__ILifeNode__39___Create, EFactoryType_CharacterAttackLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__Attack__Class), alignof(Life__Node__Character__Attack__Class) > 0x10 ? alignof(Life__Node__Character__Attack__Class) : 0x10); // PS2: 0x160, 0x10 (PS2 sizeof)
	}
}


// 0x1b1f68 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_Attack_CharacterAttackNode.cppLDaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_Attack_CharacterAttackNode_cppLDaaaa() {
                    /* end of inlined section */
  si_0x1b1e28(1, 0xffff);
  return;
}

// 0x1b1f88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b1f88(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Character__SoundControl__Class__ILifeNode__39___Create, EFactoryType_CharacterSoundControlLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Character__SoundControl__Class), alignof(Life__Node__Character__SoundControl__Class) > 8 ? alignof(Life__Node__Character__SoundControl__Class) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1b2138 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_SoundControl_CharacterSoundControlNode.cppOGaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Character_SoundControl_CharacterSoundControlNode_cppOGaaaa() {
                    /* end of inlined section */
  si_0x1b1f88(1, 0xffff);
  return;
}

// 0x1b2388 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b2388(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Converter__ILifeNode__38___Create, EFactoryType_LifeNode_Converter);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Converter), alignof(CLifeNode_Converter) > 8 ? alignof(CLifeNode_Converter) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1b2430 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Converter.cpp5Eaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Converter_cpp5Eaaaa() {
                    /* end of inlined section */
  si_0x1b2388(1, 0xffff);
  return;
}

// 0x1b25e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b25e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CounterControl__ILifeNode__38___Create, EFactoryType_LifeNode_CounterControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CounterControl), alignof(CLifeNode_CounterControl) > 8 ? alignof(CLifeNode_CounterControl) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b2628 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_CounterControl.cppROaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_CounterControl_cppROaaaa() {
                    /* end of inlined section */
  si_0x1b25e0(1, 0xffff);
  return;
}

// 0x1b2648 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b2648(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CounterWatch__ILifeNode__38___Create, EFactoryType_LifeNode_CounterWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CounterWatch), alignof(CLifeNode_CounterWatch) > 8 ? alignof(CLifeNode_CounterWatch) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b28d8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_CounterWatch.cpp7Faaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_CounterWatch_cpp7Faaaa() {
                    /* end of inlined section */
  si_0x1b2648(1, 0xffff);
  return;
}

// 0x1b28f8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b28f8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_GroupBroadcast__ILifeNode__38___Create, EFactoryType_LifeNode_GroupBroadcast);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_GroupBroadcast), alignof(CLifeNode_GroupBroadcast) > 8 ? alignof(CLifeNode_GroupBroadcast) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1b29a0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_GroupBroadcast.cppLJaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_GroupBroadcast_cppLJaaaa() {
                    /* end of inlined section */
  si_0x1b28f8(1, 0xffff);
  return;
}

// 0x1b29c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b29c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Iterator__ILifeNode__38___Create, EFactoryType_LifeNode_Iterator);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Iterator), alignof(CLifeNode_Iterator) > 8 ? alignof(CLifeNode_Iterator) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b2aa0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Iterator.cppoDaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Iterator_cppoDaaaa() {
                    /* end of inlined section */
  si_0x1b29c0(1, 0xffff);
  return;
}

// 0x1b2ac0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b2ac0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Random__ILifeNode__38___Create, EFactoryType_LifeNode_Random);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Random), alignof(CLifeNode_Random) > 8 ? alignof(CLifeNode_Random) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b2c90 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Random.cppFNaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Random_cppFNaaaa() {
                    /* end of inlined section */
  si_0x1b2ac0(1, 0xffff);
  return;
}

// 0x1b2cb0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b2cb0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Tally__ILifeNode__38___Create, EFactoryType_LifeNode_Tally);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Tally), alignof(CLifeNode_Tally) > 8 ? alignof(CLifeNode_Tally) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b2dc0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Tally.cppaEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Tally_cppaEaaaa() {
                    /* end of inlined section */
  si_0x1b2cb0(1, 0xffff);
  return;
}

// 0x1b2de0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b2de0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Timer__ILifeNode__38___Create, EFactoryType_LifeNode_Timer);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Timer), alignof(CLifeNode_Timer) > 8 ? alignof(CLifeNode_Timer) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b2fa8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Timer.cpp3Gaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Timer_cpp3Gaaaa() {
                    /* end of inlined section */
  si_0x1b2de0(1, 0xffff);
  return;
}

// 0x1b3100 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3100(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_RandomTimer__ILifeNode__38___Create, EFactoryType_LifeNode_RandomTimer);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_RandomTimer), alignof(CLifeNode_RandomTimer) > 8 ? alignof(CLifeNode_RandomTimer) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b3230 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_RandomTimer_LifeNode_RandomTimer.cppGAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_PureLogic_RandomTimer_LifeNode_RandomTimer_cppGAaaaa() {
                    /* end of inlined section */
  si_0x1b3100(1, 0xffff);
  return;
}

// 0x1b3c30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3c30(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_MissionFailed__ILifeNode__39___Create, EFactoryType_LifeNode_MissionFailed);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_MissionFailed), alignof(CLifeNode_MissionFailed) > 0x10 ? alignof(CLifeNode_MissionFailed) : 0x10); // PS2: 0x80, 0x10 (PS2 sizeof)
	}
}


// 0x1b3e48 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionFailed.cppwyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionFailed_cppwyaaaa() {
                    /* end of inlined section */
  si_0x1b3c30(1, 0xffff);
  return;
}

// 0x1b3ff0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3ff0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeNode_VEditLaunch__ILifeNode___Create, EFactoryType_LifeNode_VEditLaunch);
	}
}


// 0x1b4108 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Unclassified_LifeNode_VEdit.cppoAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Unclassified_LifeNode_VEdit_cppoAaaaa() {
                    /* end of inlined section */
  si_0x1b3ff0(1, 0xffff);
  return;
}

// 0x1b4128 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b4128(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__Crouched__Class__ILifeNode__38___Create, EFactoryType_CharacterWatchCrouched);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__Crouched__Class), alignof(Life__Node__Watch__Crouched__Class) > 8 ? alignof(Life__Node__Watch__Crouched__Class) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b43c0 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_Crouched_WatchCrouchedNode.cpp1uaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_Crouched_WatchCrouchedNode_cpp1uaaaa() {
                    /* end of inlined section */
  si_0x1b4128(1, 0xffff);
  return;
}

// 0x1b49f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b49f0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__TargetedByPlayer__Class__ILifeNode__38___Create, EFactoryType_CharacterWatchTargetedByPlayer);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__TargetedByPlayer__Class), alignof(Life__Node__Watch__TargetedByPlayer__Class) > 8 ? alignof(Life__Node__Watch__TargetedByPlayer__Class) : 8); // PS2: 0x58, 8 (PS2 sizeof)
	}
}


// 0x1b4cd0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_CharacterWatch_TargetedByPlayer_WatchTargetedByPlayerNode.cppvHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_CharacterWatch_TargetedByPlayer_WatchTargetedByPlayerNode_cppvHaaaa() {
                    /* end of inlined section */
  si_0x1b49f0(1, 0xffff);
  return;
}

// 0x1b4f38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b4f38(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__FacedByPlayer__Class__ILifeNode__38___Create, EFactoryType_CharacterWatchFacedByPlayer);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__FacedByPlayer__Class), alignof(Life__Node__Watch__FacedByPlayer__Class) > 8 ? alignof(Life__Node__Watch__FacedByPlayer__Class) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b5200 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_CharacterWatch_FacedByPlayer_WatchFacedByPlayerNode.cpp1maaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_CharacterWatch_FacedByPlayer_WatchFacedByPlayerNode_cpp1maaaa() {
                    /* end of inlined section */
  si_0x1b4f38(1, 0xffff);
  return;
}

// 0x1b5220 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b5220(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__WeaponDrawn__Class__ILifeNode__38___Create, EFactoryType_CharacterWatchWeaponDrawn);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__WeaponDrawn__Class), alignof(Life__Node__Watch__WeaponDrawn__Class) > 8 ? alignof(Life__Node__Watch__WeaponDrawn__Class) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b54b0 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_WeaponDrawn_WatchWeaponDrawnNode.cppcPaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_WeaponDrawn_WatchWeaponDrawnNode_cppcPaaaa() {
                    /* end of inlined section */
  si_0x1b5220(1, 0xffff);
  return;
}

// 0x1b5988 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b5988(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_IsInVehicle__ILifeNode__38___Create, EFactoryType_LifeNode_IsInVehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_IsInVehicle), alignof(CLifeNode_IsInVehicle) > 8 ? alignof(CLifeNode_IsInVehicle) : 8); // PS2: 0x48, 8 (PS2 sizeof)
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
	}
}


// 0x1b5c50 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_CharacterWatch_IsInVehicle_LifeNode_IsInVehicle.cpp0Aaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_CharacterWatch_IsInVehicle_LifeNode_IsInVehicle_cpp0Aaaaa() {
                    /* end of inlined section */
  si_0x1b5988(1, 0xffff);
  return;
}

// 0x1b61e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b61e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__LineOfSight__Class__ILifeNode__38___Create, EFactoryType_CharacterLineOfSight);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__LineOfSight__Class), alignof(Life__Node__Watch__LineOfSight__Class) > 8 ? alignof(Life__Node__Watch__LineOfSight__Class) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1b63c0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_CharacterWatch_LineofSight_WatchLineOfSightNode.cpp5Daaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_CharacterWatch_LineofSight_WatchLineOfSightNode_cpp5Daaaa() {
                    /* end of inlined section */
  si_0x1b61e0(1, 0xffff);
  return;
}

// 0x1b63e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b63e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__Reloading__Class__ILifeNode__38___Create, EFactoryType_CharacterReloading);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__Reloading__Class), alignof(Life__Node__Watch__Reloading__Class) > 8 ? alignof(Life__Node__Watch__Reloading__Class) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1b6678 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_IsReloading_WatchReloading.cppxMaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_IsReloading_WatchReloading_cppxMaaaa() {
                    /* end of inlined section */
  si_0x1b63e0(1, 0xffff);
  return;
}

// 0x1b6938 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b6938(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__Alerted__Class__ILifeNode__39___Create, EFactoryType_CharacterAlerted);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Watch__Alerted__Class), alignof(Life__Node__Watch__Alerted__Class) > 8 ? alignof(Life__Node__Watch__Alerted__Class) : 8); // PS2: 0x68, 8 (PS2 sizeof)
	}
}


// 0x1b6c18 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_CharacterWatch_Alerted_WatchAlertedNode.cpp4Haaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_CharacterWatch_Alerted_WatchAlertedNode_cpp4Haaaa() {
                    /* end of inlined section */
  si_0x1b6938(1, 0xffff);
  return;
}

// 0x1b6c38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b6c38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Watch__IsShooting__Class__ILifeNode__38___Create, EFactoryType_CharacterWatchIsShooting);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Watch__IsShooting__Class), alignof(Life__Node__Watch__IsShooting__Class) > 8 ? alignof(Life__Node__Watch__IsShooting__Class) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b6ed0 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_IsShooting_WatchIsShootingNode.cppLMaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_CharacterWatch_IsShooting_WatchIsShootingNode_cppLMaaaa() {
                    /* end of inlined section */
  si_0x1b6c38(1, 0xffff);
  return;
}

// 0x1b7800 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b7800(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Vehicle__PathMove__Class__ILifeNode__39___Create, EFactoryType_VehiclePathMoveLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(Life__Node__Vehicle__PathMove__Class), alignof(Life__Node__Vehicle__PathMove__Class) > 0x10 ? alignof(Life__Node__Vehicle__PathMove__Class) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1b79b0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_PathMove_VehiclePathMoveNode.cppnwaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_PathMove_VehiclePathMoveNode_cppnwaaaa() {
                    /* end of inlined section */
  si_0x1b7800(1, 0xffff);
  return;
}

// 0x1b7f90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b7f90(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAIGoto__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleAIGoto);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleAIGoto), alignof(CLifeNode_VehicleAIGoto) > 8 ? alignof(CLifeNode_VehicleAIGoto) : 8); // PS2: 0x60, 8 (PS2 sizeof)
	}
}


// 0x1b8130 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Goto_LifeNode_VehicleAIGoto.cppoCaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Goto_LifeNode_VehicleAIGoto_cppoCaaaa() {
                    /* end of inlined section */
  si_0x1b7f90(1, 0xffff);
  return;
}

// 0x1b8578 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b8578(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAIChase__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleAIChase);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleAIChase), alignof(CLifeNode_VehicleAIChase) > 8 ? alignof(CLifeNode_VehicleAIChase) : 8); // PS2: 0x58, 8 (PS2 sizeof)
	}
}


// 0x1b87c8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Chase_LifeNode_VehicleAIChase.cppqvaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Chase_LifeNode_VehicleAIChase_cppqvaaaa() {
                    /* end of inlined section */
  si_0x1b8578(1, 0xffff);
  return;
}

// 0x1b91e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b91e0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAIRaceTrack__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleAIRacetrack);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleAIRaceTrack), alignof(CLifeNode_VehicleAIRaceTrack) > 8 ? alignof(CLifeNode_VehicleAIRaceTrack) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b9458 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Racetrack_LifeNode_VehicleAIRaceTrack.cpp2taaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Racetrack_LifeNode_VehicleAIRaceTrack_cpp2taaaa() {
                    /* end of inlined section */
  si_0x1b91e0(1, 0xffff);
  return;
}

// 0x1b9478 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b9478(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAIStop__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleAIStop);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleAIStop), alignof(CLifeNode_VehicleAIStop) > 8 ? alignof(CLifeNode_VehicleAIStop) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1b9588 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Stop_LifeNode_VehicleAIStop.cppwHaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Stop_LifeNode_VehicleAIStop_cppwHaaaa() {
                    /* end of inlined section */
  si_0x1b9478(1, 0xffff);
  return;
}

// 0x1ba8b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ba8b8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAINegotiator__ILifeNode__39___Create, EFactoryType_LifeNode_VehicleAINegotiator);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_VehicleAINegotiator), alignof(CLifeNode_VehicleAINegotiator) > 0x10 ? alignof(CLifeNode_VehicleAINegotiator) : 0x10); // PS2: 0x90, 0x10 (PS2 sizeof)
	}
}


// 0x1baa58 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Negotiator_LifeNode_VehicleAINegotiator.cpploaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Negotiator_LifeNode_VehicleAINegotiator_cpploaaaa() {
                    /* end of inlined section */
  si_0x1ba8b8(1, 0xffff);
  return;
}

// 0x1bb3d8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bb3d8(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Helicopter__PathMove__Class__ILifeNode__38___Create, EFactoryType_HelicopterPathMoveLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Helicopter__PathMove__Class), alignof(Life__Node__Helicopter__PathMove__Class) > 8 ? alignof(Life__Node__Helicopter__PathMove__Class) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1bb5a8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_HelicopterPathMove_helicopterPathMoveNode.cppZAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_HelicopterPathMove_helicopterPathMoveNode_cppZAaaaa() {
                    /* end of inlined section */
  si_0x1bb3d8(1, 0xffff);
  return;
}

// 0x1bb5c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bb5c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_DebugText__ILifeNode__38___Create, EFactoryType_LifeNode_DebugText);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_DebugText), alignof(CLifeNode_DebugText) > 8 ? alignof(CLifeNode_DebugText) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1bb620 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_DebugText_LifeNode_DebugText.cppIwaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_DebugText_LifeNode_DebugText_cppIwaaaa() {
                    /* end of inlined section */
  si_0x1bb5c8(1, 0xffff);
  return;
}

// 0x1bb710 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bb710(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_DisplayMessage__ILifeNode__38___Create, EFactoryType_LifeNode_DisplayMessage);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_DisplayMessage), alignof(CLifeNode_DisplayMessage) > 8 ? alignof(CLifeNode_DisplayMessage) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1bb958 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_DisplayMessage_LifeNode_DisplayMessage.cpplSaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_DisplayMessage_LifeNode_DisplayMessage_cpplSaaaa() {
                    /* end of inlined section */
  si_0x1bb710(1, 0xffff);
  return;
}

// 0x1bbf00 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bbf00(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PlayAudio__ILifeNode__39___Create, EFactoryType_LifeNode_PlayAudio);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_PlayAudio), alignof(CLifeNode_PlayAudio) > 0x10 ? alignof(CLifeNode_PlayAudio) : 0x10); // PS2: 0xb0, 0x10 (PS2 sizeof)
	}
}


// 0x1bc1a0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_PlayAudio_LifeNode_PlayAudio.cppSJaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_PlayAudio_LifeNode_PlayAudio_cppSJaaaa() {
                    /* end of inlined section */
  si_0x1bbf00(1, 0xffff);
  return;
}

// 0x1bd6f8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bd6f8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_TutorialMessage__ILifeNode__39___Create, EFactoryType_LifeNode_TutorialMessage);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_TutorialMessage), alignof(CLifeNode_TutorialMessage) > 0x10 ? alignof(CLifeNode_TutorialMessage) : 0x10); // PS2: 0x140, 0x10 (PS2 sizeof)
	}
}


// 0x1bd858 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Tutorial_LifeNode_TutorialMessage.cppDJaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Tutorial_LifeNode_TutorialMessage_cppDJaaaa() {
                    /* end of inlined section */
  si_0x1bd6f8(1, 0xffff);
  return;
}

// 0x1bdbe0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bdbe0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDBarControl__ILifeNode__38___Create, EFactoryType_LifeNode_HUDBarControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDBarControl), alignof(CLifeNode_HUDBarControl) > 0x10 ? alignof(CLifeNode_HUDBarControl) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1bdc88 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Control_LifeNode_HUDBarControl.cppSLaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Control_LifeNode_HUDBarControl_cppSLaaaa() {
                    /* end of inlined section */
  si_0x1bdbe0(1, 0xffff);
  return;
}

// 0x1be040 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1be040(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDBarInitialise__ILifeNode__39___Create, EFactoryType_LifeNode_HUDBarInitialise);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_HUDBarInitialise), alignof(CLifeNode_HUDBarInitialise) > 8 ? alignof(CLifeNode_HUDBarInitialise) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1be130 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Initialise_LifeNode_HUDBarInitialise.cppsHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Initialise_LifeNode_HUDBarInitialise_cppsHaaaa() {
                    /* end of inlined section */
  si_0x1be040(1, 0xffff);
  return;
}

// 0x1be2d8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1be2d8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDBarWatch__ILifeNode__38___Create, EFactoryType_LifeNode_HUDBarWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDBarWatch), alignof(CLifeNode_HUDBarWatch) > 8 ? alignof(CLifeNode_HUDBarWatch) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1be430 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Watch_LifeNode_HUDBarWatch.cppZAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Watch_LifeNode_HUDBarWatch_cppZAaaaa() {
                    /* end of inlined section */
  si_0x1be2d8(1, 0xffff);
  return;
}

// 0x1be758 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1be758(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDClockControl__ILifeNode__38___Create, EFactoryType_LifeNode_HUDClockControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDClockControl), alignof(CLifeNode_HUDClockControl) > 8 ? alignof(CLifeNode_HUDClockControl) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1be8f8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Control_LifeNode_HUDClockControl.cpp8xaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Control_LifeNode_HUDClockControl_cpp8xaaaa() {
                    /* end of inlined section */
  si_0x1be758(1, 0xffff);
  return;
}

// 0x1bea48 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bea48(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDClockWatch__ILifeNode__38___Create, EFactoryType_LifeNode_HUDClockWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDClockWatch), alignof(CLifeNode_HUDClockWatch) > 8 ? alignof(CLifeNode_HUDClockWatch) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1bec38 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Watch_LifeNode_HUDClockWatch.cpppHaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Watch_LifeNode_HUDClockWatch_cpppHaaaa() {
                    /* end of inlined section */
  si_0x1bea48(1, 0xffff);
  return;
}

// 0x1bedc8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bedc8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDDistanceControl__ILifeNode__38___Create, EFactoryType_LifeNode_HUDDistanceControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDDistanceControl), alignof(CLifeNode_HUDDistanceControl) > 8 ? alignof(CLifeNode_HUDDistanceControl) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1bef18 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_DistanceControl_LifeNode_HUDDistanceControl.cpp9Maaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_DistanceControl_LifeNode_HUDDistanceControl_cpp9Maaaa() {
                    /* end of inlined section */
  si_0x1bedc8(1, 0xffff);
  return;
}

// 0x1bffc0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bffc0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDLapCounterControl__ILifeNode__40___Create, EFactoryType_LifeNode_HUDLapCounterControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Large, sizeof(CLifeNode_HUDLapCounterControl), alignof(CLifeNode_HUDLapCounterControl) > 0x10 ? alignof(CLifeNode_HUDLapCounterControl) : 0x10); // PS2: 0x1a0, 0x10 (PS2 sizeof)
	}
}


// 0x1c00c8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_LapCounter_Control_LifeNode_LapCounterControl.cppyIaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_LapCounter_Control_LifeNode_LapCounterControl_cppyIaaaa() {
                    /* end of inlined section */
  si_0x1bffc0(1, 0xffff);
  return;
}

// 0x1c0290 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c0290(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDLapCounterWatch__ILifeNode__38___Create, EFactoryType_LifeNode_HUDLapCounterWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDLapCounterWatch), alignof(CLifeNode_HUDLapCounterWatch) > 8 ? alignof(CLifeNode_HUDLapCounterWatch) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1c0488 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_LapCounter_Watch_LifeNode_LapCounterWatch.cppgKaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_LapCounter_Watch_LifeNode_LapCounterWatch_cppgKaaaa() {
                    /* end of inlined section */
  si_0x1c0290(1, 0xffff);
  return;
}

// 0x1c0578 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c0578(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HUDItemFlash__ILifeNode__38___Create, EFactoryType_LifeNode_HUDItemFlash);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HUDItemFlash), alignof(CLifeNode_HUDItemFlash) > 8 ? alignof(CLifeNode_HUDItemFlash) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c0620 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Flash_LifeNode_HUDItemFlash.cppZxaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Flash_LifeNode_HUDItemFlash_cppZxaaaa() {
                    /* end of inlined section */
  si_0x1c0578(1, 0xffff);
  return;
}

// 0x1c0c60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c0c60(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PlayStreamedAudio__ILifeNode__39___Create, EFactoryType_LifeNode_PlayStreamedAudio);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_PlayStreamedAudio), alignof(CLifeNode_PlayStreamedAudio) > 8 ? alignof(CLifeNode_PlayStreamedAudio) : 8); // PS2: 0xd0, 8 (PS2 sizeof)
	}
}


// 0x1c0e50 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_PlayStreamedAudio_LifeNode_PlayStreamedAudio.cppULaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_PlayStreamedAudio_LifeNode_PlayStreamedAudio_cppULaaaa() {
                    /* end of inlined section */
  si_0x1c0c60(1, 0xffff);
  return;
}

// 0x1c11d8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c11d8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CountdownIntro__ILifeNode__39___Create, EFactoryType_LifeNode_CountdownIntro);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_CountdownIntro), alignof(CLifeNode_CountdownIntro) > 0x10 ? alignof(CLifeNode_CountdownIntro) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1c1328 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Countdown_LifeNode_CountdownIntro.cppFJaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_Countdown_LifeNode_CountdownIntro_cppFJaaaa() {
                    /* end of inlined section */
  si_0x1c11d8(1, 0xffff);
  return;
}

// 0x1c13f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c13f0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_ScreenShake__ILifeNode__38___Create, EFactoryType_LifeNode_ScreenShake);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_ScreenShake), alignof(CLifeNode_ScreenShake) > 8 ? alignof(CLifeNode_ScreenShake) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c1538 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_ScreenShake_LifeNode_ScreenShake.cppczaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_ScreenShake_LifeNode_ScreenShake_cppczaaaa() {
                    /* end of inlined section */
  si_0x1c13f0(1, 0xffff);
  return;
}

// 0x1c1640 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c1640(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_MusicControl__ILifeNode__38___Create, EFactoryType_LifeNode_MusicControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_MusicControl), alignof(CLifeNode_MusicControl) > 8 ? alignof(CLifeNode_MusicControl) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c1790 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_MusicControl_LifeNode_MusicControl.cppmDaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_MusicControl_LifeNode_MusicControl_cppmDaaaa() {
                    /* end of inlined section */
  si_0x1c1640(1, 0xffff);
  return;
}

// 0x1c1ae0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c1ae0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CharacterWatch__ILifeNode__38___Create, EFactoryType_LifeNode_CharacterWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CharacterWatch), alignof(CLifeNode_CharacterWatch) > 8 ? alignof(CLifeNode_CharacterWatch) : 8); // PS2: 0x50, 8 (PS2 sizeof)
	}
}


// 0x1c1d78 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Character_LifeNode_CharacterWatch.cpppIaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Character_LifeNode_CharacterWatch_cpppIaaaa() {
                    /* end of inlined section */
  si_0x1c1ae0(1, 0xffff);
  return;
}

// 0x1c27e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c27e8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleWatch__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleWatch), alignof(CLifeNode_VehicleWatch) > 8 ? alignof(CLifeNode_VehicleWatch) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1c2830 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Vehicle_LifeNode_VehicleWatch.cppNAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Vehicle_LifeNode_VehicleWatch_cppNAaaaa() {
                    /* end of inlined section */
  si_0x1c27e8(1, 0xffff);
  return;
}

// 0x1c2b08 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c2b08(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VolumeWatch__ILifeNode__38___Create, EFactoryType_LifeNode_VolumeWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VolumeWatch), alignof(CLifeNode_VolumeWatch) > 8 ? alignof(CLifeNode_VolumeWatch) : 8); // PS2: 0x40, 8 (PS2 sizeof)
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
	}
}


// 0x1c2de8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Volume_LifeNode_VolumeWatch.cppiCaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Volume_LifeNode_VolumeWatch_cppiCaaaa() {
                    /* end of inlined section */
  si_0x1c2b08(1, 0xffff);
  return;
}

// 0x1c2fa8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c2fa8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CollisionWatch__ILifeNode__38___Create, EFactoryType_LifeNode_CollisionWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CollisionWatch), alignof(CLifeNode_CollisionWatch) > 8 ? alignof(CLifeNode_CollisionWatch) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1c3228 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Collision_LifeNode_CollisionWatch.cpp2Oaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Collision_LifeNode_CollisionWatch_cpp2Oaaaa() {
                    /* end of inlined section */
  si_0x1c2fa8(1, 0xffff);
  return;
}

// 0x1c3320 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c3320(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PropWatch__ILifeNode__38___Create, EFactoryType_LifeNode_PropWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PropWatch), alignof(CLifeNode_PropWatch) > 8 ? alignof(CLifeNode_PropWatch) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c3508 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Prop_LifeNode_PropWatch.cpp0xaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Prop_LifeNode_PropWatch_cpp0xaaaa() {
                    /* end of inlined section */
  si_0x1c3320(1, 0xffff);
  return;
}

// 0x1c3528 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c3528(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CollectableWatch__ILifeNode__38___Create, EFactoryType_LifeNode_CollectableWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CollectableWatch), alignof(CLifeNode_CollectableWatch) > 8 ? alignof(CLifeNode_CollectableWatch) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c3748 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorWatches_Collectable_LifeNode_CollectableWatch.cppYpaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorWatches_Collectable_LifeNode_CollectableWatch_cppYpaaaa() {
                    /* end of inlined section */
  si_0x1c3528(1, 0xffff);
  return;
}

// 0x1c3768 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c3768(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_SwitchWatch__ILifeNode__38___Create, EFactoryType_LifeNode_SwitchWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_SwitchWatch), alignof(CLifeNode_SwitchWatch) > 8 ? alignof(CLifeNode_SwitchWatch) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c3900 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorWatches_Switch_LifeNode_SwitchWatch.cpptBaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorWatches_Switch_LifeNode_SwitchWatch_cpptBaaaa() {
                    /* end of inlined section */
  si_0x1c3768(1, 0xffff);
  return;
}

// 0x1c39e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c39e0(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HelicopterWatch__ILifeNode__38___Create, EFactoryType_LifeNode_HelicopterWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HelicopterWatch), alignof(CLifeNode_HelicopterWatch) > 8 ? alignof(CLifeNode_HelicopterWatch) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1c3c98 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Helicopter_LifeNode_HelicopterWatch.cppUvaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Helicopter_LifeNode_HelicopterWatch_cppUvaaaa() {
                    /* end of inlined section */
  si_0x1c39e0(1, 0xffff);
  return;
}

// 0x1c3d88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c3d88(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_ChaserWatch__ILifeNode__38___Create, EFactoryType_LifeNode_ChaserWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_ChaserWatch), alignof(CLifeNode_ChaserWatch) > 8 ? alignof(CLifeNode_ChaserWatch) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c3f70 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Chaser_LifeNode_ChaserWatch.cpppDaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorWatches_Chaser_LifeNode_ChaserWatch_cpppDaaaa() {
                    /* end of inlined section */
  si_0x1c3d88(1, 0xffff);
  return;
}

// 0x1c3f90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c3f90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PlayFMV__ILifeNode__38___Create, EFactoryType_LifeNode_PlayFMV);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PlayFMV), alignof(CLifeNode_PlayFMV) > 8 ? alignof(CLifeNode_PlayFMV) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c40e0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayFMV_LifeNode_PlayFMV.cppPAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Progression_PlayFMV_LifeNode_PlayFMV_cppPAaaaa() {
                    /* end of inlined section */
  si_0x1c3f90(1, 0xffff);
  return;
}

// 0x1c50b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c50b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PlayerProfileControl__ILifeNode__38___Create, EFactoryType_LifeNode_PlayerProfileControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PlayerProfileControl), alignof(CLifeNode_PlayerProfileControl) > 0x10 ? alignof(CLifeNode_PlayerProfileControl) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1c5188 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileControl_LifeNode_PlayerProfileControl.cppHFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileControl_LifeNode_PlayerProfileControl_cppHFaaaa() {
                    /* end of inlined section */
  si_0x1c50b8(1, 0xffff);
  return;
}

// 0x1c5240 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c5240(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PlayerProfileWatch__ILifeNode__38___Create, EFactoryType_LifeNode_PlayerProfileWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PlayerProfileWatch), alignof(CLifeNode_PlayerProfileWatch) > 8 ? alignof(CLifeNode_PlayerProfileWatch) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c5458 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileWatch_LifeNode_PlayerProfileWatch.cppiAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileWatch_LifeNode_PlayerProfileWatch_cppiAaaaa() {
                    /* end of inlined section */
  si_0x1c5240(1, 0xffff);
  return;
}

// 0x1c5678 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c5678(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_GiveWeapon__ILifeNode__38___Create, EFactoryType_LifeNode_GiveWeapon);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_GiveWeapon), alignof(CLifeNode_GiveWeapon) > 8 ? alignof(CLifeNode_GiveWeapon) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c57f8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_GiveWeapon_LifeNode_GiveWeapon.cppSNaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Progression_GiveWeapon_LifeNode_GiveWeapon_cppSNaaaa() {
                    /* end of inlined section */
  si_0x1c5678(1, 0xffff);
  return;
}

// 0x1c6550 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c6550(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleControl__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleControl), alignof(CLifeNode_VehicleControl) > 8 ? alignof(CLifeNode_VehicleControl) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c6598 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Vehicle_LifeNode_VehicleControl.cppTwaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Vehicle_LifeNode_VehicleControl_cppTwaaaa() {
                    /* end of inlined section */
  si_0x1c6550(1, 0xffff);
  return;
}

// 0x1c6870 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c6870(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Teleport__ILifeNode__38___Create, EFactoryType_LifeNode_Teleport);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Teleport), alignof(CLifeNode_Teleport) > 8 ? alignof(CLifeNode_Teleport) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1c69c8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Teleport_LifeNode_Teleport.cppTyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Teleport_LifeNode_Teleport_cppTyaaaa() {
                    /* end of inlined section */
  si_0x1c6870(1, 0xffff);
  return;
}

// 0x1c6c88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c6c88(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_FelonyControl__ILifeNode__38___Create, EFactoryType_LifeNode_FelonyControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_FelonyControl), alignof(CLifeNode_FelonyControl) > 8 ? alignof(CLifeNode_FelonyControl) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1c6ed0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Felony_LifeNode_FelonyControl.cppKLaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Felony_LifeNode_FelonyControl_cppKLaaaa() {
                    /* end of inlined section */
  si_0x1c6c88(1, 0xffff);
  return;
}

// 0x1c6ef0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c6ef0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_ActorSet__ILifeNode__38___Create, EFactoryType_LifeNode_ActorSet);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_ActorSet), alignof(CLifeNode_ActorSet) > 8 ? alignof(CLifeNode_ActorSet) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1c7020 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_ActorSet_LifeNode_ActorSet.cppjxaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_ActorSet_LifeNode_ActorSet_cppjxaaaa() {
                    /* end of inlined section */
  si_0x1c6ef0(1, 0xffff);
  return;
}

// 0x1c7158 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c7158(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CharacterHealth__ILifeNode__38___Create, EFactoryType_LifeNode_HealthControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CharacterHealth), alignof(CLifeNode_CharacterHealth) > 8 ? alignof(CLifeNode_CharacterHealth) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c7350 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_CharacterHealth_LifeNode_CharacterHealth.cppZwaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_CharacterHealth_LifeNode_CharacterHealth_cppZwaaaa() {
                    /* end of inlined section */
  si_0x1c7158(1, 0xffff);
  return;
}

// 0x1c7370 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c7370(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PropControl__ILifeNode__38___Create, EFactoryType_LifeNode_PropControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PropControl), alignof(CLifeNode_PropControl) > 0x10 ? alignof(CLifeNode_PropControl) : 0x10); // PS2: 0x40, 0x10 (PS2 sizeof)
	}
}


// 0x1c74e8 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropControl_LifeNode_PropControl.cppYsaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropControl_LifeNode_PropControl_cppYsaaaa() {
                    /* end of inlined section */
  si_0x1c7370(1, 0xffff);
  return;
}

// 0x1c7508 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c7508(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PropHide__ILifeNode__38___Create, EFactoryType_LifeNode_PropHide);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PropHide), alignof(CLifeNode_PropHide) > 8 ? alignof(CLifeNode_PropHide) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c76a0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropHide_LifeNode_PropHide.cppmKaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropHide_LifeNode_PropHide_cppmKaaaa() {
                    /* end of inlined section */
  si_0x1c7508(1, 0xffff);
  return;
}

// 0x1c77b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c77b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PropAnimation__ILifeNode__38___Create, EFactoryType_LifeNode_PropAnimation);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PropAnimation), alignof(CLifeNode_PropAnimation) > 8 ? alignof(CLifeNode_PropAnimation) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c78d8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Props_Animation_LifeNode_PropAnimation.cppVvaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Props_Animation_LifeNode_PropAnimation_cppVvaaaa() {
                    /* end of inlined section */
  si_0x1c77b8(1, 0xffff);
  return;
}

// 0x1c7a80 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c7a80(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PropMove__ILifeNode__38___Create, EFactoryType_LifeNode_PropMove);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PropMove), alignof(CLifeNode_PropMove) > 8 ? alignof(CLifeNode_PropMove) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1c7b40 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropMove_LifeNode_PropMove.cpppCaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropMove_LifeNode_PropMove_cpppCaaaa() {
                    /* end of inlined section */
  si_0x1c7a80(1, 0xffff);
  return;
}

// 0x1c7b60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c7b60(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_AttachObject__ILifeNode__38___Create, EFactoryType_LifeNode_AttachObject);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_AttachObject), alignof(CLifeNode_AttachObject) > 8 ? alignof(CLifeNode_AttachObject) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c7c58 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_AttachObject_LifeNode_AttachObject.cppivaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_AttachObject_LifeNode_AttachObject_cppivaaaa() {
                    /* end of inlined section */
  si_0x1c7b60(1, 0xffff);
  return;
}

// 0x1c7c78 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c7c78(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_TrainMove__ILifeNode__38___Create, EFactoryType_LifeNode_TrainMove);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_TrainMove), alignof(CLifeNode_TrainMove) > 8 ? alignof(CLifeNode_TrainMove) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c7e40 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_TrainMove_LifeNode_TrainMove.cppDCaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_TrainMove_LifeNode_TrainMove_cppDCaaaa() {
                    /* end of inlined section */
  si_0x1c7c78(1, 0xffff);
  return;
}

// 0x1c83a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c83a0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_RandomActorEnable__ILifeNode__39___Create, EFactoryType_LifeNode_RandomActorEnable);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_RandomActorEnable), alignof(CLifeNode_RandomActorEnable) > 0x10 ? alignof(CLifeNode_RandomActorEnable) : 0x10); // PS2: 0xb0, 0x10 (PS2 sizeof)
	}
}


// 0x1c8480 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_RandomActorEnable_LifeNode_RandomActorEnable.cpp3Caaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_RandomActorEnable_LifeNode_RandomActorEnable_cpp3Caaaa() {
                    /* end of inlined section */
  si_0x1c83a0(1, 0xffff);
  return;
}

// 0x1c84a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c84a0(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_HelicopterControl__ILifeNode__38___Create, EFactoryType_LifeNode_HelicopterControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_HelicopterControl), alignof(CLifeNode_HelicopterControl) > 8 ? alignof(CLifeNode_HelicopterControl) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c8720 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_Helicopter_LifeNode_HelicopterControl.cppZzaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_Helicopter_LifeNode_HelicopterControl_cppZzaaaa() {
                    /* end of inlined section */
  si_0x1c84a0(1, 0xffff);
  return;
}

// 0x1c8998 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c8998(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehiclePartControl__ILifeNode__38___Create, EFactoryType_LifeNode_VehiclePartControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehiclePartControl), alignof(CLifeNode_VehiclePartControl) > 8 ? alignof(CLifeNode_VehiclePartControl) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1c89e8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_VehiclePart_LifeNode_VehiclePartControl.cppqAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_VehiclePart_LifeNode_VehiclePartControl_cppqAaaaa() {
                    /* end of inlined section */
  si_0x1c8998(1, 0xffff);
  return;
}

// 0x1c8c28 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c8c28(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_DestroyActorsInVolume__ILifeNode__38___Create, EFactoryType_LifeNode_DestroyActorsInVolume);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_DestroyActorsInVolume), alignof(CLifeNode_DestroyActorsInVolume) > 8 ? alignof(CLifeNode_DestroyActorsInVolume) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c8ca8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Destroy_LifeNode_DestroyActorsInVolume.cppLLaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_ActorControl_Destroy_LifeNode_DestroyActorsInVolume_cppLLaaaa() {
                    /* end of inlined section */
  si_0x1c8c28(1, 0xffff);
  return;
}

// 0x1c8e30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c8e30(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CopControl__ILifeNode__38___Create, EFactoryType_LifeNode_CopControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CopControl), alignof(CLifeNode_CopControl) > 8 ? alignof(CLifeNode_CopControl) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c9008 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CopControl_LifeNode_CopControl.cppUxaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_CopControl_LifeNode_CopControl_cppUxaaaa() {
                    /* end of inlined section */
  si_0x1c8e30(1, 0xffff);
  return;
}

// 0x1c9478 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c9478(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CivilianTrafficOverride__ILifeNode__38___Create, EFactoryType_LifeNode_CivilianTrafficOverride);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CivilianTrafficOverride), alignof(CLifeNode_CivilianTrafficOverride) > 8 ? alignof(CLifeNode_CivilianTrafficOverride) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c95c0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianTraffic_Override_LifeNode_CivilianTrafficOverride.cppyAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_CivilianTraffic_Override_LifeNode_CivilianTrafficOverride_cppyAaaaa() {
                    /* end of inlined section */
  si_0x1c9478(1, 0xffff);
  return;
}

// 0x1c9848 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c9848(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Envrionment__TimeWatchNode__Class__ILifeNode__38___Create, EFactoryType_TimeWatchNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Envrionment__TimeWatchNode__Class), alignof(Life__Node__Envrionment__TimeWatchNode__Class) > 8 ? alignof(Life__Node__Envrionment__TimeWatchNode__Class) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1c9a18 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_TimeWatch_TimeWatchNode.cppuAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_TimeWatch_TimeWatchNode_cppuAaaaa() {
                    /* end of inlined section */
  si_0x1c9848(1, 0xffff);
  return;
}

// 0x1c9a38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c9a38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_Life__Node__Environment__SetTimeNode__Class__ILifeNode__38___Create, EFactoryType_SetTimeLifeNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(Life__Node__Environment__SetTimeNode__Class), alignof(Life__Node__Environment__SetTimeNode__Class) > 8 ? alignof(Life__Node__Environment__SetTimeNode__Class) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1c9bd0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_SetTime_SetTimeNode.cppEOaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_SetTime_SetTimeNode_cppEOaaaa() {
                    /* end of inlined section */
  si_0x1c9a38(1, 0xffff);
  return;
}

// 0x1c9ee8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c9ee8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VeditControl__ILifeNode__38___Create, EFactoryType_LifeNode_VEditControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VeditControl), alignof(CLifeNode_VeditControl) > 8 ? alignof(CLifeNode_VeditControl) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1ca020 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_VEdit_LifeNode_VeditControl.cppDBaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_VEdit_LifeNode_VeditControl_cppDBaaaa() {
                    /* end of inlined section */
  si_0x1c9ee8(1, 0xffff);
  return;
}

// 0x1ca8c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ca8c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_GoonVehicleControl__ILifeNode__38___Create, EFactoryType_LifeNode_GoonVehicleControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_GoonVehicleControl), alignof(CLifeNode_GoonVehicleControl) > 8 ? alignof(CLifeNode_GoonVehicleControl) : 8); // PS2: 0x58, 8 (PS2 sizeof)
	}
}


// 0x1ca910 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_GoonVehicleControl_LifeNode_GoonVehicleControl.cppWGaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_GoonVehicleControl_LifeNode_GoonVehicleControl_cppWGaaaa() {
                    /* end of inlined section */
  si_0x1ca8c0(1, 0xffff);
  return;
}

// 0x1cad60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cad60(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_DestroyCivilianTraffic__ILifeNode__38___Create, EFactoryType_LifeNode_DestroyCivilianTraffic);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_DestroyCivilianTraffic), alignof(CLifeNode_DestroyCivilianTraffic) > 8 ? alignof(CLifeNode_DestroyCivilianTraffic) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1caf00 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_DestroyCivilianTraffic_LifeNode_DestroyCivilianTraffic.cppvxaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_DestroyCivilianTraffic_LifeNode_DestroyCivilianTraffic_cppvxaaaa() {
                    /* end of inlined section */
  si_0x1cad60(1, 0xffff);
  return;
}

// 0x1cb088 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cb088(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_DestroyPedestrians__ILifeNode__38___Create, EFactoryType_LifeNode_DestroyPedestrians);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_DestroyPedestrians), alignof(CLifeNode_DestroyPedestrians) > 8 ? alignof(CLifeNode_DestroyPedestrians) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1cb200 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_DestroyPedestrians_LifeNode_DestroyPedestrians.cpp4Baaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_DestroyPedestrians_LifeNode_DestroyPedestrians_cpp4Baaaa() {
                    /* end of inlined section */
  si_0x1cb088(1, 0xffff);
  return;
}

// 0x1cb420 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cb420(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CivilianExclusion__ILifeNode__39___Create, EFactoryType_LifeNode_CivilianExclusion);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_CivilianExclusion), alignof(CLifeNode_CivilianExclusion) > 8 ? alignof(CLifeNode_CivilianExclusion) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1cb500 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianExclusion_LifeNode_CivilianExclusion.cpp1Haaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_CivilianExclusion_LifeNode_CivilianExclusion_cpp1Haaaa() {
                    /* end of inlined section */
  si_0x1cb420(1, 0xffff);
  return;
}

// 0x1cb520 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cb520(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CivilianVehicleTypeControl__ILifeNode__38___Create, EFactoryType_LifeNode_CivilianVehicleTypeControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CivilianVehicleTypeControl), alignof(CLifeNode_CivilianVehicleTypeControl) > 8 ? alignof(CLifeNode_CivilianVehicleTypeControl) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1cb670 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianVehicleType_LifeNode_CivilianVehicleTypeControl.cppqQaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_CivilianVehicleType_LifeNode_CivilianVehicleTypeControl_cppqQaaaa() {
                    /* end of inlined section */
  si_0x1cb520(1, 0xffff);
  return;
}

// 0x1cbf48 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cbf48(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CameraSelect__ILifeNode__38___Create, EFactoryType_LifeNode_CameraSelect);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CameraSelect), alignof(CLifeNode_CameraSelect) > 8 ? alignof(CLifeNode_CameraSelect) : 8); // PS2: 0x50, 8 (PS2 sizeof)
	}
}


// 0x1cc230 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Camera_CameraSelect_LifeNode_CameraSelect.cppUFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Camera_CameraSelect_LifeNode_CameraSelect_cppUFaaaa() {
                    /* end of inlined section */
  si_0x1cbf48(1, 0xffff);
  return;
}

// 0x1cc250 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cc250(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_TamperedVehicle__ILifeNode__38___Create, EFactoryType_LifeNode_TamperedVehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_TamperedVehicle), alignof(CLifeNode_TamperedVehicle) > 8 ? alignof(CLifeNode_TamperedVehicle) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1cc378 _GLOBAL_$I$create_node__Q22rit9singleton1Z19SLifeEventDebuggingz__Projects_Driver4_Life_Nodes_Specific_TamperedVehicle_LifeNode_TamperedVehicle.cpprCaaaa
void _GLOBAL__I_create_node__Q22rit9singleton1Z19SLifeEventDebuggingz__Projects_Driver4_Life_Nodes_Specific_TamperedVehicle_LifeNode_TamperedVehicle_cpprCaaaa() {
                    /* end of inlined section */
  si_0x1cc250(1, 0xffff);
  return;
}

// 0x1d1318 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d1318(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CPlayerDriverBehaviour__IPlayerDriverBehaviour___Create, EFactoryType_PlayerDriverBehaviour);
	}
}


// 0x1d1888 _GLOBAL_$I$z__Projects_Driver4_Life_Player_PlayerDriverBehaviour.cppuAaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Player_PlayerDriverBehaviour_cppuAaaaa() {
                    /* end of inlined section */
  si_0x1d1318(1, 0xffff);
  return;
}

// 0x1d3818 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d3818(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		g_softSaveData.m_bRestartPointSet = false;
		new ((void *)&g_softSaveData.characterStateData) SCharacterSoftSaveState();
		new ((void *)&g_softSaveData.vehicleStateData) SVehicleSoftSaveState();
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
		g_softSaveData.bHaveLifeEventVehicle = false;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		g_softSaveData.bActive = false;
		g_softSaveData.bHaveVehicle = false;
	}
}


// 0x1d3c00 _GLOBAL_$I$z__Projects_Driver4_Life_SoftSaves_SoftSave.cppRLaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_SoftSaves_SoftSave_cppRLaaaa() {
                    /* end of inlined section */
  si_0x1d3818(1, 0xffff);
  return;
}

// 0x1d3e38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d3e38(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLife_AIAntiTarget__CLife_AIAntiTarget__45___Create, EFactoryType_Life_AIAntiTarget);
		hamster__cage_detail__RegisterCagedType(ECageType_Life_AIAntiTarget, sizeof(CLife_AIAntiTarget), alignof(CLife_AIAntiTarget) > 0x10 ? alignof(CLife_AIAntiTarget) : 0x10); // PS2: 0x110, 0x10 (PS2 sizeof)
	}
}


// 0x1d4108 _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIAntiTarget.cpplBaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIAntiTarget_cpplBaaaa() {
                    /* end of inlined section */
  si_0x1d3e38(1, 0xffff);
  return;
}

// 0x1d4bc0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d4bc0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSystem_AIChaseCoordinator__CLifeSystem_AIChaseCoordinator___Create, ESingletonType_LifeSystem_AIChaseCoordinator);
	}
}


// 0x1d4de0 _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIChaseCoordinator.cppALaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIChaseCoordinator_cppALaaaa() {
                    /* end of inlined section */
  si_0x1d4bc0(1, 0xffff);
  return;
}

// 0x1d53c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d53c0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLife_AIPursuer__CLife_AIPursuer__43___Create, EFactoryType_Life_AIPursuer);
		hamster__cage_detail__RegisterCagedType(ECageType_Life_AIPursuer, sizeof(CLife_AIPursuer), alignof(CLife_AIPursuer) > 0x10 ? alignof(CLife_AIPursuer) : 0x10); // PS2: 0xf0, 0x10 (PS2 sizeof)
	}
}


// 0x1d55d0 _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIPursuer.cppyCaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIPursuer_cppyCaaaa() {
                    /* end of inlined section */
  si_0x1d53c0(1, 0xffff);
  return;
}

// 0x1d5808 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d5808(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLife_AITarget__CLife_AITarget__44___Create, EFactoryType_Life_AITarget);
		hamster__cage_detail__RegisterCagedType(ECageType_Life_AITarget, sizeof(CLife_AITarget), alignof(CLife_AITarget) > 0x10 ? alignof(CLife_AITarget) : 0x10); // PS2: 0x110, 0x10 (PS2 sizeof)
	}
}


// 0x1d5a10 _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AITarget.cppwOaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AITarget_cppwOaaaa() {
                    /* end of inlined section */
  si_0x1d5808(1, 0xffff);
  return;
}

// 0x1d73f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d73f0(int __initialize_p, int __priority) {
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
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCollectableManager__CCollectableManager___Create, ESingletonType_CollectableManager);
	}
}


// 0x1d7638 _GLOBAL_$I$z__Projects_Driver4_Life_Collectables_CollectableManager.cppjEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Collectables_CollectableManager_cppjEaaaa() {
                    /* end of inlined section */
  si_0x1d73f0(1, 0xffff);
  return;
}

// 0x1d7fa8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d7fa8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLoadingScreen__CLoadingScreen___Create, ESingletonType_LoadingScreen);
	}
}


// 0x1d80f0 _GLOBAL_$I$z__Projects_Driver4_LoadingScreen_CLoadingScreen.cppMCaaaa
void _GLOBAL__I_z__Projects_Driver4_LoadingScreen_CLoadingScreen_cppMCaaaa() {
                    /* end of inlined section */
  si_0x1d7fa8(1, 0xffff);
  return;
}

// 0x1d8360 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d8360(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CControllerStateTree__IState___Create, ESingletonType_ControllerStateTree);
	}
}


// 0x1d8390 _GLOBAL_$I$z__Projects_Driver4_MainState_CControllerStateTree.cpppKaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CControllerStateTree_cpppKaaaa() {
                    /* end of inlined section */
  si_0x1d8360(1, 0xffff);
  return;
}

// 0x1d8c30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d8c30(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CMoviePlayer__IMoviePlayer__26___Create, EFactoryType_MoviePlayer);
		hamster__cage_detail__RegisterCagedType(ECageType_MoviePlayer, sizeof(CMoviePlayer), alignof(CMoviePlayer) > 4 ? alignof(CMoviePlayer) : 4); // PS2: 0x48, 4 (PS2 sizeof)
	}
}


// 0x1d8d48 _GLOBAL_$I$z__Projects_Driver4_MainState_CMoviePlayer.cppjDaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CMoviePlayer_cppjDaaaa() {
                    /* end of inlined section */
  si_0x1d8c30(1, 0xffff);
  return;
}

// 0x1d8e40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d8e40(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_ChooseCity__IState___Create, EStateType_ChooseCity);
	}
}


// 0x1d8f38 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_ChooseCity.cppTIaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_ChooseCity_cppTIaaaa() {
                    /* end of inlined section */
  si_0x1d8e40(1, 0xffff);
  return;
}

// 0x1d9ad8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x1d9cf0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d9cf0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_GameAssets__IState___Create, EStateType_GameAssets);
	}
}


// 0x1d9d98 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_GameAssets.cppUBaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_GameAssets_cppUBaaaa() {
                    /* end of inlined section */
  si_0x1d9cf0(1, 0xffff);
  return;
}

// 0x1da060 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1da060(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Intro__IState___Create, EStateType_Intro);
	}
}


// 0x1da090 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Intro.cppfEaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_Intro_cppfEaaaa() {
                    /* end of inlined section */
  si_0x1da060(1, 0xffff);
  return;
}

// 0x1da818 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x1dac40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1dac40(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Movie__IState___Create, EStateType_Movie);
	}
}


// 0x1dadb0 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Movie.cppPxaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_Movie_cppPxaaaa() {
                    /* end of inlined section */
  si_0x1dac40(1, 0xffff);
  return;
}

// 0x1dadd0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1dadd0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Reload__IState___Create, EStateType_Reload);
	}
}


// 0x1dae00 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Reload.cppxAaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_Reload_cppxAaaaa() {
                    /* end of inlined section */
  si_0x1dadd0(1, 0xffff);
  return;
}

// 0x1daf30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1daf30(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_Driver3__IDefineInputMap__27___Create, EFactoryType_InputMap_Driver3);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_Driver3), alignof(CInputMap_Driver3) > 4 ? alignof(CInputMap_Driver3) : 4); // PS2: 4, 4 (PS2 sizeof)
	}
}


// 0x1daf70 _GLOBAL_$I$z__Projects_Driver4_MainState_Ps2_CInputMap_Driver3_PS2.cppNmaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_Ps2_CInputMap_Driver3_PS2_cppNmaaaa() {
                    /* end of inlined section */
  si_0x1daf30(1, 0xffff);
  return;
}

// 0x1db1d8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1db1d8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_MULoadSaveProfile__IState___Create, EStateType_MULoadSaveProfile);
	}
}


// 0x1db298 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_CState_MULoadSaveProfile.cpprxaaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_CState_MULoadSaveProfile_cpprxaaaa() {
                    /* end of inlined section */
  si_0x1db1d8(1, 0xffff);
  return;
}

// 0x1db9f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1db9f0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CAutoSaveHandler__CAutoSaveHandler___Create, ESingletonType_AutoSaveHandler);
	}
}


// 0x1dba78 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_AutoSaveHandlerPS2.cpputaaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_Ps2_AutoSaveHandlerPS2_cpputaaaa() {
                    /* end of inlined section */
  si_0x1db9f0(1, 0xffff);
  return;
}

// 0x1dbc30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1dbc30(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMUAutoSave__IAutoSave___Create, ESingletonType_AutoSave);
	}
}


// 0x1dbe00 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CAutoSavePS2.cppHGaaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_Ps2_CAutoSavePS2_cppHGaaaa() {
                    /* end of inlined section */
  si_0x1dbc30(1, 0xffff);
  return;
}

// 0x1dc3c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1dc3c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_MUBootup__IState___Create, EStateType_MUBootUp);
	}
}


// 0x1dc528 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CState_MUBootupPS2.cpptsaaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_Ps2_CState_MUBootupPS2_cpptsaaaa() {
                    /* end of inlined section */
  si_0x1dc3c8(1, 0xffff);
  return;
}

// 0x1dfe38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1dfe38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMUBootupFlow__IMemoryUnitFlow___Create, ESingletonType_MUBootupFlow);
	}
}


// 0x1dff00 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_MUBootupFlowPS2.cpppzaaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_Ps2_MUBootupFlowPS2_cpppzaaaa() {
                    /* end of inlined section */
  si_0x1dfe38(1, 0xffff);
  return;
}

// 0x1e1f38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e1f38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMULoadSaveProfileFlow__IMemoryUnitFlow___Create, ESingletonType_MULoadSaveProfileFlow);
	}
}


// 0x1e2050 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_MULoadSaveProfileFlowPS2.cpp1taaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_Ps2_MULoadSaveProfileFlowPS2_cpp1taaaa() {
                    /* end of inlined section */
  si_0x1e1f38(1, 0xffff);
  return;
}

// 0x1e4250 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e4250(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuGui__IMenuGUI___Create, EFactoryType_MenuGui);
	}
}


// 0x1e46a0 _GLOBAL_$I$z__Projects_Driver4_Menu_MenuGui.cppWxaaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_MenuGui_cppWxaaaa() {
                    /* end of inlined section */
  si_0x1e4250(1, 0xffff);
  return;
}

// 0x1e5680 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e5680(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuManager__IMenuManager___Create, ESingletonType_MenuManager);
		// the PS2 stores LoadSR's vptr into the global: construct it in place (a vptr is all it holds)
		new (&gLoadToSR) LoadSR();
	}
}


// 0x1e59d8 _GLOBAL_$I$z__Projects_Driver4_Menu_MenuManager.cppzHaaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_MenuManager_cppzHaaaa() {
                    /* end of inlined section */
  si_0x1e5680(1, 0xffff);
  return;
}

// 0x1e5bd8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e5bd8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuMovie__IMenuMovie___Create, ESingletonType_MenuMovie);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuMovieReleaser__ITask___Create, EFactoryType_MenuMovieReleaser);
	}
}


// 0x1e5d70 _GLOBAL_$I$z__Projects_Driver4_Menu_MenuMovie.cppDqaaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_MenuMovie_cppDqaaaa() {
                    /* end of inlined section */
  si_0x1e5bd8(1, 0xffff);
  return;
}

// 0x1e7dd8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e7dd8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuSound__IMenuSound___Create, ESingletonType_MenuSound);
	}
}


// 0x1e7f70 _GLOBAL_$I$z__Projects_Driver4_Menu_MenuSound.cppKwaaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_MenuSound_cppKwaaaa() {
                    /* end of inlined section */
  si_0x1e7dd8(1, 0xffff);
  return;
}

// 0x1e8288 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e8288(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuViewer__IMenuViewer___Create, EFactoryType_MenuViewer);
	}
}


// 0x1e8358 _GLOBAL_$I$z__Projects_Driver4_Menu_MenuViewer.cppBsaaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_MenuViewer_cppBsaaaa() {
                    /* end of inlined section */
  si_0x1e8288(1, 0xffff);
  return;
}

// 0x1ee8c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ee8c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMenuScreenLoader__IMenuScreenLoader___Create, ESingletonType_MenuScreenLoader);
	}
}


// 0x1ee9e0 _GLOBAL_$I$z__Projects_Driver4_Menu_CMenuScreenLoader.cppeBaaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_CMenuScreenLoader_cppeBaaaa() {
                    /* end of inlined section */
  si_0x1ee8c0(1, 0xffff);
  return;
}

// 0x1f10f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1f10f0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameOverlay__CGameOverlay___Create, EFactoryType_GameOverlay);
	}
}


// 0x1f18d8 _GLOBAL_$I$z__Projects_Driver4_Overlays_CGameOverlay.cpp0Gaaaa
void _GLOBAL__I_z__Projects_Driver4_Overlays_CGameOverlay_cpp0Gaaaa() {
                    /* end of inlined section */
  si_0x1f10f0(1, 0xffff);
  return;
}

// 0x1f2128 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1f2128(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameOverlayManager__CGameOverlayManager___Create, ESingletonType_GameOverlayManager);
	}
}


// 0x1f2720 _GLOBAL_$I$z__Projects_Driver4_Overlays_CGameOverlayManager.cpp1Caaaa
void _GLOBAL__I_z__Projects_Driver4_Overlays_CGameOverlayManager_cpp1Caaaa() {
                    /* end of inlined section */
  si_0x1f2128(1, 0xffff);
  return;
}

// 0x1f3fb8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1f3fb8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_COverheadMap__COverheadMap___Create, EFactoryType_OverheadMap);
	}
}


// 0x1f43a0 _GLOBAL_$I$z__Projects_Driver4_Overlays_COverheadMap.cppcQaaaa
void _GLOBAL__I_z__Projects_Driver4_Overlays_COverheadMap_cppcQaaaa() {
                    /* end of inlined section */
  si_0x1f3fb8(1, 0xffff);
  return;
}

// 0x1f4fc8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1f4fc8(int __initialize_p, int __priority) {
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


// 0x1f53b8 _GLOBAL_$I$z__Projects_Driver4_Overlays_COverlays.cppBkaaaa
void _GLOBAL__I_z__Projects_Driver4_Overlays_COverlays_cppBkaaaa() {
                    /* end of inlined section */
  si_0x1f4fc8(1, 0xffff);
  return;
}

// 0x1f6708 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1f6708(int __initialize_p, int __priority) {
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
	}
}


// 0x1f68a8 _GLOBAL_$I$z__Projects_Driver4_Overlays_FelonyOverlays.cpptDaaaa
void _GLOBAL__I_z__Projects_Driver4_Overlays_FelonyOverlays_cpptDaaaa() {
                    /* end of inlined section */
  si_0x1f6708(1, 0xffff);
  return;
}

// 0x1f7470 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1f7470(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CInGameSubtitles__CInGameSubtitles___Create, ESingletonType_InGameSubtitles);
	}
}


// 0x1f7778 _GLOBAL_$I$z__Projects_Driver4_Overlays_InGameSubtitles.cppyGaaaa
void _GLOBAL__I_z__Projects_Driver4_Overlays_InGameSubtitles_cppyGaaaa() {
                    /* end of inlined section */
  si_0x1f7470(1, 0xffff);
  return;
}

// 0x1feba8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1feba8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CProfileSettings__CProfileSettings___Create, ESingletonType_ProfileSettings);
	}
}


// 0x1ff9a8 _GLOBAL_$I$z__Projects_Driver4_Settings_CProfileSettings.cppUqaaaa
void _GLOBAL__I_z__Projects_Driver4_Settings_CProfileSettings_cppUqaaaa() {
                    /* end of inlined section */
  si_0x1feba8(1, 0xffff);
  return;
}

// 0x201920 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x201920(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFlareManager__IFlareManager___Create, EFactoryType_FlareManager);
	}
}


// 0x201b28 _GLOBAL_$I$z__Projects_Driver4_Sfx_CFlareManager.cppkBaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_CFlareManager_cppkBaaaa() {
                    /* end of inlined section */
  si_0x201920(1, 0xffff);
  return;
}

// 0x2045c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2045c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSFXServer__ISFXServer___Create, ESingletonType_SFXServer);
	}
}


// 0x204d90 _GLOBAL_$I$z__Projects_Driver4_Sfx_CSFXServer.cppHLaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_CSFXServer_cppHLaaaa() {
                    /* end of inlined section */
  si_0x2045c0(1, 0xffff);
  return;
}

// 0x205e88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x205e88(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CProjectedMeshManager__CProjectedMeshManager___Create, ESingletonType_ProjectedMeshManager);
	}
}


// 0x2062d8 _GLOBAL_$I$z__Projects_Driver4_Sfx_ProjectedMeshManager.cppbCaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ProjectedMeshManager_cppbCaaaa() {
                    /* end of inlined section */
  si_0x205e88(1, 0xffff);
  return;
}

// 0x214aa8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x214aa8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTrafficLightManager__CTrafficLightManager___Create, ESingletonType_TrafficLightManager);
	}
}


// 0x214d70 _GLOBAL_$I$z__Projects_Driver4_Sfx_TrafficLights.cppuJaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_TrafficLights_cppuJaaaa() {
                    /* end of inlined section */
  si_0x214aa8(1, 0xffff);
  return;
}

// 0x217688 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x217688(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CParticleEffectGFXMemoryManager__CParticleEffectGFXMemoryManager___Create, ESingletonType_ParticleEffectGFXMemoryManager);
	}
}


// 0x217d30 _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectGfxMemoryManager.cppsraaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectGfxMemoryManager_cppsraaaa() {
                    /* end of inlined section */
  si_0x217688(1, 0xffff);
  return;
}

// 0x218b70 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x218b70(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CParticleEffectSearchManager__CParticleEffectSearchManager___Create, ESingletonType_ParticleEffectSearchManager);
	}
}


// 0x218c88 _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectSearchManager.cpp9Iaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectSearchManager_cpp9Iaaaa() {
                    /* end of inlined section */
  si_0x218b70(1, 0xffff);
  return;
}

// 0x219a68 _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectsManager.cpphkaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectsManager_cpphkaaaa() {
                    /* end of inlined section */
  si_0x2193b8(1, 0xffff);
  return;
}

// 0x21b528 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21b528(int __initialize_p, int __priority) {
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
		_20CAmbientSoundManager_m_onfootList.nEntries = '\0';
		_20CAmbientSoundManager_m_onfootList.playOrder[0] = 0xff;
		_20CAmbientSoundManager_m_onfootEntries[0].eType = EEntryType_Game;
		_20CAmbientSoundManager_m_onfootList.nCurrent = '\0';
		_20CAmbientSoundManager_m_onfootList.pEntries = nullptr;
		strcpy((char *)&_20CAmbientSoundManager_m_onfootEntries[0].sData, "MUSIC\\CITY.XA"); // asm 0x21b674
		_20CAmbientSoundManager_m_incarList.nEntries = '\0';
		_20CAmbientSoundManager_m_incarList.playOrder[0] = 0xff;
		_20CAmbientSoundManager_m_incarList.nCurrent = '\0';
		_20CAmbientSoundManager_m_incarList.pEntries = nullptr;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CAmbientSoundManager__CAmbientSoundManager___Create, ESingletonType_AmbientSoundManager);
	}
}


// 0x21b938 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_AmbientSoundManager.cpplxaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_AmbientSoundManager_cpplxaaaa() {
                    /* end of inlined section */
  si_0x21b528(1, 0xffff);
  return;
}

// 0x21bff8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21bff8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCharacterSoundManager__CCharacterSoundManager___Create, ESingletonType_CharacterSoundManager);
	}
}


// 0x21cb30 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CharacterSoundManager.cppZIaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_CharacterSoundManager_cppZIaaaa() {
                    /* end of inlined section */
  si_0x21bff8(1, 0xffff);
  return;
}

// 0x21cec0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21cec0(int __initialize_p, int __priority) {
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
	}
}


// 0x21d080 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CharacterSoundModule.cppGwaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_CharacterSoundModule_cppGwaaaa() {
                    /* end of inlined section */
  si_0x21cec0(1, 0xffff);
  return;
}

// 0x21e108 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21e108(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameMusicManager__CGameMusicManager___Create, ESingletonType_GameMusicManager);
	}
}


// 0x21e348 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GameMusicManager.cppiHaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_GameMusicManager_cppiHaaaa() {
                    /* end of inlined section */
  si_0x21e108(1, 0xffff);
  return;
}

// 0x21ec70 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21ec70(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameSoundManager__CGameSoundManager___Create, ESingletonType_GameSoundManager);
	}
}


// 0x21edc0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GameSoundManager.cppGqaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_GameSoundManager_cppGqaaaa() {
                    /* end of inlined section */
  si_0x21ec70(1, 0xffff);
  return;
}

// 0x21f5b0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21f5b0(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGunSoundManager__CGunSoundManager___Create, ESingletonType_GunSoundManager);
	}
}


// 0x21fa28 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GunSoundManager.cppUPaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_GunSoundManager_cppUPaaaa() {
                    /* end of inlined section */
  si_0x21f5b0(1, 0xffff);
  return;
}

// 0x2208b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2208b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CReverbSoundManager__CReverbSoundManager___Create, ESingletonType_ReverbSoundManager);
	}
}


// 0x220918 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_ReverbSoundManager.cppKTaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_ReverbSoundManager_cppKTaaaa() {
                    /* end of inlined section */
  si_0x2208b8(1, 0xffff);
  return;
}

// 0x222d78 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x222d78(int __initialize_p, int __priority) {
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
	}
}


// 0x223138 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSound.cppRTaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_VehicleSound_cppRTaaaa() {
                    /* end of inlined section */
  si_0x222d78(1, 0xffff);
  return;
}

// 0x223938 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x223938(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVehicleSoundManager__CVehicleSoundManager___Create, ESingletonType_VehicleSoundManager);
	}
}


// 0x223cf0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSoundManager.cppSLaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_VehicleSoundManager_cppSLaaaa() {
                    /* end of inlined section */
  si_0x223938(1, 0xffff);
  return;
}

// 0x224058 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x224058(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVehicleSoundSpecManager__IVehicleSoundSpecManager___Create, ESingletonType_VehicleSoundSpecManager);
	}
}


// 0x224100 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSoundSpecManager.cppnNaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_VehicleSoundSpecManager_cppnNaaaa() {
                    /* end of inlined section */
  si_0x224058(1, 0xffff);
  return;
}

// 0x22ecb8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x22ecb8(int __initialize_p, int __priority) {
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
		g_InvalidWeaponData.m_eWeapon = eWeapon_Invalid;
		g_PedLods.eHigh = (ELodType)(LT_SHADOW|LT_3);
		g_PedLods.eLow = LT_1;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		g_InvalidWeaponData.m_gadget = REVOLVER;
		g_InvalidWeaponData.m_eWeaponAnimType = eWeaponAnimType_1Handed;
		g_InvalidWeaponData.m_fMaxDeviation = 0.0f;
		g_InvalidWeaponData.m_maxAmmoCarryable = 0;
		g_PedLods.eMedium = (ELodType)(LT_SHADOW|LT_2);
		g_InvalidWeaponData.m_clipSize = 0;
		g_InvalidWeaponData.ammoLeft = 0;
		g_InvalidWeaponData.m_priority = '\0';
		g_InvalidWeaponData.maxRange = 0.0f;
		g_InvalidWeaponData.m_fireDelay = 0.0f;
		g_InvalidWeaponData.m_automatic = false;
		g_InvalidWeaponData.m_fMinDeviation = 0.0f;
		// (empty element-constructor loop in the PS2 code: trivial constructors)
		for (int i = 0; i < 99; i++) { // asm: nodes 0..98 (0x476114 .. 0x47642c step 8)
			TheObserverSystem.m_theObserverNodes[i].m_observer.m_pPointer = nullptr;
			TheObserverSystem.m_theObserverNodes[i].m_next = &TheObserverSystem.m_theObserverNodes[i + 1];
		}
		TheObserverSystem.m_freeList = TheObserverSystem.m_theObserverNodes;
		TheObserverSystem.m_theObserverNodes[99].m_observer.m_pPointer = nullptr;
		TheObserverSystem.m_theObserverNodes[99].m_next = nullptr;
		new ((void *)&_13CharacterData_s_idPropLeftHand) AnimLib__Id((char *)"LOC_left_hand_one");
		new ((void *)&_13CharacterData_s_idPropRightHand) AnimLib__Id((char *)"LOC_right_hand_one");
		new ((void *)&_13CharacterData_s_idPropNone) AnimLib__Id((char *)"");
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCharacter__ICharacter___Create, EFactoryType_Character);
	}
}


// 0x230e58 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacter.cppxtaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_CCharacter_cppxtaaaa() {
                    /* end of inlined section */
  si_0x22ecb8(1, 0xffff);
  return;
}

// 0x236640 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x236640(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCharacterManager__CCharacterManager___Create, ESingletonType_CharacterManager);
	}
}


// 0x236d90 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterManager.cppFHaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_CCharacterManager_cppFHaaaa() {
                    /* end of inlined section */
  si_0x236640(1, 0xffff);
  return;
}

// 0x239a10 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x239a10(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCharacterTargetManager__CCharacterTargetManager___Create, ESingletonType_CharacterTargetManager);
	}
}


// 0x239ce0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CharacterTargetManager.cpp4Haaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_CharacterTargetManager_cpp4Haaaa() {
                    /* end of inlined section */
  si_0x239a10(1, 0xffff);
  return;
}

// 0x246c60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x246c60(int __initialize_p, int __priority) {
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
		s_fPosMaxAimHeadingAngle[4] = 3.665192f;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[0] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[1] = 0.7;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[2] = 0.0;
		// TU-local copy, not the dpl.h global: ShootPositionOffset_Seated.m_Vector[3] = 0.0;
		s_fPosMinAimHeadingAngle[0] = s_fMinAimHeadingAngle;
		s_fPosMinAimHeadingAngle[1] = s_fMinAimHeadingAngle;
		s_fPosMinAimHeadingAngle[2] = -0.52359885f;
		s_fPosMinAimHeadingAngle[3] = -3.665192f;
		s_fPosMinAimHeadingAngle[4] = 0.0f;
		s_fPosMaxAimHeadingAngle[0] = s_fMaxAimHeadingAngle;
		s_fPosMaxAimHeadingAngle[1] = s_fMaxAimHeadingAngle;
		s_fPosMaxAimHeadingAngle[2] = 2.617994f;
		s_fPosMaxAimHeadingAngle[3] = 0.0f;
	}
}


// 0x247e68 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_InCarStateMachine.cppBDaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_InCarStateMachine_cppBDaaaa() {
                    /* end of inlined section */
  si_0x246c60(1, 0xffff);
  return;
}

// 0x24cac8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x24cac8(int __initialize_p, int __priority) {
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
	}
}


// 0x24d8f0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_OnBikeStateMachine.cppCxaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_OnBikeStateMachine_cppCxaaaa() {
                    /* end of inlined section */
  si_0x24cac8(1, 0xffff);
  return;
}

// 0x265140 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x265140(int __initialize_p, int __priority) {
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
		g_MeleeAttackedCharacter.m_pPointer = nullptr;
	}
}


// 0x2669e8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_OnFootStateMachine.cppiLaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_OnFootStateMachine_cppiLaaaa() {
                    /* end of inlined section */
  si_0x265140(1, 0xffff);
  return;
}

// 0x2672f8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2672f8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CTarget__CTarget__23___Create, EFactoryType_CharacterTarget);
		hamster__cage_detail__RegisterCagedType(ECageType_CharacterTarget, sizeof(CTarget), alignof(CTarget) > 0x10 ? alignof(CTarget) : 0x10); // PS2: 0x40, 0x10 (PS2 sizeof)
	}
}


// 0x2679a0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Target.cpp1Eaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_Target_cpp1Eaaaa() {
                    /* end of inlined section */
  si_0x2672f8(1, 0xffff);
  return;
}

// 0x26b418 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26b418(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CWeaponsStore__IWeaponsStore___Create, ESingletonType_WeaponsStore);
		hamster__RegisterObject(hamster__CCagedObjectCreator_CWeapon__IWeapon__22___Create, EFactoryType_Weapon);
		hamster__cage_detail__RegisterCagedType(ECageType_Weapon, sizeof(CWeapon), alignof(CWeapon) > 4 ? alignof(CWeapon) : 4); // PS2: 0x1c, 4 (PS2 sizeof)
	}
}


// 0x26bbc0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_WeaponsStore.cppbmaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_WeaponsStore_cppbmaaaa() {
                    /* end of inlined section */
  si_0x26b418(1, 0xffff);
  return;
}

// 0x26bd98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26bd98(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_Character__IDefineInputMap__27___Create, EFactoryType_InputMap_Character);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_Character), alignof(CInputMap_Character) > 4 ? alignof(CInputMap_Character) : 4); // PS2: 4, 4 (PS2 sizeof)
	}
}


// 0x26bdd8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_Character_PS2.cppbzaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_Character_PS2_cppbzaaaa() {
                    /* end of inlined section */
  si_0x26bd98(1, 0xffff);
  return;
}

// 0x26bed8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26bed8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_CharacterInVehicle__IDefineInputMap__27___Create, EFactoryType_InputMap_CharacterInVehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_CharacterInVehicle), alignof(CInputMap_CharacterInVehicle) > 4 ? alignof(CInputMap_CharacterInVehicle) : 4); // PS2: 4, 4 (PS2 sizeof)
	}
}


// 0x26bf18 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_CharacterInVehicle_PS2.cppYOaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_CharacterInVehicle_PS2_cppYOaaaa() {
                    /* end of inlined section */
  si_0x26bed8(1, 0xffff);
  return;
}

// 0x26ce18 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26ce18(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_ResidentAreaClass__ResidentAreaClass___Create, ESingletonType_residentArea);
	}
}


// 0x26d020 _GLOBAL_$I$z__Projects_Driver4_Simulation_ResidentArea_residentArea.cppJGaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_ResidentArea_residentArea_cppJGaaaa() {
                    /* end of inlined section */
  si_0x26ce18(1, 0xffff);
  return;
}

// 0x26fa70 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26fa70(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		_11static_inst_g_batch_memory = (struct SStaticInstance *)_11static_inst_g_batch_memory_storage;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_StaticInstanceManager__StaticInstanceManager___Create, ESingletonType_StaticInstanceManager);
	}
}


// 0x26fb60 _GLOBAL_$I$z__Projects_Driver4_Simulation_StaticInstances_StaticInstanceManager.cppRPaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_StaticInstances_StaticInstanceManager_cppRPaaaa() {
                    /* end of inlined section */
  si_0x26fa70(1, 0xffff);
  return;
}

// 0x270a78 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x270a78(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CPlayerVehicleBehaviour__IPlayerVehicleBehaviour__24___Create, EFactoryType_PlayerVehicleBehaviour);
		hamster__cage_detail__RegisterCagedType(ECageType_PlayerVehicleBehaviour, sizeof(CPlayerVehicleBehaviour), alignof(CPlayerVehicleBehaviour) > 4 ? alignof(CPlayerVehicleBehaviour) : 4); // PS2: 0xc, 4 (PS2 sizeof)
	}
}


// 0x270ab8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Vehicle_CPlayerVehicleBehaviour.cpp7Aaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Vehicle_CPlayerVehicleBehaviour_cpp7Aaaaa() {
                    /* end of inlined section */
  si_0x270a78(1, 0xffff);
  return;
}

// 0x272490 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x272490(int __initialize_p, int __priority) {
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
	}
}


// 0x2725e0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Shooting_Bullseye.cppGAaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Shooting_Bullseye_cppGAaaaa() {
                    /* end of inlined section */
  si_0x272490(1, 0xffff);
  return;
}

// 0x277188 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x277188(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_MovingObjectManagerClass__MovingObjectManagerClass___Create, ESingletonType_movingObjectManager);
	}
}


// 0x2772e0 _GLOBAL_$I$z__Projects_Driver4_Simulation_MovingObjectManager_movingObjectManager.cppKFaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_MovingObjectManager_movingObjectManager_cppKFaaaa() {
                    /* end of inlined section */
  si_0x277188(1, 0xffff);
  return;
}

// 0x277300 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x277300(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRumble__CRumble___Create, ESingletonType_Rumble);
	}
}


// 0x277590 _GLOBAL_$I$z__Projects_Driver4_Simulation_Rumble_CRumble.cpptUaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Rumble_CRumble_cpptUaaaa() {
                    /* end of inlined section */
  si_0x277300(1, 0xffff);
  return;
}

// 0x27d630 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x27d630(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_FragmentManager__FragmentManager___Create, ESingletonType_FragmentManager);
	}
}


// 0x27d888 _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_FragmentManager.cppPuaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Fragments_FragmentManager_cppPuaaaa() {
                    /* end of inlined section */
  si_0x27d630(1, 0xffff);
  return;
}

// 0x27fa88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x27fa88(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
	}
}


// 0x27fb48 _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Rocket.cppcyaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Fragments_Types_Rocket_cppcyaaaa() {
                    /* end of inlined section */
  si_0x27fa88(1, 0xffff);
  return;
}

// 0x282418 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x282418(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSkyManager__CSkyManager___Create, ESingletonType_SkyManager);
	}
}


// 0x282bd8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Sky_SkyManager.cppGEaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Sky_SkyManager_cppGEaaaa() {
                    /* end of inlined section */
  si_0x282418(1, 0xffff);
  return;
}

// 0x286ac8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x286ac8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_LightingEnvironment__LightingEnvironment___Create, ESingletonType_LightingEnvironment);
		_12lighting_env_InvalidHandle.m_light = nullptr;
		_12lighting_env_InvalidHandle.m_issue = 0;
	}
}


// 0x286ff8 _GLOBAL_$I$z__Projects_Driver4_Simulation_LightingEnvironment_LightingEnvironment.cpp1Caaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_LightingEnvironment_LightingEnvironment_cpp1Caaaa() {
                    /* end of inlined section */
  si_0x286ac8(1, 0xffff);
  return;
}

// 0x288a60 _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_LitterManager.cppwQaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_LitterManager_LitterManager_cppwQaaaa() {
                    /* end of inlined section */
  si_0x2887f0(1, 0xffff);
  return;
}

// 0x28a070 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x28a070(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CDriver4__IGame___Create, ESingletonType_Game);
	}
}


// 0x28a0a0 _GLOBAL_$I$z__Projects_Driver4_Source_CDriver4.cppWHaaaa
void _GLOBAL__I_z__Projects_Driver4_Source_CDriver4_cppWHaaaa() {
                    /* end of inlined section */
  si_0x28a070(1, 0xffff);
  return;
}

// 0x28a770 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x28a770(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		AP_F4(_11veditGarage_GarageExitPositions[3].m_Vector)[0] = 1065.2f;
		AP_F4(_11veditGarage_GarageExitPositions[3].m_Vector)[1] = 0.0f;
		AP_F4(_11veditGarage_GarageExitPositions[3].m_Vector)[2] = 1921.3f;
		AP_F4(_11veditGarage_GarageExitPositions[3].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[2].m_Vector)[0] = 4550.82f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[2].m_Vector)[1] = 20.925f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[2].m_Vector)[2] = -533.452f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[2].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[0].m_Vector)[0] = 2455.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[0].m_Vector)[1] = 40.1f;
		AP_F4(_11veditGarage_GarageDisplayPositions[0].m_Vector)[2] = -4340.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[0].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[1].m_Vector)[0] = -2164.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[1].m_Vector)[1] = 0.1f;
		AP_F4(_11veditGarage_GarageDisplayPositions[1].m_Vector)[2] = 3787.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[1].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[2].m_Vector)[0] = 4536.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[2].m_Vector)[1] = 19.7f;
		AP_F4(_11veditGarage_GarageDisplayPositions[2].m_Vector)[2] = -540.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[2].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[3].m_Vector)[0] = 1065.2f;
		AP_F4(_11veditGarage_GarageDisplayPositions[3].m_Vector)[1] = 0.0f;
		AP_F4(_11veditGarage_GarageDisplayPositions[3].m_Vector)[2] = 1921.3f;
		AP_F4(_11veditGarage_GarageDisplayPositions[3].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageExitPositions[0].m_Vector)[0] = 2456.0f;
		AP_F4(_11veditGarage_GarageExitPositions[0].m_Vector)[1] = 40.1f;
		AP_F4(_11veditGarage_GarageExitPositions[0].m_Vector)[2] = -4358.0f;
		AP_F4(_11veditGarage_GarageExitPositions[0].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageExitPositions[1].m_Vector)[0] = -2180.0f;
		AP_F4(_11veditGarage_GarageExitPositions[1].m_Vector)[1] = 0.1f;
		AP_F4(_11veditGarage_GarageExitPositions[1].m_Vector)[2] = 3787.0f;
		AP_F4(_11veditGarage_GarageExitPositions[1].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageExitPositions[2].m_Vector)[0] = 4552.0f;
		AP_F4(_11veditGarage_GarageExitPositions[2].m_Vector)[1] = 19.7f;
		AP_F4(_11veditGarage_GarageExitPositions[2].m_Vector)[2] = -540.0f;
		AP_F4(_11veditGarage_GarageExitPositions[2].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[0].m_Vector)[0] = 2463.0f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[0].m_Vector)[1] = 41.299f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[0].m_Vector)[2] = -4353.0f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[0].m_Vector)[3] = 1.0f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[1].m_Vector)[0] = -2177.867f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[1].m_Vector)[1] = 1.318f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[1].m_Vector)[2] = 3780.202f;
		AP_F4(_11veditGarage_GarageOnFootExitPositions[1].m_Vector)[3] = 1.0f;
	}
}


// 0x28aac0 _GLOBAL_$I$z__Projects_Driver4_Source_VEditGarage_VeditGarage.cpp4Gaaaa
void _GLOBAL__I_z__Projects_Driver4_Source_VEditGarage_VeditGarage_cpp4Gaaaa() {
                    /* end of inlined section */
  si_0x28a770(1, 0xffff);
  return;
}

// 0x28ba08 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x28ba08(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CitySpoolLoader__CitySpoolLoader___Create, ESingletonType_CitySpoolLoader);
	}
}


// 0x28be78 _GLOBAL_$I$z__Projects_Driver4_Spooling_CitySpoolLoader.cppu7aaaa
void _GLOBAL__I_z__Projects_Driver4_Spooling_CitySpoolLoader_cppu7aaaa() {
                    /* end of inlined section */
  si_0x28ba08(1, 0xffff);
  return;
}

// 0x28fd80 _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolableResourceManager.cppakbaaa
void _GLOBAL__I_z__Projects_Driver4_Spooling_SpoolableResourceManager_cppakbaaa() {
                    /* end of inlined section */
  si_0x28f390(1, 0xffff);
  return;
}

// 0x290550 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x290550(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SpoolCentre__SpoolCentre___Create, ESingletonType_SpoolCentre);
		bazaarentrance.m_Vector.v[0] = 600.0f; bazaarentrance.m_Vector.v[1] = 1460.0f;
		bazaarcorners[0].m_Vector.v[0] = 740.0f; bazaarcorners[0].m_Vector.v[1] = 1380.0f;
		bazaarcorners[1].m_Vector.v[0] = 750.0f; bazaarcorners[1].m_Vector.v[1] = 1490.0f;
		bazaarcorners[2].m_Vector.v[0] = 610.0f; bazaarcorners[2].m_Vector.v[1] = 1500.0f;
		bazaarcorners[3].m_Vector.v[0] = 595.0f; bazaarcorners[3].m_Vector.v[1] = 1400.0f;
	}
}


// 0x290770 _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolCentre.cppTsaaaa
void _GLOBAL__I_z__Projects_Driver4_Spooling_SpoolCentre_cppTsaaaa() {
                    /* end of inlined section */
  si_0x290550(1, 0xffff);
  return;
}

// 0x290f58 _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolDataFactory.cppkkbaaa
void _GLOBAL__I_z__Projects_Driver4_Spooling_SpoolDataFactory_cppkkbaaa() {
                    /* end of inlined section */
  si_0x290ef0(1, 0xffff);
  return;
}

// 0x292628 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x292628(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
	}
}


// 0x292cf0 _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolLoader.cppg7aaaa
void _GLOBAL__I_z__Projects_Driver4_Spooling_SpoolLoader_cppg7aaaa() {
                    /* end of inlined section */
  si_0x292628(1, 0xffff);
  return;
}

// 0x296f30 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x296f30(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGenericViewport__IGenericViewport___Create, ESingletonType_GenericViewport);
	}
}


// 0x297128 _GLOBAL_$I$z__Projects_Driver4_Visuals_CGenericViewport.cppiVaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_CGenericViewport_cppiVaaaa() {
                    /* end of inlined section */
  si_0x296f30(1, 0xffff);
  return;
}

// 0x298680 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x298680(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_C3rdPersonCamera__ICharacterCamera__25___Create, EFactoryType_Camera_Character_3rdPerson);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(C3rdPersonCamera), alignof(C3rdPersonCamera) > 0x10 ? alignof(C3rdPersonCamera) : 0x10); // PS2: 0x160, 0x10 (PS2 sizeof)
	}
}


// 0x298888 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_C3rdPersonCamera.cppFNaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_C3rdPersonCamera_cppFNaaaa() {
                    /* end of inlined section */
  si_0x298680(1, 0xffff);
  return;
}

// 0x299038 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x299038(int __initialize_p, int __priority) {

}


// 0x299118 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CameraCollision.cppqtaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CameraCollision_cppqtaaaa() {
                    /* end of inlined section */
  si_0x299038(1, 0xffff);
  return;
}

// 0x299a80 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x299a80(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CBonnetCamera__CBonnetCamera__25___Create, EFactoryType_Camera_Bonnet);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CBonnetCamera), alignof(CBonnetCamera) > 0x10 ? alignof(CBonnetCamera) : 0x10); // PS2: 0xd0, 0x10 (PS2 sizeof)
	}
}


// 0x299c68 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CBonnetCamera.cpp4Caaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CBonnetCamera_cpp4Caaaa() {
                    /* end of inlined section */
  si_0x299a80(1, 0xffff);
  return;
}

// 0x29a210 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29a210(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CChaseCamera_WithOffset__IChaseCamera__25___Create, EFactoryType_Camera_Chase);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CChaseCamera_WithOffset), alignof(CChaseCamera_WithOffset) > 0x10 ? alignof(CChaseCamera_WithOffset) : 0x10); // PS2: 0x1c0, 0x10 (PS2 sizeof)
	}
}


// 0x29a388 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CChaseCamera.cppvNaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CChaseCamera_cppvNaaaa() {
                    /* end of inlined section */
  si_0x29a210(1, 0xffff);
  return;
}

// 0x29b1c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29b1c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CChaseCamera_LookAround__IVehicleCamera__25___Create, EFactoryType_VehicleChaseCamera);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CChaseCamera_LookAround), alignof(CChaseCamera_LookAround) > 0x10 ? alignof(CChaseCamera_LookAround) : 0x10); // PS2: 0x2a0, 0x10 (PS2 sizeof)
	}
}


// 0x29b2d8 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CChaseCameraLookAround.cppQMaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CChaseCameraLookAround_cppQMaaaa() {
                    /* end of inlined section */
  si_0x29b1c8(1, 0xffff);
  return;
}

// 0x29bb08 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29bb08(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CDeadPlayerCamera__ICharacterCamera__25___Create, EFactoryType_Camera_Character_Dead_Player);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CDeadPlayerCamera), alignof(CDeadPlayerCamera) > 0x10 ? alignof(CDeadPlayerCamera) : 0x10); // PS2: 0x150, 0x10 (PS2 sizeof)
	}
}


// 0x29bd50 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CDeadPlayerCamera.cppxEaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CDeadPlayerCamera_cppxEaaaa() {
                    /* end of inlined section */
  si_0x29bb08(1, 0xffff);
  return;
}

// 0x29d380 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29d380(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFPSCamera__IFPSCamera___Create, EFactoryType_Camera_FPS);
	}
}


// 0x29d5e0 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFPSCamera.cppjDaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CFPSCamera_cppjDaaaa() {
                    /* end of inlined section */
  si_0x29d380(1, 0xffff);
  return;
}

// 0x29dea8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29dea8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CThrillCamTM__IThrillCamTM__25___Create, EFactoryType_ThrillCamTM);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CThrillCamTM), alignof(CThrillCamTM) > 4 ? alignof(CThrillCamTM) : 4); // PS2: 0x30, 4 (PS2 sizeof)
	}
}


// 0x29e278 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CThrillCamTM.cppTAaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CThrillCamTM_cppTAaaaa() {
                    /* end of inlined section */
  si_0x29dea8(1, 0xffff);
  return;
}

// 0x29f420 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29f420(int __initialize_p, int __priority) {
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
	}
}


// 0x29f530 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_EmbarkationCamera.cppvGaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_EmbarkationCamera_cppvGaaaa() {
                    /* end of inlined section */
  si_0x29f420(1, 0xffff);
  return;
}

// 0x29ff38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29ff38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_camera__CFreeCamera_DefineInputMap__IDefineInputMap__27___Create, EFactoryType_InputMap_FreeCamera);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(camera__CFreeCamera_DefineInputMap), alignof(camera__CFreeCamera_DefineInputMap) > 4 ? alignof(camera__CFreeCamera_DefineInputMap) : 4); // PS2: 0x8c, 4 (PS2 sizeof)
	}
}


// 0x29ff78 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_FreeCameraInputMap.cppTRaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_FreeCameraInputMap_cppTRaaaa() {
                    /* end of inlined section */
  si_0x29ff38(1, 0xffff);
  return;
}

// 0x2a2cb0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2a2cb0(int __initialize_p, int __priority) {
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
	}
}


// 0x2a30a0 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_GameCamera.cpppeaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_GameCamera_cpppeaaaa() {
                    /* end of inlined section */
  si_0x2a2cb0(1, 0xffff);
  return;
}

// 0x2a3a98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2a3a98(int __initialize_p, int __priority) {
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


// 0x2a3c20 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_NitrosCameraEffect.cppUxaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_NitrosCameraEffect_cppUxaaaa() {
                    /* end of inlined section */
  si_0x2a3a98(1, 0xffff);
  return;
}

// 0x2a42b0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2a42b0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_ChaseCamera__IDefineInputMap__27___Create, EFactoryType_InputMap_ChaseCamera);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_ChaseCamera), alignof(CInputMap_ChaseCamera) > 4 ? alignof(CInputMap_ChaseCamera) : 4); // PS2: 0x48, 4 (PS2 sizeof)
	}
}


// 0x2a42f0 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_Ps2_CInputMap_ChaseCamera_PS2.cppIDaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_Ps2_CInputMap_ChaseCamera_PS2_cppIDaaaa() {
                    /* end of inlined section */
  si_0x2a42b0(1, 0xffff);
  return;
}

// 0x2a7278 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2a7278(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CBinaryKeyFrameAnimationLoader__CBinaryKeyFrameAnimationLoader___Create, ESingletonType_BinaryAnimationLoader);
		new ((void *)&_10CAnimation_m_MatrixPalette) CMatrixPalette();
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CAnimClipsManager__CAnimClipsManager___Create, ESingletonType_AnimClipsManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CAnimClipsModule__CAnimClipsModule___Create, EFactoryType_AnimClipsModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CAnimIndexManager__CAnimIndexManager___Create, ESingletonType_AnimIndexManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSkeleton__CSkeleton___Create, EFactoryType_Skeleton);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CPropLocator__CPropLocator___Create, EFactoryType_PropLocator);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CPropLocatorManager__CPropLocatorManager___Create, EFactoryType_PropLocatorManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSkeletonManager__CSkeletonManager___Create, ESingletonType_SkeletonManager);
		hamster__RegisterObject(hamster__CCagedObjectCreator_SubAnimation__SubAnimation__2___Create, EFactoryType_GenericSubAnimation);
		hamster__cage_detail__RegisterCagedType(ECageType_GenericSubAnimation, sizeof(SubAnimation), alignof(SubAnimation) > 4 ? alignof(SubAnimation) : 4); // PS2: 0xac, 4 (PS2 sizeof)
	}
}


// 0x2a8b20 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Animation_source_animation.cppsKaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Animation_source_animation_cppsKaaaa() {
                    /* end of inlined section */
  si_0x2a7278(1, 0xffff);
  return;
}

// 0x2ae710 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2ae710(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CSubtitles__CSubtitles__5___Create, EFactoryType_Subtitles);
		hamster__cage_detail__RegisterCagedType(ECageType_Subtitles, sizeof(CSubtitles), alignof(CSubtitles) > 4 ? alignof(CSubtitles) : 4); // PS2: 0x50, 4 (PS2 sizeof)
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMusicSystem__CMusicSystem___Create, ESingletonType_MusicSystem);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSoundSystem__CSoundSystem___Create, ESingletonType_SoundSystem);
		for (unsigned i = 0; i < 4; i++) g_cRPCManager.m_pClients[i] = nullptr;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CMovie__CMovie__4___Create, EFactoryType_Movie);
		hamster__cage_detail__RegisterCagedType(ECageType_Movies, sizeof(CMovie), alignof(CMovie) > 4 ? alignof(CMovie) : 4); // PS2: 0xe4, 4 (PS2 sizeof)
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCDPlayer__CCDPlayer___Create, ESingletonType_CDPlayer);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMusic__CMusic___Create, ESingletonType_Music);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSound__CSound___Create, ESingletonType_Sound);
	}
}


// 0x2b0cb8 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_AudioVideo_source_AudioVideo.cppMOaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_AudioVideo_source_AudioVideo_cppMOaaaa() {
                    /* end of inlined section */
  si_0x2ae710(1, 0xffff);
  return;
}

// 0x2b32c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2b32c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGamepad__CGamepad___Create, ESingletonType_Gamepad);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMemoryUnitPS2__IMemoryUnit___Create, ESingletonType_MemoryUnit);
	}
}


// 0x2b4c70 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Devices_Source_Devices.cpp9Daaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Devices_Source_Devices_cpp9Daaaa() {
                    /* end of inlined section */
  si_0x2b32c0(1, 0xffff);
  return;
}

// 0x2b7848 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2b7848(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CFilePS2__IFile__0___Create, EFactoryType_File);
		hamster__cage_detail__RegisterCagedType(ECageType_Files, sizeof(CFilePS2), alignof(CFilePS2) > 8 ? alignof(CFilePS2) : 8); // PS2: 0x48, 8 (PS2 sizeof)
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFileSystemPS2__IFileSystem___Create, ESingletonType_FileSystem);
	}
}


// 0x2b82c8 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_FileSystem_Source_FileSystem.cppyxaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_FileSystem_Source_FileSystem_cppyxaaaa() {
                    /* end of inlined section */
  si_0x2b7848(1, 0xffff);
  return;
}

// 0x2baeb0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2baeb0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameFont__IGameFont___Create, EFactoryType_Font);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFontManager__IFontManager___Create, ESingletonType_FontManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTextManager__ITextManager___Create, ESingletonType_TextManager);
		hamster__RegisterObject(hamster__CCagedObjectCreator_CTextStrings__ITextStrings__1___Create, EFactoryType_TextStrings);
		hamster__cage_detail__RegisterCagedType(ECageType_TextStrings, sizeof(CTextStrings), alignof(CTextStrings) > 4 ? alignof(CTextStrings) : 4); // PS2: 0x18, 4 (PS2 sizeof)
	}
}


// 0x2bbee8 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Font_Source_Font.cppBNaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Font_Source_Font_cppBNaaaa() {
                    /* end of inlined section */
  si_0x2baeb0(1, 0xffff);
  return;
}

// 0x2bd3e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2bd3e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CUserCommandProxy__IUserCommandProxy___Create, EObjectType_UserCommandProxy);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTaskManager__ITaskManager___Create, ESingletonType_TaskManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLoop__CLoop___Create, EObjectType_Loop);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLoop__CLoop___Create, EFactoryType_BackupLoop);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CStatusText__IStatusText___Create, ESingletonType_StatusText);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_mouse_control_detail__CMouseControl__IMouseControl___Create, EObjectType_MouseControl);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CUserMenu_Main__IUserMenu___Create, EObjectType_UserMainMenu);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CUserMenu_Sub__IUserMenu___Create, EObjectType_UserSubmenu);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFramework_PS2__IFramework___Create, EObjectType_Framework);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CHamsterInitialisation__IInterface___Create, EObjectType_HamsterInitialisation);
	}
}


// 0x2bd910 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Framework_Source_Framework.cppsnbaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Framework_Source_Framework_cppsnbaaa() {
                    /* end of inlined section */
  si_0x2bd3e0(1, 0xffff);
  return;
}

// 0x2bde48 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2bde48(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_HAnimControl__HAnimControl__3___Create, EFactoryType_HAnimControl);
		hamster__cage_detail__RegisterCagedType(ECageType_HAnimControl, sizeof(HAnimControl), alignof(HAnimControl) > 4 ? alignof(HAnimControl) : 4); // PS2: 0x44, 4 (PS2 sizeof)
		hamster__RegisterObject(hamster__CHamsterObjectCreator_HAnimSystem__HAnimSystem___Create, ESingletonType_HAnimSystem);
	}
}


// 0x2bec00 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_HAnim_Source_HAnim.cpp5Naaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_HAnim_Source_HAnim_cpp5Naaaa() {
                    /* end of inlined section */
  si_0x2bde48(1, 0xffff);
  return;
}

// 0x2bf430 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2bf430(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap__IInputMap__6___Create, EFactoryType_InputMap);
		hamster__cage_detail__RegisterCagedType(ECageType_HamsterInputMaps, sizeof(CInputMap), alignof(CInputMap) > 4 ? alignof(CInputMap) : 4); // PS2: 0x448, 4 (PS2 sizeof)
	}
}


// 0x2bfc68 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Input_source_input.cpplsaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Input_source_input_cpplsaaaa() {
                    /* end of inlined section */
  si_0x2bf430(1, 0xffff);
  return;
}

// 0x2bfea0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2bfea0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_COSControl__IOSControl___Create, ESingletonType_OSControl);
	}
}


// 0x2bff30 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Main_Source_Main.cpp6Daaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Main_Source_Main_cpp6Daaaa() {
                    /* end of inlined section */
  si_0x2bfea0(1, 0xffff);
  return;
}

// 0x2c5478 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2c5478(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRendererHandler__IRendererHandler___Create, EObjectType_RendererHandler);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_DebugModel__IDebugModel___Create, ESingletonType_DebugModel);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_COccluderManager__IOccluderManager___Create, ESingletonType_OccluderManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_COccluderModule__IOccluderModule___Create, EFactoryType_OccluderModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRuntimeModelManager__IRuntimeModelManager___Create, ESingletonType_RuntimeModelManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRuntimeModelModule__IRuntimeModelModule___Create, EFactoryType_RuntimeModelModule);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CPS2Renderer__IRenderer___Create, EObjectType_MainRenderer);
	}
}


// 0x2c7398 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Renderer_Source_Renderer.cppKdbaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Renderer_Source_Renderer_cppKdbaaa() {
                    /* end of inlined section */
  si_0x2c5478(1, 0xffff);
  return;
}

// 0x2c73b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2c73b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CRoadData__IRoadData___Create, ESingletonType_RoadData);
	}
}


// 0x2c7488 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Roads_source_roads.cppWIaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Roads_source_roads_cppWIaaaa() {
                    /* end of inlined section */
  si_0x2c73b8(1, 0xffff);
  return;
}

// 0x2cb758 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2cb758(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTowTruck__IVehicle___Create, EFactoryType_TowTruck);
		TURRET_NEG_CONST = TURRET_POS_CONST;
		GUN_NEG_CONST = GUN_POS_CONST;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CTank__IVehicle___Create, EFactoryType_Tank);
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_Tank__IDefineInputMap__27___Create, EFactoryType_InputMap_Tank);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_Tank), alignof(CInputMap_Tank) > 4 ? alignof(CInputMap_Tank) : 4); // PS2: 0x8c, 4 (PS2 sizeof)
		hamster__RegisterObject(hamster__CCagedObjectCreator_CTankBehaviour_InputMap__IVehicleBehaviour_InputMap__27___Create, EFactoryType_TankBehaviour_InputMap);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CTankBehaviour_InputMap), alignof(CTankBehaviour_InputMap) > 4 ? alignof(CTankBehaviour_InputMap) : 4); // PS2: 0x14, 4 (PS2 sizeof)
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVO3Manager__CVO3Manager___Create, ESingletonType_VO3Manager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVO3Module__IChunkDataModule___Create, EFactoryType_VO3Module);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVSCTManager__CVSCTManager___Create, ESingletonType_VSCTManager);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVSCTModule__IChunkDataModule___Create, EFactoryType_VSCTModule);
	}
}


// 0x2cc128 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Source_Vehicles.cppnLaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Source_Vehicles_cppnLaaaa() {
                    /* end of inlined section */
  si_0x2cb758(1, 0xffff);
  return;
}

// 0x2cc5c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2cc5c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVehicleSpecificationManager_Proper__IVehicleSpecificationManager___Create, ESingletonType_VehicleSpecificationManager);
	}
}


// 0x2cc8a0 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationManager.cppjLaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationManager_cppjLaaaa() {
                    /* end of inlined section */
  si_0x2cc5c8(1, 0xffff);
  return;
}

// 0x2cc8c0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2cc8c0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator__anonymous___CVehicleSpecificationModule__IChunkDataModule___Create, EFactoryType_VehicleSpecificationModule);
	}
}


// 0x2cca28 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationModule.cpp8qbaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationModule_cpp8qbaaa() {
                    /* end of inlined section */
  si_0x2cc8c0(1, 0xffff);
  return;
}

// 0x2d5940 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2d5940(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CBikeHandling__IHandling___Create, EFactoryType_Bike_Handling);
	}
}


// 0x2d61c0 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Bike_CBikeHandling.cppOSaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Bike_CBikeHandling_cppOSaaaa() {
                    /* end of inlined section */
  si_0x2d5940(1, 0xffff);
  return;
}

// 0x2dabc0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2dabc0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCarHandling__IHandling___Create, EFactoryType_Car_Handling);
	}
}


// 0x2db850 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_CHandling.cppKDaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_CHandling_cppKDaaaa() {
                    /* end of inlined section */
  si_0x2dabc0(1, 0xffff);
  return;
}

// 0x2df948 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2df948(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// (empty element-constructor loop in the PS2 code: trivial constructors)
		// (empty element-constructor loop in the PS2 code: trivial constructors)
	}
}


// 0x2dfae0 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_handling.cppLKaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Car_handling_cppLKaaaa() {
                    /* end of inlined section */
  si_0x2df948(1, 0xffff);
  return;
}

// 0x2e2420 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2e2420(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		AP_F4(_10nIATrailer_g_DummyVector.m_Vector)[0] = 0.0f;
		AP_F4(_10nIATrailer_g_DummyVector.m_Vector)[1] = 0.0f;
		AP_F4(_10nIATrailer_g_DummyVector.m_Vector)[2] = 0.0f;
		AP_F4(_10nIATrailer_g_DummyVector.m_Vector)[3] = 1.0f;
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CATruck__IVehicle___Create, EFactoryType_ATruck);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CATrailer__IVehicle___Create, EFactoryType_ATrailer);
	}
}


// 0x2e2be0 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Specials_CATruck.cppVHaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Specials_CATruck_cppVHaaaa() {
                    /* end of inlined section */
  si_0x2e2420(1, 0xffff);
  return;
}

// 0x2f8c80 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2f8c80(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		PAD_STEER_MAX_INWARD_SLEW = PAD_STEER_MAX_OUTWARD_SLEW + PAD_STEER_MAX_OUTWARD_SLEW;
		hamster__RegisterObject(hamster__CCagedObjectCreator_CVehicleBehaviour_InputMap__IVehicleBehaviour_InputMap__27___Create, EFactoryType_VehicleBehaviour_InputMap);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CVehicleBehaviour_InputMap), alignof(CVehicleBehaviour_InputMap) > 4 ? alignof(CVehicleBehaviour_InputMap) : 4); // PS2: 0x18, 4 (PS2 sizeof)
	}
}


// 0x2f8d78 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleBehaviour_InputMap.cpp0laaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleBehaviour_InputMap_cpp0laaaa() {
                    /* end of inlined section */
  si_0x2f8c80(1, 0xffff);
  return;
}

// 0x2fe4f8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2fe4f8(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVehicleManager__IVehicleManager___Create, ESingletonType_VehicleManager);
	}
}


// 0x2ffa70 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleManager.cppJobaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleManager_cppJobaaa() {
                    /* end of inlined section */
  si_0x2fe4f8(1, 0xffff);
  return;
}

// 0x302698 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x302698(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		_25nVehicleHardcodedDefaults_DefaultHandling.SetDefaults();
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[0].key = eVProp_first;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[4].val.data = 0x453b8000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[8].val.data = 0x44160000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[9].val.data = 0xc3fa0000;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[0].val.data = 0x45228000;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[1].val.data = 0x44a9a0a4;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[2].val.data = 0x44901ccd;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[4].val.data = 0x47a74400;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[5].val.data = 0x4670a000;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[6].key = eVProp_MOIscale2;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[0].val.data = 0x459d8000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[1].key = eVPropVersion;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[1].val.data = 0x45fe163e;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[2].key = eVProp_sus_damp;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[2].val.data = 0x45bb8000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[3].key = eVProp_Flfriction;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[3].val.data = 0x453b8000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[4].key = eVProp_Rlfriction;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[5].key = eVProp_MOI_x;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[6].key = eVProp_MOI_y;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[7].key = eVProp_MOI_z;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[8].key = eVProp_thrust_fwd;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[9].key = eVProp_thrust_rvs;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[5].val.data = 0x476a6000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[6].val.data = 0x476a6000;
		_25nVehicleHardcodedDefaults_TruckHandlingDefaults[7].val.data = 0x472fc800;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[1].key = eVPropVersion;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[3].val.data = 0x47a74400;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[2].key = eVProp_sus_damp;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[3].key = eVProp_MOI_x;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[5].key = eVProp_MOI_z;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[4].key = eVProp_MOI_y;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[6].val.data = 0x3e800000;
		_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[0].key = eVProp_first;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[8].val.data = 0x3cf2fba7;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[9].val.data = 0xc3960000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[0].val.data = 0x459d8000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[1].val.data = 0x45fe163e;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[4].val.data = 0x44ed8000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[6].val.data = 0x476a6000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[7].val.data = 0x472fc800;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[2].val.data = 0x45bb8000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[8].val.data = 0x43960000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[0].val.data = 0x469c4000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[1].key = eVProp_Rlfriction;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[1].val.data = 0x471c4000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[2].val.data = 0x44fa0000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[3].val.data = 0xc4bb8000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[4].val.data = 0xc1400000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[5].key = eVProp_TopSpeed;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[5].val.data = 0x43c80000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[1].key = eVPropVersion;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[2].key = eVProp_sus_damp;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[3].key = eVProp_Flfriction;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[5].key = eVProp_MOI_x;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[6].key = eVProp_MOI_y;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[7].key = eVProp_MOI_z;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[8].key = eVProp_thrust_fwd;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[9].key = eVProp_thrust_rvs;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[3].val.data = 0x44ed8000;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[4].key = eVProp_Rlfriction;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[5].val.data = 0x476a6000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[0].key = eVProp_Flfriction;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[2].key = eVProp_thrust_fwd;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[3].key = eVProp_thrust_rvs;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[4].key = eVProp_LandGravity;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[6].key = eVProp_MOI_z;
		_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[0].key = eVProp_first;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[6].val.data = 0x44871f92;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[9].key = eVProp_SteerAngle;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[10].key = eVProp_AggressiveBrakingPressure;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[10].val.data = 0x3fc00000;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[7].val.data = 0x45835eb2;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[9].val.data = 0x4239ffda;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[0].key = eVPropVersion;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[0].val.data = 0x449c363c;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[1].key = eVProp_sus_damp;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[2].key = eVProp_Flfriction;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[4].key = eVProp_MOI_y;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[5].key = eVProp_MOI_z;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[3].key = eVProp_MOI_x;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[4].val.data = 0x45962315;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[7].key = eVProp_thrust_rvs;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[8].key = eVProp_rideheight;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[1].val.data = 0x44705370;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[2].val.data = 0x442d08e0;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[5].val.data = 0x44703820;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[6].val.data = 0x438a6d80;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[7].val.data = 0xc3869520;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[6].key = eVProp_thrust_fwd;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[8].val.data = 0x3e800000;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[9].key = eVProp_COMoffset_z;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[10].key = eVProp_LandGravity;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[9].val.data = 0;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[10].val.data = 0xc10553f8;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[0xb].key = eVProp_AirGravity;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[0xb].val.data = 0xc1c40000;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[0xc].key = eVProp_COGh;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[7].key = eVProp_MOI_y;
		_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[8].key = eVProp_COGh;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[3].val.data = 0x45962315;
		_25nVehicleHardcodedDefaults_TomsSpecialDefaults[0xc].val.data = 0x3e72fba7;
		_25nVehicleHardcodedDefaults_TruckHandling.SetDefaults();
		for (int i = 0; i < (int)(sizeof(_25nVehicleHardcodedDefaults_TruckHandlingDefaults) / sizeof(_25nVehicleHardcodedDefaults_TruckHandlingDefaults[0])); i++) _25nVehicleHardcodedDefaults_TruckHandling.m_TweakVals[_25nVehicleHardcodedDefaults_TruckHandlingDefaults[i].key].data = _25nVehicleHardcodedDefaults_TruckHandlingDefaults[i].val.data;
		_25nVehicleHardcodedDefaults_TrailerHandling.SetDefaults();
		for (int i = 0; i < 7; i++) _25nVehicleHardcodedDefaults_TrailerHandling.m_TweakVals[_25nVehicleHardcodedDefaults_TrailerHandlingDefaults[i].key].data = _25nVehicleHardcodedDefaults_TrailerHandlingDefaults[i].val.data;
		_25nVehicleHardcodedDefaults_NiceTruckHandling.SetDefaults();
		for (int i = 0; i < 10; i++) _25nVehicleHardcodedDefaults_NiceTruckHandling.m_TweakVals[_25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[i].key].data = _25nVehicleHardcodedDefaults_NiceTruckHandlingDefaults[i].val.data;
		_25nVehicleHardcodedDefaults_SuperCarHandling.SetDefaults();
		for (int i = 0; i < 0xb; i++) _25nVehicleHardcodedDefaults_SuperCarHandling.m_TweakVals[_25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[i].key].data = _25nVehicleHardcodedDefaults_SuperCarHandlingDefaults[i].val.data;
		_25nVehicleHardcodedDefaults_TomsSpecialHandling.SetDefaults();
		for (int i = 0; i < 0xd; i++) _25nVehicleHardcodedDefaults_TomsSpecialHandling.m_TweakVals[_25nVehicleHardcodedDefaults_TomsSpecialDefaults[i].key].data = _25nVehicleHardcodedDefaults_TomsSpecialDefaults[i].val.data;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0] = 200.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[6] = 4.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[7] = 7.111111f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[8] = 512.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[9] = 3000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[10] = 1260.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0xb] = 52.5f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0xc] = 37.5f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0xd] = 14.765625f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0xe] = 0.03125f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x11] = 45000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x12] = 600.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x13] = -500.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x14] = 269.16504f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x15] = 20.25f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x16] = -2.75f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x17] = 32.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x18] = 1.875f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[1] = 499.97998f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[2] = 2000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[3] = 0.4f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0xf] = 60000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x10] = 60000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x19] = 0.25f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x1a] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x1c] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[4] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[5] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x1b] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x1d] = BITCAST(float,_25nVehicleHardcodedDefaults_static_true);
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x1e] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x1f] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x20] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x25] = 0.125f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x28] = 3000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x29] = 18000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x2a] = 19500.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x2b] = 110.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x30] = -1000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x31] = 60.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x33] = 120.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x34] = 135.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x35] = 145.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x36] = 155.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x37] = 7.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x24] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x26] = 0.4f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x27] = 0.4f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x2c] = 20000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x2e] = 20000.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x38] = 10.5f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x3b] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x3c] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x3d] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x21] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x22] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x23] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x2d] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x2f] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x32] = 90.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x39] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x3a] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x3e] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x3f] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x40] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x41] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x42] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x4a] = 19.444445f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x56] = 12.500001f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x57] = 5.555556f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x58] = 2.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x5d] = -20.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x61] = 0.85f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x43] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x4c] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x4d] = 0.3f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x4f] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x50] = 0.1f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x52] = 40.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x55] = 0.4f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x59] = 0.1f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x5b] = 50.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x5c] = 5.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x5e] = 0.05f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x5f] = 40.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x60] = 5.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[99] = 0.12f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x44] = 0.5f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x45] = 1.2f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x46] = 100.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x47] = 200.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x48] = 90.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x49] = 30.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x4b] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x4e] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x51] = 15.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x53] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x54] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x5a] = 0.6f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x62] = 10.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[100] = 100.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x68] = 47.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x69] = -0.3f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x6a] = 77.77778f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x6c] = 0.69f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x6e] = 0.8f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x6f] = 8.333334f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x70] = 250.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x74] = 1.98f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x66] = 0.3f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x67] = 50.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x6b] = 0.4f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x6d] = 0.1f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x71] = 0.05f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x73] = 0.2f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x75] = 1.4492754f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x76] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x78] = 5.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x7c] = 3.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x7e] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x7f] = 3.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x81] = 0.3f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x82] = 0.2f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x83] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x84] = 1.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x65] = 0.9f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x72] = 1.2f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x77] = 0.9f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x79] = 30.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x7a] = 10.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x7b] = 1.5f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x7d] = 15.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x80] = 20.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x85] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x86] = 0.0f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x89] = 16.666668f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x87] = 0.26f;
		_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[0x88] = 0.28f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0] = 200.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[6] = 4.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[7] = 7.111111f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[8] = 512.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[9] = 3000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[10] = 1260.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0xb] = 52.5f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0xc] = 37.5f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0xd] = 14.765625f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0xe] = 0.03125f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x11] = 45000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x12] = 600.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x13] = -500.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x14] = 269.16504f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x15] = 20.25f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x16] = -2.75f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x17] = 32.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x18] = 1.875f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[1] = 499.97998f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[2] = 2000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[3] = 0.4f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0xf] = 60000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x10] = 60000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x19] = 0.25f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x1a] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x1c] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[4] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[5] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x1b] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x1d] = BITCAST(float,_25nVehicleHardcodedDefaults_static_true);
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x1e] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x28] = 1000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x25] = 0.125f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x2a] = 6500.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x31] = 60.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x30] = -1000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x34] = 135.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x33] = 120.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x36] = 155.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x35] = 145.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x38] = 10.5f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x29] = 6000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x24] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x26] = 0.4f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x27] = 0.4f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x2c] = 20000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x2e] = 20000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x37] = 7.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x3b] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x3c] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x3d] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x1f] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x20] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x21] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x22] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x23] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x2b] = 100.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x2d] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x2f] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x32] = 90.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x39] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x3a] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x3e] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x3f] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x40] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x56] = 12.500001f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x4a] = 19.444445f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x58] = 2.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x57] = 5.555556f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x61] = 0.85f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x43] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x4c] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x4d] = 0.3f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x4f] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x50] = 0.1f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x52] = 40.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x55] = 0.4f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x59] = 0.1f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x5b] = 50.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x5c] = 5.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x5d] = -20.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x5e] = 0.05f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x5f] = 40.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x60] = 5.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x41] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x42] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x44] = 0.5f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x45] = 1.2f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x46] = 100.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x47] = 200.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x48] = 90.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x49] = 30.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x4b] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x4e] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x51] = 15.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x53] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x54] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x5a] = 0.6f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x62] = 10.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[100] = 80.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[99] = 0.12f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x68] = 47.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x69] = -0.3f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x6a] = 77.77778f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x6e] = 0.8f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x6f] = 8.333334f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x70] = 250.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x74] = 1.98f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x83] = 0.7f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x66] = 0.3f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x67] = 50.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x6b] = 0.4f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x6d] = 0.1f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x71] = 0.05f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x73] = 0.2f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x75] = 1.4492754f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x76] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x78] = 5.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x7c] = 3.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x7e] = 1.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x7f] = 3.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x81] = 0.3f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x82] = 0.2f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x65] = 0.9f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x6c] = 0.6f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x72] = 1.2f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x77] = 0.9f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x79] = 30.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x7a] = 10.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x7b] = 1.5f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x7d] = 15.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x80] = 20.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x84] = 0.5f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x87] = 0.26f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x89] = 16.666668f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x88] = 0.28f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[1] = 499.97998f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[2] = 2000.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x85] = 0.0f;
		_25nVehicleHardcodedDefaults_VRodHandlingDefaults[0x86] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0] = 200.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[6] = 4.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[7] = 7.111111f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[8] = 512.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[9] = 3000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[10] = 1260.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0xb] = 52.5f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0xc] = 37.5f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0xd] = 14.765625f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0xe] = 0.03125f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x11] = 45000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x12] = 600.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x13] = -500.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x14] = 269.16504f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x15] = 20.25f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x16] = -2.75f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x17] = 32.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[3] = 0.4f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0xf] = 60000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x10] = 60000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x18] = 1.875f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x19] = 0.25f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x1a] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[4] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[5] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x1b] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x1c] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x28] = 1500.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x32] = 55.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x2a] = 9500.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x25] = 0.125f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x30] = -1000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x2b] = 60.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x35] = 145.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x37] = 7.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x29] = 8000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x33] = 68.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x34] = 72.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x24] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x26] = 0.4f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x27] = 0.4f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x2c] = 20000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x2e] = 20000.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x31] = 40.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x36] = 155.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x38] = 10.5f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x3b] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x3c] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x3d] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x1d] = BITCAST(float,_25nVehicleHardcodedDefaults_static_true);
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x1e] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x1f] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x20] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x21] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x22] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x23] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x2d] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x2f] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x39] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x3a] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x3e] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x56] = 12.500001f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x4a] = 19.444445f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x57] = 5.555556f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x5d] = -20.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x43] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x4c] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x4d] = 0.3f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x4f] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x50] = 0.1f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x52] = 40.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x55] = 0.4f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x58] = 2.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x59] = 0.1f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x5b] = 50.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x5c] = 5.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x5e] = 0.05f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x5f] = 40.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x44] = 0.5f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x3f] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x40] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x41] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x42] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x45] = 1.2f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x46] = 100.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x47] = 200.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x48] = 90.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x49] = 30.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x4b] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x4e] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x51] = 15.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x53] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x54] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x5a] = 0.6f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x60] = 5.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x61] = 0.85f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x69] = -0.3f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[99] = 0.12f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x6a] = 77.77778f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x6f] = 8.333334f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x6e] = 0.8f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x70] = 250.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x75] = 1.4492754f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[100] = 40.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x66] = 0.3f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x67] = 50.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x6b] = 0.4f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x6d] = 0.1f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x71] = 0.05f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x73] = 0.2f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x74] = 1.98f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x76] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x78] = 5.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x7c] = 3.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x7e] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x7f] = 3.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x81] = 0.3f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x7b] = 1.5f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x80] = 20.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x62] = 10.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x65] = 0.9f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x68] = 20.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x6c] = 0.6f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x72] = 1.2f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x77] = 0.9f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x79] = 30.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x7a] = 10.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x7d] = 15.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x82] = 0.2f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x89] = 16.666668f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x87] = 0.27f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x88] = 0.29f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0] = 500.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[6] = 4.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[7] = 7.111111f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[8] = 512.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[10] = 1260.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb] = 52.5f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xc] = 37.5f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xd] = 14.765625f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xe] = 0.03125f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x11] = 45000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x12] = 600.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x13] = -500.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x14] = 269.16504f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x15] = 20.25f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x16] = -2.75f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x17] = 32.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x10] = 60000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x18] = 1.875f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x19] = 0.25f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x83] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x84] = 1.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x85] = 0.0f;
		_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[0x86] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[3] = 0.4f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[9] = 3000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xf] = 60000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[1] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[2] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[4] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[5] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x1a] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x28] = 3000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x25] = 0.125f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x29] = 18000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x2a] = 19500.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x2b] = 110.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x30] = -1000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x31] = 60.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x33] = 120.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x34] = 135.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x35] = 145.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x36] = 155.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x37] = 7.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x2e] = 20000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x38] = 10.5f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x1c] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x24] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x26] = 0.4f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x27] = 0.4f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x2c] = 20000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x3b] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x1d] = BITCAST(float,_25nVehicleHardcodedDefaults_static_true);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x1b] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x1e] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x1f] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x20] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x21] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x22] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x23] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x2d] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x2f] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x32] = 90.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x39] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x3a] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x3c] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x40] = 2.222f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x42] = 15.555f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x45] = 7.5f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x4a] = 19.444445f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x56] = 12.500001f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x57] = 5.555556f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x3d] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x3e] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x3f] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x4c] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x4f] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x41] = 8.888f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x44] = 3.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x58] = 2.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x5d] = -20.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x43] = 2.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x4d] = 0.3f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x50] = 0.1f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x52] = 40.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x55] = 0.4f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x59] = 0.1f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x5b] = 50.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x5c] = 5.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x47] = 200.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x48] = 90.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x49] = 30.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x51] = 15.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x5a] = 0.6f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x46] = 100.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x4b] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x4e] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x53] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x54] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x5e] = 0.05f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x61] = 0.85f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[99] = 0.12f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x6b] = 0.4f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x68] = 47.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x69] = -0.3f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x6a] = 77.77778f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x6c] = 0.69f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x6e] = 0.8f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x5f] = 40.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x67] = 50.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x6d] = 0.1f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x6f] = 8.333334f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x71] = 0.05f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x74] = 1.98f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x75] = 1.4492754f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x60] = 5.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x66] = 0.3f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x70] = 250.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x73] = 0.2f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x76] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x62] = 10.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[100] = 100.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x72] = 1.2f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x65] = 0.9f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x77] = 0.9f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x78] = 5.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x79] = 30.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x7a] = 10.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x7b] = 1.5f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x7c] = 3.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x7d] = 15.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x7e] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x7f] = 3.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x80] = 20.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x81] = 0.3f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x82] = 0.2f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x83] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x84] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x85] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x86] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x87] = 0.26f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x88] = 0.28f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x89] = 16.666668f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x8a] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x8b] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x8c] = -8.333f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x8d] = -9.8f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x8e] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x8f] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x90] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x91] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x92] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x93] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x94] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x95] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x96] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x97] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x98] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x99] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x9a] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x9b] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x9c] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x9d] = BITCAST(float,_25nVehicleHardcodedDefaults_nerd);
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x9e] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0x9f] = 0.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa0] = 75.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa1] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa2] = 2.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa3] = 3.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa4] = 1.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa5] = 0.25f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa6] = 0.75f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa7] = 230.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa8] = 300.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xa9] = 450.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xaa] = 150.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xab] = 0.9f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xac] = 0.2f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xad] = 0.2617994f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xae] = 0.8726647f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xaf] = 500.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb0] = 400.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb1] = 250.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb2] = 1000.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb3] = 230.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb4] = 150.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb5] = 10.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb7] = 750.0f;
		_25nVehicleHardcodedDefaults_BoatHandlingDefaults[0xb6] = 20.0f;
		_25nVehicleHardcodedDefaults_DucatiHandling.SetDefaults();
		for (int i = 0; i < 0x8a; i++) memcpy(&_25nVehicleHardcodedDefaults_DucatiHandling.m_TweakVals[i].data, &_25nVehicleHardcodedDefaults_DucatiHandlingDefaults[i], 4);
		_25nVehicleHardcodedDefaults_VRodHandling.SetDefaults();
		for (int i = 0; i < 0x8a; i++) memcpy(&_25nVehicleHardcodedDefaults_VRodHandling.m_TweakVals[i].data, &_25nVehicleHardcodedDefaults_VRodHandlingDefaults[i], 4);
		_25nVehicleHardcodedDefaults_NiceMopedHandling.SetDefaults();
		for (int i = 0; i < 0x8a; i++) memcpy(&_25nVehicleHardcodedDefaults_NiceMopedHandling.m_TweakVals[i].data, &_25nVehicleHardcodedDefaults_NiceMopedHandlingDefaults[i], 4);
		_25nVehicleHardcodedDefaults_BoatHandling.SetDefaults();
		for (int i = 0; i < 0xb8; i++) memcpy(&_25nVehicleHardcodedDefaults_BoatHandling.m_TweakVals[i].data, &_25nVehicleHardcodedDefaults_BoatHandlingDefaults[i], 4);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_IVehicleSpecificationInternal__IVehicleSpecification___Create, EFactoryType_VehicleSpecification);
	}
}


// 0x304f00 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleSpecification.cppdHaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleSpecification_cppdHaaaa() {
                    /* end of inlined section */
  si_0x302698(1, 0xffff);
  return;
}

// 0x305928 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x305928(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_Vehicle__IDefineInputMap__27___Create, EFactoryType_InputMap_Vehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_Vehicle), alignof(CInputMap_Vehicle) > 4 ? alignof(CInputMap_Vehicle) : 4); // PS2: 0x8c, 4 (PS2 sizeof)
	}
}


// 0x305968 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_Ps2_CInputMap_Vehicle_PS2.cppbyaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_Ps2_CInputMap_Vehicle_PS2_cppbyaaaa() {
                    /* end of inlined section */
  si_0x305928(1, 0xffff);
  return;
}

// 0x305c90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x305c90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_VehicleBike__IDefineInputMap__27___Create, EFactoryType_InputMap_VehicleBike);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_VehicleBike), alignof(CInputMap_VehicleBike) > 4 ? alignof(CInputMap_VehicleBike) : 4); // PS2: 0x8c, 4 (PS2 sizeof)
	}
}


// 0x305cd0 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_Ps2_CInputMap_VehicleBike_PS2.cpp2Gaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_Ps2_CInputMap_VehicleBike_PS2_cpp2Gaaaa() {
                    /* end of inlined section */
  si_0x305c90(1, 0xffff);
  return;
}

// 0x307ce0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x307ce0(int __initialize_p, int __priority) {

}


// 0x307d10 _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_VirtualVehicle_virtualVehicle.cppTDaaaa
void _GLOBAL__I_z__Projects_Vehicles_Dev_Vehicles_VirtualVehicle_virtualVehicle_cppTDaaaa() {
                    /* end of inlined section */
  si_0x307ce0(1, 0xffff);
  return;
}

