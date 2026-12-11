// STATUS: PORTED (per-TU static inits = si_0xADDR helpers; RegisterCagedType gets PC sizeof/alignof) // note: 0x1fbf58 ActionMaps::m_actionNames = literal pointers (some mid-literal, "EInputAction_X"+13, as the asm); tester cannot map char* stored in a global array (port 0xffffffff even for whole literals)
// bucket: vecmath   PS2 file: other/SDK/fuz/fuz/container/aligned_array_generator.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/container/aligned_array_generator.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x103c38 __static_initialization_and_destruction_0
void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AICivilianCarClass__AICivilianCarClass___Create, EFactoryType_AICivilianCar);
	}
}

// 0x1040a0 _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_AICivilianCar.cppPQaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Civilian_Car_AICivilianCar_cppPQaaaa() {
                    /* end of inlined section */
  __static_initialization_and_destruction_0(1,0xffff);
  return;
}

// 0x122f40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x122f40(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&_44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[0]) AICopCarCoordinatorBehaviourPlanClass(E_SATLVL_BEHIND, E_SATLVL_BEHIND_OVERLAP);
		new ((void *)&_44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[1]) AICopCarCoordinatorBehaviourPlanClass(E_SATLVL_BEHIND, E_SATLVL_AHEAD_OVERLAP);
		new ((void *)&_44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[2]) AICopCarCoordinatorBehaviourPlanClass(E_SATLVL_BEHIND_OVERLAP, E_SATLVL_BEHIND_OVERLAP);
		new ((void *)&_44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[3]) AICopCarCoordinatorBehaviourPlanClass(E_SATLVL_WITH, E_SATLVL_WITH);
		new ((void *)&_44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[4]) AICopCarCoordinatorBehaviourPlanClass(E_SATLVL_AHEAD_OVERLAP, E_SATLVL_AHEAD_OVERLAP);
		new ((void *)&_44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[5]) AICopCarCoordinatorBehaviourPlanClass(E_SATLVL_AHEAD, E_SATLVL_AHEAD);
	}
}


// 0x122ff0 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorBehaviours_AICopCarCoordinatorBehaviourPlanLibrary_AICopCarCoordinatorBehaviourPlanLibrary.cppELaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorBehaviours_AICopCarCoordinatorBehaviourPlanLibrary_AICopCarCoordinatorBehaviourPlanLibrary_cppELaaaa() {
                    /* end of inlined section */
  si_0x122f40(1, 0xffff);
  return;
}

// 0x123058 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x123058(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_100_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_100 = *(AICopCarCoordinatorBehaviourClass *)AStack_100_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_120_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_120 = *(AICopCarCoordinatorBehaviourClass *)AStack_120_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_140_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_140 = *(AICopCarCoordinatorBehaviourClass *)AStack_140_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_160_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_160 = *(AICopCarCoordinatorBehaviourClass *)AStack_160_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_180_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_180 = *(AICopCarCoordinatorBehaviourClass *)AStack_180_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_1a0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_1a0 = *(AICopCarCoordinatorBehaviourClass *)AStack_1a0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_1c0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_1c0 = *(AICopCarCoordinatorBehaviourClass *)AStack_1c0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_1e0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_1e0 = *(AICopCarCoordinatorBehaviourClass *)AStack_1e0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_200_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_200 = *(AICopCarCoordinatorBehaviourClass *)AStack_200_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_220_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_220 = *(AICopCarCoordinatorBehaviourClass *)AStack_220_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_240_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_240 = *(AICopCarCoordinatorBehaviourClass *)AStack_240_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_260_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_260 = *(AICopCarCoordinatorBehaviourClass *)AStack_260_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_280_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_280 = *(AICopCarCoordinatorBehaviourClass *)AStack_280_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_2a0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_2a0 = *(AICopCarCoordinatorBehaviourClass *)AStack_2a0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_2c0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_2c0 = *(AICopCarCoordinatorBehaviourClass *)AStack_2c0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_2e0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_2e0 = *(AICopCarCoordinatorBehaviourClass *)AStack_2e0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_300_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_300 = *(AICopCarCoordinatorBehaviourClass *)AStack_300_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_320_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_320 = *(AICopCarCoordinatorBehaviourClass *)AStack_320_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_340_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_340 = *(AICopCarCoordinatorBehaviourClass *)AStack_340_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_360_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_360 = *(AICopCarCoordinatorBehaviourClass *)AStack_360_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_380_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_380 = *(AICopCarCoordinatorBehaviourClass *)AStack_380_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_3a0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_3a0 = *(AICopCarCoordinatorBehaviourClass *)AStack_3a0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_3c0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_3c0 = *(AICopCarCoordinatorBehaviourClass *)AStack_3c0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_3e0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_3e0 = *(AICopCarCoordinatorBehaviourClass *)AStack_3e0_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_400_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_400 = *(AICopCarCoordinatorBehaviourClass *)AStack_400_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_420_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_420 = *(AICopCarCoordinatorBehaviourClass *)AStack_420_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_440_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_440 = *(AICopCarCoordinatorBehaviourClass *)AStack_440_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_460_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_460 = *(AICopCarCoordinatorBehaviourClass *)AStack_460_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_480_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_480 = *(AICopCarCoordinatorBehaviourClass *)AStack_480_raw;
		alignas(AICopCarCoordinatorBehaviourClass) unsigned char AStack_e0_raw[sizeof(AICopCarCoordinatorBehaviourClass)]; AICopCarCoordinatorBehaviourClass &AStack_e0 = *(AICopCarCoordinatorBehaviourClass *)AStack_e0_raw;
		AICopCarCoordinatorBehaviourClass *pAStack_64;
		AICopCarCoordinatorBehaviourClass *pAStack_68;
		AICopCarCoordinatorBehaviourClass *pAStack_6c;
		AICopCarCoordinatorBehaviourClass *pAStack_70;
		AICopCarCoordinatorBehaviourClass *pAStack_74;
		AICopCarCoordinatorBehaviourClass *pAStack_78;
		AICopCarCoordinatorBehaviourClass *pAStack_7c;
		AICopCarCoordinatorBehaviourClass *pAStack_80;
		AICopCarCoordinatorBehaviourClass *pAStack_84;
		AICopCarCoordinatorBehaviourClass *pAStack_88;
		AICopCarCoordinatorBehaviourClass *pAStack_8c;
		AICopCarCoordinatorBehaviourClass *pAStack_90;
		AICopCarCoordinatorBehaviourClass *pAStack_94;
		AICopCarCoordinatorBehaviourClass *pAStack_98;
		AICopCarCoordinatorBehaviourClass *pAStack_9c;
		AICopCarCoordinatorBehaviourClass *pAStack_a0;
		AICopCarCoordinatorBehaviourClass *pAStack_a4;
		AICopCarCoordinatorBehaviourClass *pAStack_a8;
		AICopCarCoordinatorBehaviourClass *pAStack_ac;
		AICopCarCoordinatorBehaviourClass *pAStack_b0;
		AICopCarCoordinatorBehaviourClass *pAStack_b4;
		AICopCarCoordinatorBehaviourClass *pAStack_b8;
		AICopCarCoordinatorBehaviourClass *pAStack_bc;
		AICopCarCoordinatorBehaviourClass *pAStack_c0;
		int iVar1;
		AICopCarCoordinatorBehaviourStrategyClass *pAVar2;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray;
		new ((void *)(&AStack_480)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		iVar1 = 2;
		new ((void *)(&AStack_460)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		new ((void *)(&AStack_440)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		pAStack_74 = &AStack_3c0;
		pAStack_64 = &AStack_3a0;
		pAStack_b8 = &AStack_380;
		pAStack_ac = &AStack_360;
		pAStack_a0 = &AStack_340;
		pAStack_94 = &AStack_320;
		pAStack_88 = &AStack_300;
		pAStack_7c = &AStack_2e0;
		pAStack_6c = &AStack_2c0;
		pAStack_c0 = &AStack_2a0;
		pAStack_b4 = &AStack_280;
		pAStack_a8 = &AStack_260;
		pAStack_9c = &AStack_240;
		pAStack_90 = &AStack_220;
		pAStack_84 = &AStack_200;
		pAStack_78 = &AStack_1e0;
		pAStack_68 = &AStack_1c0;
		pAStack_bc = &AStack_1a0;
		pAStack_b0 = &AStack_180;
		pAStack_a4 = &AStack_160;
		pAStack_98 = &AStack_140;
		pAStack_8c = &AStack_120;
		pAStack_80 = &AStack_100;
		pAStack_70 = &AStack_e0;
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_rRiskRating = 0.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_ui8NumParticipants = 0;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_rObstructionRating = 0.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_rAggressionRating = 0.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[0].m_eBehaviourType = AStack_480.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[0].m_eBehaviourDirection = AStack_480.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[0].m_eBehaviourStrength = AStack_480.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[0].m_eBehaviourDuration = AStack_480.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_480.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[0].m_eBehaviourEnd = AStack_480.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[1].m_eBehaviourType = AStack_460.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[1].m_eBehaviourDirection = AStack_460.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[1].m_eBehaviourStrength = AStack_460.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[1].m_eBehaviourDuration = AStack_460.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_460.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[1].m_eBehaviourEnd = AStack_460.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 1;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[2].m_eBehaviourType = AStack_440.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[2].m_eBehaviourDirection = AStack_440.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[2].m_eBehaviourStrength = AStack_440.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[2].m_eBehaviourDuration = AStack_440.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_440.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[0].m_BehaviourArray[2].m_eBehaviourEnd = AStack_440.m_eBehaviourEnd;
		new ((void *)(&AStack_420)) AICopCarCoordinatorBehaviourClass(E_BTYPE_RAM, E_BDIR_MIDDLE, E_BSTR_HARD, E_BDUR_SHORT, E_BREP_NONE, E_BEND_ABORT);
		iVar1 = 2;
		new ((void *)(&AStack_400)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		new ((void *)(&AStack_3e0)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_ui8NumParticipants = 0x01;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_rRiskRating = 0.5f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_rObstructionRating = 0.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_rAggressionRating = 1.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[0].m_eBehaviourType = AStack_420.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[0].m_eBehaviourDirection = AStack_420.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[0].m_eBehaviourStrength = AStack_420.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[0].m_eBehaviourDuration = AStack_420.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_420.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[0].m_eBehaviourEnd = AStack_420.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[1].m_eBehaviourType = AStack_400.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[1].m_eBehaviourDirection = AStack_400.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[1].m_eBehaviourStrength = AStack_400.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[1].m_eBehaviourDuration = AStack_400.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_400.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[1].m_eBehaviourEnd = AStack_400.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[2].m_eBehaviourType = AStack_3e0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[2].m_eBehaviourDirection = AStack_3e0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[2].m_eBehaviourStrength = AStack_3e0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[2].m_eBehaviourDuration = AStack_3e0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_3e0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[1].m_BehaviourArray[2].m_eBehaviourEnd = AStack_3e0.m_eBehaviourEnd;
		new ((void *)(pAStack_74)) AICopCarCoordinatorBehaviourClass(E_BTYPE_FISHTAIL, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_ABORT);
		new ((void *)(pAStack_64)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		new ((void *)(pAStack_b8)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_ui8NumParticipants = 0x01;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_rRiskRating = 0.5f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_rObstructionRating = 0.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_rAggressionRating = 0.6f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[0].m_eBehaviourType = AStack_3c0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[0].m_eBehaviourDirection = AStack_3c0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[0].m_eBehaviourStrength = AStack_3c0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[0].m_eBehaviourDuration = AStack_3c0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_3c0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[0].m_eBehaviourEnd = AStack_3c0.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 3;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[1].m_eBehaviourType = AStack_3a0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[1].m_eBehaviourDirection = AStack_3a0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[1].m_eBehaviourStrength = AStack_3a0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[1].m_eBehaviourDuration = AStack_3a0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_3a0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[1].m_eBehaviourEnd = AStack_3a0.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[2].m_eBehaviourType = AStack_380.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[2].m_eBehaviourDirection = AStack_380.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[2].m_eBehaviourStrength = AStack_380.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[2].m_eBehaviourDuration = AStack_380.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_380.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[2].m_BehaviourArray[2].m_eBehaviourEnd = AStack_380.m_eBehaviourEnd;
		new ((void *)(pAStack_ac)) AICopCarCoordinatorBehaviourClass(E_BTYPE_BROADSIDE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_ABORT);
		new ((void *)(pAStack_a0)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		new ((void *)(pAStack_94)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_ui8NumParticipants = 0x01;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_rRiskRating = 0.8f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_rObstructionRating = 0.1f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_rAggressionRating = 0.6f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[0].m_eBehaviourType = AStack_360.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[0].m_eBehaviourDirection = AStack_360.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[0].m_eBehaviourStrength = AStack_360.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[0].m_eBehaviourDuration = AStack_360.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_360.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[0].m_eBehaviourEnd = AStack_360.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 4;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[1].m_eBehaviourType = AStack_340.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[1].m_eBehaviourDirection = AStack_340.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[1].m_eBehaviourStrength = AStack_340.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[1].m_eBehaviourDuration = AStack_340.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_340.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[1].m_eBehaviourEnd = AStack_340.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[2].m_eBehaviourType = AStack_320.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[2].m_eBehaviourDirection = AStack_320.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[2].m_eBehaviourStrength = AStack_320.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[2].m_eBehaviourDuration = AStack_320.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_320.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[3].m_BehaviourArray[2].m_eBehaviourEnd = AStack_320.m_eBehaviourEnd;
		new ((void *)(pAStack_88)) AICopCarCoordinatorBehaviourClass(E_BTYPE_CUTUP, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_ABORT);
		new ((void *)(pAStack_7c)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		new ((void *)(pAStack_6c)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_ui8NumParticipants = 0x01;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_rRiskRating = 0.9f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_rObstructionRating = 0.2f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_rAggressionRating = 0.6f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[0].m_eBehaviourType = AStack_300.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[0].m_eBehaviourDirection = AStack_300.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[0].m_eBehaviourStrength = AStack_300.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[0].m_eBehaviourDuration = AStack_300.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_300.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[0].m_eBehaviourEnd = AStack_300.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 5;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[1].m_eBehaviourType = AStack_2e0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[1].m_eBehaviourDirection = AStack_2e0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[1].m_eBehaviourStrength = AStack_2e0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[1].m_eBehaviourDuration = AStack_2e0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_2e0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[1].m_eBehaviourEnd = AStack_2e0.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[2].m_eBehaviourType = AStack_2c0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[2].m_eBehaviourDirection = AStack_2c0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[2].m_eBehaviourStrength = AStack_2c0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[2].m_eBehaviourDuration = AStack_2c0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_2c0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[4].m_BehaviourArray[2].m_eBehaviourEnd = AStack_2c0.m_eBehaviourEnd;
		new ((void *)(pAStack_c0)) AICopCarCoordinatorBehaviourClass(E_BTYPE_HEADOFF, E_BDIR_NONE, E_BSTR_SOFT, E_BDUR_LONG, E_BREP_ONCE, E_BEND_HANDBRAKE);
		new ((void *)(pAStack_b4)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		new ((void *)(pAStack_a8)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_ui8NumParticipants = 0x01;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_rRiskRating = 1.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_rObstructionRating = 0.3f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_rAggressionRating = 0.4f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[0].m_eBehaviourType = AStack_2a0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[0].m_eBehaviourDirection = AStack_2a0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[0].m_eBehaviourStrength = AStack_2a0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[0].m_eBehaviourDuration = AStack_2a0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_2a0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[0].m_eBehaviourEnd = AStack_2a0.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 6;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[1].m_eBehaviourType = AStack_280.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[1].m_eBehaviourDirection = AStack_280.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[1].m_eBehaviourStrength = AStack_280.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[1].m_eBehaviourDuration = AStack_280.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_280.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[1].m_eBehaviourEnd = AStack_280.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[2].m_eBehaviourType = AStack_260.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[2].m_eBehaviourDirection = AStack_260.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[2].m_eBehaviourStrength = AStack_260.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[2].m_eBehaviourDuration = AStack_260.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_260.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[5].m_BehaviourArray[2].m_eBehaviourEnd = AStack_260.m_eBehaviourEnd;
		new ((void *)(pAStack_9c)) AICopCarCoordinatorBehaviourClass(E_BTYPE_CUTUP, E_BDIR_LEFT, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_SLOWDOWN);
		new ((void *)(pAStack_90)) AICopCarCoordinatorBehaviourClass(E_BTYPE_CUTUP, E_BDIR_RIGHT, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_SLOWDOWN);
		new ((void *)(pAStack_84)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_ui8NumParticipants = 0x02;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_rRiskRating = 1.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_rAggressionRating = 0.4f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_rObstructionRating = 0.4f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[0].m_eBehaviourType = AStack_240.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[0].m_eBehaviourDirection = AStack_240.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[0].m_eBehaviourStrength = AStack_240.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[0].m_eBehaviourDuration = AStack_240.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_240.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[0].m_eBehaviourEnd = AStack_240.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 7;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[1].m_eBehaviourType = AStack_220.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[1].m_eBehaviourDirection = AStack_220.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[1].m_eBehaviourStrength = AStack_220.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[1].m_eBehaviourDuration = AStack_220.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_220.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[1].m_eBehaviourEnd = AStack_220.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[2].m_eBehaviourType = AStack_200.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[2].m_eBehaviourDirection = AStack_200.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[2].m_eBehaviourStrength = AStack_200.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[2].m_eBehaviourDuration = AStack_200.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_200.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[6].m_BehaviourArray[2].m_eBehaviourEnd = AStack_200.m_eBehaviourEnd;
		new ((void *)(pAStack_78)) AICopCarCoordinatorBehaviourClass(E_BTYPE_HEADOFF, E_BDIR_LEFT, E_BSTR_SOFT, E_BDUR_LONG, E_BREP_ONCE, E_BEND_HANDBRAKE);
		new ((void *)(pAStack_68)) AICopCarCoordinatorBehaviourClass(E_BTYPE_HEADOFF, E_BDIR_RIGHT, E_BSTR_SOFT, E_BDUR_LONG, E_BREP_ONCE, E_BEND_HANDBRAKE);
		new ((void *)(pAStack_bc)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_ui8NumParticipants = 0x02;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_rRiskRating = 1.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_rObstructionRating = 0.6f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_rAggressionRating = 0.3f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[0].m_eBehaviourType = AStack_1e0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[0].m_eBehaviourDirection = AStack_1e0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[0].m_eBehaviourStrength = AStack_1e0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[0].m_eBehaviourDuration = AStack_1e0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_1e0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[0].m_eBehaviourEnd = AStack_1e0.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 8;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[1].m_eBehaviourType = AStack_1c0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[1].m_eBehaviourDirection = AStack_1c0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[1].m_eBehaviourStrength = AStack_1c0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[1].m_eBehaviourDuration = AStack_1c0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_1c0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[1].m_eBehaviourEnd = AStack_1c0.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[2].m_eBehaviourType = AStack_1a0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[2].m_eBehaviourDirection = AStack_1a0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[2].m_eBehaviourStrength = AStack_1a0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[2].m_eBehaviourDuration = AStack_1a0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_1a0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[7].m_BehaviourArray[2].m_eBehaviourEnd = AStack_1a0.m_eBehaviourEnd;
		new ((void *)(pAStack_b0)) AICopCarCoordinatorBehaviourClass(E_BTYPE_HEADOFF, E_BDIR_NONE, E_BSTR_SOFT, E_BDUR_LONG, E_BREP_ONCE, E_BEND_HANDBRAKE);
		new ((void *)(pAStack_a4)) AICopCarCoordinatorBehaviourClass(E_BTYPE_RAM, E_BDIR_MIDDLE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_STAYWITH);
		new ((void *)(pAStack_98)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_ui8NumParticipants = 0x02;
		iVar1 = 2;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_rRiskRating = 1.0f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_rObstructionRating = 0.6f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_rAggressionRating = 0.3f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[0].m_eBehaviourType = AStack_180.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[0].m_eBehaviourDirection = AStack_180.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[0].m_eBehaviourStrength = AStack_180.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[0].m_eBehaviourDuration = AStack_180.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_180.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[0].m_eBehaviourEnd = AStack_180.m_eBehaviourEnd;
		pAVar2 = _48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray + 9;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[1].m_eBehaviourType = AStack_160.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[1].m_eBehaviourDirection = AStack_160.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[1].m_eBehaviourStrength = AStack_160.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[1].m_eBehaviourDuration = AStack_160.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_160.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[1].m_eBehaviourEnd = AStack_160.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[2].m_eBehaviourType = AStack_140.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[2].m_eBehaviourDirection = AStack_140.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[2].m_eBehaviourStrength = AStack_140.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[2].m_eBehaviourDuration = AStack_140.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_140.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[8].m_BehaviourArray[2].m_eBehaviourEnd = AStack_140.m_eBehaviourEnd;
		new ((void *)(pAStack_8c)) AICopCarCoordinatorBehaviourClass(E_BTYPE_CUTUP, E_BDIR_LEFT, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_ABORT);
		new ((void *)(pAStack_80)) AICopCarCoordinatorBehaviourClass(E_BTYPE_FISHTAIL, E_BDIR_RIGHT, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_ABORT);
		new ((void *)(pAStack_70)) AICopCarCoordinatorBehaviourClass(E_BTYPE_NONE, E_BDIR_NONE, E_BSTR_NONE, E_BDUR_NONE, E_BREP_NONE, E_BEND_NONE);
		do {
		iVar1 = iVar1 + -1;
		new ((void *)(pAVar2->m_BehaviourArray)) AICopCarCoordinatorBehaviourClass();
		pAVar2 = (AICopCarCoordinatorBehaviourStrategyClass *)(pAVar2->m_BehaviourArray + 1);
		} while (iVar1 != -1);
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_rAggressionRating = 0.5f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_ui8NumParticipants = 0x02;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_rRiskRating = 0.6f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_rObstructionRating = 0.5f;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[0].m_eBehaviourType = AStack_120.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[0].m_eBehaviourDirection = AStack_120.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[0].m_eBehaviourStrength = AStack_120.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[0].m_eBehaviourDuration = AStack_120.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[0].m_eBehaviourRepetition = AStack_120.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[0].m_eBehaviourEnd = AStack_120.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[1].m_eBehaviourType = AStack_100.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[1].m_eBehaviourDirection = AStack_100.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[1].m_eBehaviourStrength = AStack_100.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[1].m_eBehaviourDuration = AStack_100.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[1].m_eBehaviourRepetition = AStack_100.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[1].m_eBehaviourEnd = AStack_100.m_eBehaviourEnd;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[2].m_eBehaviourType = AStack_e0.m_eBehaviourType;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[2].m_eBehaviourDirection = AStack_e0.m_eBehaviourDirection;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[2].m_eBehaviourStrength = AStack_e0.m_eBehaviourStrength;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[2].m_eBehaviourDuration = AStack_e0.m_eBehaviourDuration;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[2].m_eBehaviourRepetition = AStack_e0.m_eBehaviourRepetition;
		_48AICopCarCoordinatorBehaviourStrategyLibraryClass_AICopCarCoordinatorBehaviourStrategyLibraryArray[9].m_BehaviourArray[2].m_eBehaviourEnd = AStack_e0.m_eBehaviourEnd;
	}
}


// 0x123ec8 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorBehaviours_AICopCarCoordinatorBehaviourStrategyLibrary_AICopCarCoordinatorBehaviourStrategyLibrary.cppaHaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorBehaviours_AICopCarCoordinatorBehaviourStrategyLibrary_AICopCarCoordinatorBehaviourStrategyLibrary_cppaHaaaa() {
                    /* end of inlined section */
  si_0x123058(1, 0xffff);
  return;
}

// 0x1241d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1241d0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[0]) AICopCarCoordinatorSatelliteClass(E_SATLVL_BEHIND, E_SATOFF_LEFT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[1]) AICopCarCoordinatorSatelliteClass(E_SATLVL_BEHIND, E_SATOFF_WITH);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[2]) AICopCarCoordinatorSatelliteClass(E_SATLVL_BEHIND, E_SATOFF_RIGHT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[3]) AICopCarCoordinatorSatelliteClass(E_SATLVL_BEHIND_OVERLAP, E_SATOFF_LEFT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[4]) AICopCarCoordinatorSatelliteClass(E_SATLVL_BEHIND_OVERLAP, E_SATOFF_WITH);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[5]) AICopCarCoordinatorSatelliteClass(E_SATLVL_BEHIND_OVERLAP, E_SATOFF_RIGHT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[6]) AICopCarCoordinatorSatelliteClass(E_SATLVL_WITH, E_SATOFF_LEFT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[7]) AICopCarCoordinatorSatelliteClass(E_SATLVL_WITH, E_SATOFF_WITH);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[8]) AICopCarCoordinatorSatelliteClass(E_SATLVL_WITH, E_SATOFF_RIGHT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[9]) AICopCarCoordinatorSatelliteClass(E_SATLVL_AHEAD_OVERLAP, E_SATOFF_LEFT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[10]) AICopCarCoordinatorSatelliteClass(E_SATLVL_AHEAD_OVERLAP, E_SATOFF_WITH);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[0xb]) AICopCarCoordinatorSatelliteClass(E_SATLVL_AHEAD_OVERLAP, E_SATOFF_RIGHT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[0xc]) AICopCarCoordinatorSatelliteClass(E_SATLVL_AHEAD, E_SATOFF_LEFT);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[0xd]) AICopCarCoordinatorSatelliteClass(E_SATLVL_AHEAD, E_SATOFF_WITH);
		new ((void *)&_40AICopCarCoordinatorSatelliteLibraryClass_AICopCarCoordinatorSatelliteLibraryArray[0xe]) AICopCarCoordinatorSatelliteClass(E_SATLVL_AHEAD, E_SATOFF_RIGHT);
	}
}


// 0x124308 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorSatellites_AICopCarCoordinatorSatelliteLibrary_AICopCarCoordinatorSatelliteLibrary.cppxKaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinatorSatellites_AICopCarCoordinatorSatelliteLibrary_AICopCarCoordinatorSatelliteLibrary_cppxKaaaa() {
                    /* end of inlined section */
  si_0x1241d0(1, 0xffff);
  return;
}

// 0x126618 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x126618(int __initialize_p, int __priority) {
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


// 0x126ab0 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchMacroPathFinder_AISearchMacroPathFinder.cpppGaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AISearchMacroPathFinder_AISearchMacroPathFinder_cpppGaaaa() {
                    /* end of inlined section */
  si_0x126618(1, 0xffff);
  return;
}

// 0x129e88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x129e88(int __initialize_p, int __priority) {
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


// 0x12a270 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchPathFinderCellMap_AISearchPathFinderCellMap.cpprDaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AISearchPathFinderCellMap_AISearchPathFinderCellMap_cpprDaaaa() {
                    /* end of inlined section */
  si_0x129e88(1, 0xffff);
  return;
}

// 0x12bcd8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x12bcd8(int __initialize_p, int __priority) {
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


// 0x12bf68 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinder_AISearchRouteFinder.cppKQaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinder_AISearchRouteFinder_cppKQaaaa() {
                    /* end of inlined section */
  si_0x12bcd8(1, 0xffff);
  return;
}

// 0x12d948 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x12d948(int __initialize_p, int __priority) {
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


// 0x12dca8 _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinderRoadMap_AISearchRouteFinderRoadMap.cppXEaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinderRoadMap_AISearchRouteFinderRoadMap_cppXEaaaa() {
                    /* end of inlined section */
  si_0x12d948(1, 0xffff);
  return;
}

// 0x13c818 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x13c818(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_AIFelonySystemPatrolVehicleClass__AIFelonySystemPatrolVehicleClass__21___Create, EFactoryType_PatrolVehicle);
		hamster__cage_detail__RegisterCagedType(ECageType_PatrolVehicle, sizeof(AIFelonySystemPatrolVehicleClass), alignof(AIFelonySystemPatrolVehicleClass) > 4 ? alignof(AIFelonySystemPatrolVehicleClass) : 4); // PS2: 0x10, 4 (PS2 sizeof)
	}
}


// 0x13c8b0 _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolVehicle_AIFelonySystemPatrolVehicle.cppEEaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolVehicle_AIFelonySystemPatrolVehicle_cppEEaaaa() {
                    /* end of inlined section */
  si_0x13c818(1, 0xffff);
  return;
}

// 0x142a40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x142a40(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// (empty element-constructor loop in the PS2 code: trivial constructors)
	}
}


// 0x142a88 _GLOBAL_$I$z__Projects_Driver4_Ai_Ping_AIPing.cpphIaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Ping_AIPing_cpphIaaaa() {
                    /* end of inlined section */
  si_0x142a40(1, 0xffff);
  return;
}

// 0x15a628 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15a628(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AITrafficlightSingletonClass__AITrafficlightSingletonClass___Create, ESingletonType_Trafficlight_Singleton);
	}
}


// 0x15a6f0 _GLOBAL_$I$z__Projects_Driver4_Ai_Trafficlight_AITrafficlightSingleton.cpp9Kaaaa
void _GLOBAL__I_z__Projects_Driver4_Ai_Trafficlight_AITrafficlightSingleton_cpp9Kaaaa() {
                    /* end of inlined section */
  si_0x15a628(1, 0xffff);
  return;
}

// 0x15f330 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x15f330(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CDriveTypeLookup__IDriveTypeLookup___Create, ESingletonType_DriveTypeLookup);
	}
}


// 0x15f360 _GLOBAL_$I$z__Projects_Driver4_Data_Vehicles_DriveTypes.cpp0Faaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Vehicles_DriveTypes_cpp0Faaaa() {
                    /* end of inlined section */
  si_0x15f330(1, 0xffff);
  return;
}

// 0x1634b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1634b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AttractorRegionDataModule__AttractorRegionDataModule___Create, EFactoryType_AttractorRegionDataModule);
	}
}


// 0x1636b8 _GLOBAL_$I$Find__H3Ui2ZQ29attractor14const_iteratorZQ29attractor18AccessorObjectBase_Q26kdtree4implX11X11RCQ36kdtree4implt6Search1UiY01RX21_vz__Projects_Driver4_Data_Attractor_AttractorRegionDataModule.cppJMaaaa
void _GLOBAL__I_Find__H3Ui2ZQ29attractor14const_iteratorZQ29attractor18AccessorObjectBase_Q26kdtree4implX11X11RCQ36kdtree4implt6Search1UiY01RX21_vz__Projects_Driver4_Data_Attractor_AttractorRegionDataModule_cppJMaaaa() {
                    /* end of inlined section */
  si_0x1634b8(1, 0xffff);
  return;
}

// 0x1636d8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1636d8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AttractorSuperRegionDataModule__AttractorSuperRegionDataModule___Create, EFactoryType_AttractorSuperRegionDataModule);
	}
}


// 0x163868 _GLOBAL_$I$__lower_bound__H3ZPQ29attractor14ModelAttractorZ18PI_MATERIAL_HANDLEZi_X01X01RCX11PX21_X01z__Projects_Driver4_Data_Attractor_AttractorSuperRegionDataModule.cppDyaaaa
void _GLOBAL__I___lower_bound__H3ZPQ29attractor14ModelAttractorZ18PI_MATERIAL_HANDLEZi_X01X01RCX11PX21_X01z__Projects_Driver4_Data_Attractor_AttractorSuperRegionDataModule_cppDyaaaa() {
                    /* end of inlined section */
  si_0x1636d8(1, 0xffff);
  return;
}

// 0x164128 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x164128(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSpooledVehicleSoundModule__IChunkDataModule___Create, EFactoryType_SpooledVehicleSoundModule);
	}
}


// 0x164298 _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModule.cppGwaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModule_cppGwaaaa() {
                    /* end of inlined section */
  si_0x164128(1, 0xffff);
  return;
}

// 0x164468 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x164468(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSpoolableAudioDataCoordinator__IChunkDataCoordinator___Create, ESingletonType_SpoolableAudioDataCoordinator);
	}
}


// 0x164508 _GLOBAL_$I$z__Projects_Driver4_Data_Sound_SpoolableAudioDataCoordinator.cppsCaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Sound_SpoolableAudioDataCoordinator_cppsCaaaa() {
                    /* end of inlined section */
  si_0x164468(1, 0xffff);
  return;
}

// 0x165360 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x1659f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1659f0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSpoolableTextDataCoordinator__IChunkDataCoordinator___Create, ESingletonType_SpoolableTextDataCoordinator);
	}
}


// 0x165a70 _GLOBAL_$I$z__Projects_Driver4_Data_Text_SpoolableTextDataCoordinator.cppCNaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Text_SpoolableTextDataCoordinator_cppCNaaaa() {
                    /* end of inlined section */
  si_0x1659f0(1, 0xffff);
  return;
}

// 0x165d48 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x1660c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Policies/StaticConversion.h, next to its _GLOBAL_$I$ caller)


// 0x166258 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x166258(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSpoolableSubtitleDataCoordinator__IChunkDataCoordinator___Create, ESingletonType_SpoolableSubtitleDataCoordinator);
	}
}


// 0x1662d8 _GLOBAL_$I$z__Projects_Driver4_Data_Subtitles_SpoolableSubtitleDataCoordinator.cppOuaaaa
void _GLOBAL__I_z__Projects_Driver4_Data_Subtitles_SpoolableSubtitleDataCoordinator_cppOuaaaa() {
                    /* end of inlined section */
  si_0x166258(1, 0xffff);
  return;
}

// 0x167888 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x167888(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGenericStringManager__CGenericStringManager___Create, ESingletonType_GenericStringManager);
	}
}


// 0x167a48 _GLOBAL_$I$z__Projects_Driver4_Frontend_CGenericStringManager.cppJMaaaa
void _GLOBAL__I_z__Projects_Driver4_Frontend_CGenericStringManager_cppJMaaaa() {
                    /* end of inlined section */
  si_0x167888(1, 0xffff);
  return;
}

// 0x16fb10 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x16fb10(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_GameStalled__IState___Create, EStateType_GameStalled);
	}
}


// 0x16fba8 _GLOBAL_$I$z__Projects_Driver4_GameState_CState_GameStalled.cpp8Oaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_CState_GameStalled_cpp8Oaaaa() {
                    /* end of inlined section */
  si_0x16fb10(1, 0xffff);
  return;
}

// 0x170398 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x17eff8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x17eff8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CInputMap_Pause__IDefineInputMap__27___Create, EFactoryType_InputMap_Pause);
		hamster__cage_detail__RegisterCagedType(ECageType_InputMaps, sizeof(CInputMap_Pause), alignof(CInputMap_Pause) > 4 ? alignof(CInputMap_Pause) : 4); // PS2: 4, 4 (PS2 sizeof)
	}
}


// 0x17f098 _GLOBAL_$I$z__Projects_Driver4_GameState_Ps2_CInputMap_Pause_PS2.cppOOaaaa
void _GLOBAL__I_z__Projects_Driver4_GameState_Ps2_CInputMap_Pause_PS2_cppOOaaaa() {
                    /* end of inlined section */
  si_0x17eff8(1, 0xffff);
  return;
}

// 0x182500 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x182500(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCountdownClock__CCountdownClock___Create, ESingletonType_CountdownClock);
	}
}


// 0x1827b0 _GLOBAL_$I$z__Projects_Driver4_Life_CountDownClock.cppCGaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_CountDownClock_cppCGaaaa() {
                    /* end of inlined section */
  si_0x182500(1, 0xffff);
  return;
}

// 0x184190 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x184190(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CExtraCreationDataManager__CExtraCreationDataManager___Create, ESingletonType_ExtraCreationDataManager);
	}
}


// 0x1841c0 _GLOBAL_$I$z__Projects_Driver4_Life_ExtraCreationDataManager.cppywaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_ExtraCreationDataManager_cppywaaaa() {
                    /* end of inlined section */
  si_0x184190(1, 0xffff);
  return;
}

// 0x1855e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1855e8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeEventCreationData__ILifeEventCreationData_Initialise___Create, EFactoryType_LifeEventCreationData);
	}
}


// 0x185628 _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventCreationData.cpp5Vaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeEventCreationData_cpp5Vaaaa() {
                    /* end of inlined section */
  si_0x1855e8(1, 0xffff);
  return;
}

// 0x18d498 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18d498(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSystemRandom__CLifeSystemRandom___Create, ESingletonType_LifeSystemRandom);
	}
}


// 0x18d4f8 _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemRandom.cppQEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeSystemRandom_cppQEaaaa() {
                    /* end of inlined section */
  si_0x18d498(1, 0xffff);
  return;
}

// 0x18d518 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x18d518(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSystemSpoolCentre__CLifeSystemSpoolCentre___Create, ESingletonType_LifeSystemSpoolCentre);
	}
}


// 0x18d7b0 _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemSpoolCentre.cppBLaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_LifeSystemSpoolCentre_cppBLaaaa() {
                    /* end of inlined section */
  si_0x18d518(1, 0xffff);
  return;
}

// 0x1a51a8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a51a8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CNetworkDataCollection__CNetworkDataCollection___Create, EFactoryType_NetworkDataCollection);
	}
}


// 0x1a5230 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NetworkDataCollection.cppCIaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_NetworkDataCollection_cppCIaaaa() {
                    /* end of inlined section */
  si_0x1a51a8(1, 0xffff);
  return;
}

// 0x1a5250 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
// (ported in other/SDK/fuz/fuz/container/memory_op.hpp, next to its _GLOBAL_$I$ caller)


// 0x1a6708 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a6708(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CScriptCounterCollection__CScriptCounterCollection___Create, EFactoryType_ScriptCounterCollection);
	}
}


// 0x1a6780 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ScriptCounterCollection.cppSDaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_ScriptCounterCollection_cppSDaaaa() {
                    /* end of inlined section */
  si_0x1a6708(1, 0xffff);
  return;
}

// 0x1a6880 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a6880(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLifeSpooledSoundBankTable__CLifeSpooledSoundBankTable___Create, EFactoryType_LifeSpooledSoundBankTable);
	}
}


// 0x1a6a18 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_SpooledSoundBankTable.cpp0Gaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_SpooledSoundBankTable_cpp0Gaaaa() {
                    /* end of inlined section */
  si_0x1a6880(1, 0xffff);
  return;
}

// 0x1a6a40 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a6a40(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CStringCollection__CStringCollection___Create, EFactoryType_LifeStringCollection);
	}
}


// 0x1a6b58 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_StringCollection.cppWBaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_StringCollection_cppWBaaaa() {
                    /* end of inlined section */
  si_0x1a6a40(1, 0xffff);
  return;
}

// 0x1a73a0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a73a0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CWireCollectionManager__CWireCollectionManager___Create, EFactoryType_LifeWireCollectionManager);
	}
}


// 0x1a7418 _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_WireCollectionManager.cpp7Paaaa
void _GLOBAL__I_z__Projects_Driver4_Life_FrameWork_WireCollectionManager_cpp7Paaaa() {
                    /* end of inlined section */
  si_0x1a73a0(1, 0xffff);
  return;
}

// 0x1a8d38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1a8d38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CStatusControlNode__ILifeNode__38___Create, EFactoryType_StatusControlNode);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CStatusControlNode), alignof(CStatusControlNode) > 8 ? alignof(CStatusControlNode) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1a8e50 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_StatusControl.cppsGaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_StatusControl_cppsGaaaa() {
                    /* end of inlined section */
  si_0x1a8d38(1, 0xffff);
  return;
}

// 0x1b2158 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b2158(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_Accumulator__ILifeNode__38___Create, EFactoryType_LifeNode_Accumulator);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_Accumulator), alignof(CLifeNode_Accumulator) > 8 ? alignof(CLifeNode_Accumulator) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b2368 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Accumulator.cppqHaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Accumulator_cppqHaaaa() {
                    /* end of inlined section */
  si_0x1b2158(1, 0xffff);
  return;
}

// 0x1b3250 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3250(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_LogicStart__ILifeNode__38___Create, EFactoryType_LifeNode_LogicStart);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_LogicStart), alignof(CLifeNode_LogicStart) > 8 ? alignof(CLifeNode_LogicStart) : 8); // PS2: 0x20, 8 (PS2 sizeof)
	}
}


// 0x1b3360 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_LogicStart.cppeOaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_LogicStart_cppeOaaaa() {
                    /* end of inlined section */
  si_0x1b3250(1, 0xffff);
  return;
}

// 0x1b3380 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3380(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_LogicStop__ILifeNode__38___Create, EFactoryType_LifeNode_LogicStop);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_LogicStop), alignof(CLifeNode_LogicStop) > 8 ? alignof(CLifeNode_LogicStop) : 8); // PS2: 0x20, 8 (PS2 sizeof)
	}
}


// 0x1b3418 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_LogicStop.cppuEaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_LogicStop_cppuEaaaa() {
                    /* end of inlined section */
  si_0x1b3380(1, 0xffff);
  return;
}

// 0x1b3438 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3438(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_MissionComplete__ILifeNode__38___Create, EFactoryType_LifeNode_MissionComplete);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_MissionComplete), alignof(CLifeNode_MissionComplete) > 8 ? alignof(CLifeNode_MissionComplete) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1b35b0 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionComplete.cppaNaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionComplete_cppaNaaaa() {
                    /* end of inlined section */
  si_0x1b3438(1, 0xffff);
  return;
}

// 0x1b3e68 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b3e68(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_MissionStart__ILifeNode__38___Create, EFactoryType_LifeNode_MissionStart);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_MissionStart), alignof(CLifeNode_MissionStart) > 8 ? alignof(CLifeNode_MissionStart) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1b3fd0 _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionStart.cppuFaaaa
void _GLOBAL__I_DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionStart_cppuFaaaa() {
                    /* end of inlined section */
  si_0x1b3e68(1, 0xffff);
  return;
}

// 0x1b8a78 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b8a78(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAIWander__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleAIWander);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleAIWander), alignof(CLifeNode_VehicleAIWander) > 8 ? alignof(CLifeNode_VehicleAIWander) : 8); // PS2: 0x40, 8 (PS2 sizeof)
	}
}


// 0x1b8c48 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Wander_LifeNode_VehicleAIWander.cppPGaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Wander_LifeNode_VehicleAIWander_cppPGaaaa() {
                    /* end of inlined section */
  si_0x1b8a78(1, 0xffff);
  return;
}

// 0x1b8d38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b8d38(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAIAvoid__ILifeNode__38___Create, EFactoryType_LifeNode_VehicleAIAvoid);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_VehicleAIAvoid), alignof(CLifeNode_VehicleAIAvoid) > 8 ? alignof(CLifeNode_VehicleAIAvoid) : 8); // PS2: 0x48, 8 (PS2 sizeof)
	}
}


// 0x1b8fc0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Avoid_LifeNode_VehicleAIAvoid.cppyxaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Avoid_LifeNode_VehicleAIAvoid_cppyxaaaa() {
                    /* end of inlined section */
  si_0x1b8d38(1, 0xffff);
  return;
}

// 0x1b9a18 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1b9a18(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_VehicleAiConvoy__ILifeNode__39___Create, EFactoryType_LifeNode_VehicleAIConvoy);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_VehicleAiConvoy), alignof(CLifeNode_VehicleAiConvoy) > 8 ? alignof(CLifeNode_VehicleAiConvoy) : 8); // PS2: 0x80, 8 (PS2 sizeof)
	}
}


// 0x1b9cf0 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Convoy_LifeNode_VehicleAiConvoy.cppJFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Convoy_LifeNode_VehicleAiConvoy_cppJFaaaa() {
                    /* end of inlined section */
  si_0x1b9a18(1, 0xffff);
  return;
}

// 0x1c0640 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c0640(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_MotionBlur__ILifeNode__38___Create, EFactoryType_LifeNode_MotionBlur);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_MotionBlur), alignof(CLifeNode_MotionBlur) > 8 ? alignof(CLifeNode_MotionBlur) : 8); // PS2: 0x30, 8 (PS2 sizeof)
	}
}


// 0x1c0860 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_MotionBlur_LifeNode_MotionBlur.cppqnaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_MotionBlur_LifeNode_MotionBlur_cppqnaaaa() {
                    /* end of inlined section */
  si_0x1c0640(1, 0xffff);
  return;
}

// 0x1c1558 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c1558(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_AmbientMusic__ILifeNode__38___Create, EFactoryType_LifeNode_AmbientMusic);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_AmbientMusic), alignof(CLifeNode_AmbientMusic) > 8 ? alignof(CLifeNode_AmbientMusic) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1c1620 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_AmbientMusic_LifeNode_AmbientMusic.cppmBaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_AmbientMusic_LifeNode_AmbientMusic_cppmBaaaa() {
                    /* end of inlined section */
  si_0x1c1558(1, 0xffff);
  return;
}

// 0x1c44c8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c44c8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_ScreenFade__ILifeNode__38___Create, EFactoryType_LifeNode_ScreenFade);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_ScreenFade), alignof(CLifeNode_ScreenFade) > 0x10 ? alignof(CLifeNode_ScreenFade) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x1c45c8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_ScreenFade_LifeNode_ScreenFade.cppJFaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Progression_ScreenFade_LifeNode_ScreenFade_cppJFaaaa() {
                    /* end of inlined section */
  si_0x1c44c8(1, 0xffff);
  return;
}

// 0x1c9310 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1c9310(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CivilianTrafficControl__ILifeNode__39___Create, EFactoryType_LifeNode_CivilianTrafficControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_CivilianTrafficControl), alignof(CLifeNode_CivilianTrafficControl) > 8 ? alignof(CLifeNode_CivilianTrafficControl) : 8); // PS2: 0x70, 8 (PS2 sizeof)
	}
}


// 0x1c9458 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianTraffic_LifeNode_CivilianTrafficControl.cppCEaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_CivilianTraffic_LifeNode_CivilianTrafficControl_cppCEaaaa() {
                    /* end of inlined section */
  si_0x1c9310(1, 0xffff);
  return;
}

// 0x1ca208 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ca208(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PedestrianDensity__ILifeNode__39___Create, EFactoryType_LifeNode_PedestrianDensity);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Medium, sizeof(CLifeNode_PedestrianDensity), alignof(CLifeNode_PedestrianDensity) > 8 ? alignof(CLifeNode_PedestrianDensity) : 8); // PS2: 0x68, 8 (PS2 sizeof)
	}
}


// 0x1ca410 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_PedestrianDensity_LifeNode_PedestrianDensity.cppUvaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_PedestrianDensity_LifeNode_PedestrianDensity_cppUvaaaa() {
                    /* end of inlined section */
  si_0x1ca208(1, 0xffff);
  return;
}

// 0x1ca430 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1ca430(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_PedestrianDensityOverride__ILifeNode__38___Create, EFactoryType_LifeNode_PedestrianDensityOverride);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_PedestrianDensityOverride), alignof(CLifeNode_PedestrianDensityOverride) > 8 ? alignof(CLifeNode_PedestrianDensityOverride) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1ca620 _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Life_Nodes_Environment_PedestrianDensity_Override_LifeNode_PedestrianDensityOverride.cppoGaaaa
void _GLOBAL__I_allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Life_Nodes_Environment_PedestrianDensity_Override_LifeNode_PedestrianDensityOverride_cppoGaaaa() {
                    /* end of inlined section */
  si_0x1ca430(1, 0xffff);
  return;
}

// 0x1cb710 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1cb710(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_CopDifficultyControl__ILifeNode__38___Create, EFactoryType_LifeNode_CopDifficultyControl);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_CopDifficultyControl), alignof(CLifeNode_CopDifficultyControl) > 8 ? alignof(CLifeNode_CopDifficultyControl) : 8); // PS2: 0x28, 8 (PS2 sizeof)
	}
}


// 0x1cb790 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CopDifficultyControl_LifeNode_CopDifficultyControl.cppQMaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_Environment_CopDifficultyControl_LifeNode_CopDifficultyControl_cppQMaaaa() {
                    /* end of inlined section */
  si_0x1cb710(1, 0xffff);
  return;
}

// 0x1d8470 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d8470(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CLoadState__IState___Create, EStateType_Loading);
	}
}


// 0x1d8548 _GLOBAL_$I$z__Projects_Driver4_MainState_CLoadState.cpptIaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CLoadState_cpptIaaaa() {
                    /* end of inlined section */
  si_0x1d8470(1, 0xffff);
  return;
}

// 0x1d8f58 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d8f58(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_Controller__IState___Create, EStateType_Controller);
	}
}


// 0x1d8fe8 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Controller.cpp9zaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_Controller_cpp9zaaaa() {
                    /* end of inlined section */
  si_0x1d8f58(1, 0xffff);
  return;
}

// 0x1d9b48 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1d9b48(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_FrontendLoader__IState___Create, EStateType_FrontendLoader);
	}
}


// 0x1d9bb8 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_FrontendLoader.cpp5zaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_FrontendLoader_cpp5zaaaa() {
                    /* end of inlined section */
  si_0x1d9b48(1, 0xffff);
  return;
}

// 0x1da290 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1da290(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CState_LoadEssentials__IState___Create, EStateType_LoadEssentials);
	}
}


// 0x1da308 _GLOBAL_$I$z__Projects_Driver4_MainState_CState_LoadEssentials.cppSHaaaa
void _GLOBAL__I_z__Projects_Driver4_MainState_CState_LoadEssentials_cppSHaaaa() {
                    /* end of inlined section */
  si_0x1da290(1, 0xffff);
  return;
}

// 0x1dbe20 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1dbe20(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CMemoryCardIconPS2__CMemoryCardIconPS2___Create, ESingletonType_MemoryCardIconPS2);
	}
}


// 0x1dbe70 _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CMemoryCardIconPS2.cpp6Jaaaa
void _GLOBAL__I_z__Projects_Driver4_MemoryCard_Ps2_CMemoryCardIconPS2_cpp6Jaaaa() {
                    /* end of inlined section */
  si_0x1dbe20(1, 0xffff);
  return;
}

// 0x1e2228 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1e2228(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameMenuLink__IGameMenuLink___Create, ESingletonType_GameMenuLink);
	}
}


// 0x1e2430 _GLOBAL_$I$z__Projects_Driver4_Menu_GameMenuLink.cpp4Daaaa
void _GLOBAL__I_z__Projects_Driver4_Menu_GameMenuLink_cpp4Daaaa() {
                    /* end of inlined section */
  si_0x1e2228(1, 0xffff);
  return;
}

// 0x1eea00 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1eea00(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		AP_F4(_12CNetworkItem_m_SpawnOrigin.m_Vector)[0] = 0.0f;
		AP_F4(_12CNetworkItem_m_SpawnOrigin.m_Vector)[1] = 0.0f;
		AP_F4(_12CNetworkItem_m_SpawnOrigin.m_Vector)[2] = 0.0f;
		AP_F4(_12CNetworkItem_m_SpawnOrigin.m_Vector)[3] = 0.0f;
	}
}


// 0x1eea70 _GLOBAL_$I$z__Projects_Driver4_Network_D4Network.cppQxaaaa
void _GLOBAL__I_z__Projects_Driver4_Network_D4Network_cppQxaaaa() {
                    /* end of inlined section */
  si_0x1eea00(1, 0xffff);
  return;
}

// 0x1eea98 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1eea98(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// (empty element-constructor loop in the PS2 code: trivial constructors)
	}
}


// 0x1eeae8 _GLOBAL_$I$z__Projects_Driver4_Network_GameObjects_NetworkVariable.cppWLaaaa
void _GLOBAL__I_z__Projects_Driver4_Network_GameObjects_NetworkVariable_cppWLaaaa() {
                    /* end of inlined section */
  si_0x1eea98(1, 0xffff);
  return;
}

// 0x1fb6b8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1fb6b8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&g_ActionMaps.m_fileParser) CTextFileParser();
		_10ActionMaps_m_actionNames[0] = (char *)"EInputAction_Pause" + 13;
		_10ActionMaps_m_actionNames[1] = (char *)"EInputAction_NoController" + 13;
		_10ActionMaps_m_actionNames[3] = (char *)"Camera_LookForwardBack";
		_10ActionMaps_m_actionNames[4] = (char *)"Frontend_Begin";
		_10ActionMaps_m_actionNames[2] = (char *)"Camera_LookLeftRight";
		_10ActionMaps_m_actionNames[6] = (char *)"Menu_Down";
		_10ActionMaps_m_actionNames[7] = (char *)"Menu_Left";
		_10ActionMaps_m_actionNames[5] = (char *)"Menu_Up";
		_10ActionMaps_m_actionNames[9] = (char *)"Menu_Select";
		_10ActionMaps_m_actionNames[10] = (char *)"Menu_Cancel";
		_10ActionMaps_m_actionNames[8] = (char *)"Menu_Right";
		_10ActionMaps_m_actionNames[0xc] = (char *)"Menu_ExtraFirst";
		_10ActionMaps_m_actionNames[0xd] = (char *)"Menu_ExtraSecond";
		_10ActionMaps_m_actionNames[0xb] = (char *)"Menu_Start";
		_10ActionMaps_m_actionNames[0xf] = (char *)"Pause_MapZoomIn";
		_10ActionMaps_m_actionNames[0x10] = (char *)"Pause_MapZoomOut";
		_10ActionMaps_m_actionNames[0xe] = (char *)"Pause_MapOrientation";
		_10ActionMaps_m_actionNames[0x11] = (char *)"Pause_MapMoveLeft";
		_10ActionMaps_m_actionNames[0x13] = (char *)"Pause_MapMoveUp";
		_10ActionMaps_m_actionNames[0x12] = (char *)"Pause_MapMoveRight";
		_10ActionMaps_m_actionNames[0x14] = (char *)"Pause_MapMoveDown";
		_10ActionMaps_m_actionNames[0x16] = (char *)"EInputAction_Pause_MapRotateCCW" + 13;
		_10ActionMaps_m_actionNames[0x15] = (char *)"EInputAction_Pause_MapRotateCW" + 13;
		_10ActionMaps_m_actionNames[0x17] = (char *)"EInputAction_Pause_MapNextItem" + 13;
		_10ActionMaps_m_actionNames[0x19] = (char *)"EInputAction_Pause_MapShowLastItem" + 13;
		_10ActionMaps_m_actionNames[0x18] = (char *)"EInputAction_Pause_MapPrevItem" + 13;
		_10ActionMaps_m_actionNames[0x1a] = (char *)"EInputAction_Pause_MapDescribeInterest" + 13;
		_10ActionMaps_m_actionNames[0x1c] = (char *)"EInputAction_Pause_Character_Teleport" + 13;
		_10ActionMaps_m_actionNames[0x1b] = (char *)"EInputAction_Pause_MapMarker" + 13;
		_10ActionMaps_m_actionNames[0x1d] = (char *)"EInputAction_Movie_Skip" + 13;
		_10ActionMaps_m_actionNames[0x1f] = (char *)"EInputAction_Jukebox_PrevTrack" + 13;
		_10ActionMaps_m_actionNames[0x1e] = (char *)"EInputAction_Jukebox_NextTrack" + 13;
		_10ActionMaps_m_actionNames[0x20] = (char *)"EInputAction_Frontend_End" + 13;
		_10ActionMaps_m_actionNames[0x21] = (char *)"EInputAction_Simulation_Begin" + 13;
		_10ActionMaps_m_actionNames[0x22] = (char *)"EInputAction_ActionButton" + 13;
		_10ActionMaps_m_actionNames[0x24] = (char *)"EInputAction_Vehicle_Steer" + 13;
		_10ActionMaps_m_actionNames[0x23] = (char *)"EInputAction_SkipButton" + 13;
		_10ActionMaps_m_actionNames[0x26] = (char *)"EInputAction_Vehicle_Digital_Steer_Right" + 13;
		_10ActionMaps_m_actionNames[0x25] = (char *)"EInputAction_Vehicle_Digital_Steer_Left" + 13;
		_10ActionMaps_m_actionNames[0x27] = (char *)"EInputAction_Vehicle_Accelerate" + 13;
		_10ActionMaps_m_actionNames[0x29] = (char *)"EInputAction_Vehicle_BurnOut" + 13;
		_10ActionMaps_m_actionNames[0x28] = (char *)"EInputAction_Vehicle_Accelerate_Alt" + 13;
		_10ActionMaps_m_actionNames[0x2a] = (char *)"EInputAction_Vehicle_BurnOut_Alt" + 13;
		_10ActionMaps_m_actionNames[0x2c] = (char *)"EInputAction_Vehicle_Reverse" + 13;
		_10ActionMaps_m_actionNames[0x2b] = (char *)"EInputAction_Vehicle_HandBrake" + 13;
		_10ActionMaps_m_actionNames[0x2d] = (char *)"EInputAction_Vehicle_Reverse_Alt" + 13;
		_10ActionMaps_m_actionNames[0x2f] = (char *)"EInputAction_Vehicle_Nitro" + 13;
		_10ActionMaps_m_actionNames[0x2e] = (char *)"EInputAction_Vehicle_Horn" + 13;
		_10ActionMaps_m_actionNames[0x30] = (char *)"EInputAction_Vehicle_Action1" + 13;
		_10ActionMaps_m_actionNames[0x32] = (char *)"EInputAction_Vehicle_Digital_Lean_Forward" + 13;
		_10ActionMaps_m_actionNames[0x31] = (char *)"EInputAction_Vehicle_LeanFB" + 13;
		_10ActionMaps_m_actionNames[0x33] = (char *)"EInputAction_Vehicle_Digital_Lean_Back" + 13;
		_10ActionMaps_m_actionNames[0x35] = (char *)"EInputAction_Vehicle_Crane_LiftArm" + 13;
		_10ActionMaps_m_actionNames[0x34] = (char *)"EInputAction_Vehicle_Crane_RotateCab" + 13;
		_10ActionMaps_m_actionNames[0x36] = (char *)"EInputAction_Vehicle_Crane_ExtendArm" + 13;
		_10ActionMaps_m_actionNames[0x38] = (char *)"EInputAction_Vehicle_Crane_ActivateMagnet" + 13;
		_10ActionMaps_m_actionNames[0x37] = (char *)"EInputAction_Vehicle_Crane_ExtendMagnet" + 13;
		_10ActionMaps_m_actionNames[0x39] = (char *)"EInputAction_Vehicle_Tank_RotateTurret" + 13;
		_10ActionMaps_m_actionNames[0x3b] = (char *)"EInputAction_Vehicle_Tank_Fire" + 13;
		_10ActionMaps_m_actionNames[0x3a] = (char *)"EInputAction_Vehicle_Tank_LiftGun" + 13;
		_10ActionMaps_m_actionNames[0x3c] = (char *)"EInputAction_Vehicle_GetOut" + 13;
		_10ActionMaps_m_actionNames[0x3e] = (char *)"EInputAction_Vehicle_LockOn" + 13;
		_10ActionMaps_m_actionNames[0x3d] = (char *)"EInputAction_Vehicle_Shoot" + 13;
		_10ActionMaps_m_actionNames[0x3f] = (char *)"EInputAction_Vehicle_Reload" + 13;
		_10ActionMaps_m_actionNames[0x41] = (char *)"EInputAction_Vehicle_SwapPrevWeapon" + 13;
		_10ActionMaps_m_actionNames[0x40] = (char *)"EInputAction_Vehicle_SwapWeapon" + 13;
		_10ActionMaps_m_actionNames[0x42] = (char *)"EInputAction_Character_Walk_BackForward" + 13;
		_10ActionMaps_m_actionNames[0x43] = (char *)"EInputAction_Character_Turn_LeftRight" + 13;
		_10ActionMaps_m_actionNames[0x44] = (char *)"EInputAction_Character_Look_LeftRight" + 13;
		_10ActionMaps_m_actionNames[0x45] = (char *)"EInputAction_Character_Look_UpDown" + 13;
		_10ActionMaps_m_actionNames[0x46] = (char *)"EInputAction_Character_Draw_Holster_Gun" + 13;
		_10ActionMaps_m_actionNames[100] = (char *)"EInputAction_Camera_Rotate_LeftRight" + 13;
		_10ActionMaps_m_actionNames[0x47] = (char *)"EInputAction_Character_PreviousTarget" + 13;
		_10ActionMaps_m_actionNames[0x48] = (char *)"EInputAction_Character_NextTarget" + 13;
		_10ActionMaps_m_actionNames[0x49] = (char *)"EInputAction_Character_LockOn" + 13;
		_10ActionMaps_m_actionNames[0x4a] = (char *)"EInputAction_Character_Crouch" + 13;
		_10ActionMaps_m_actionNames[0x4b] = (char *)"EInputAction_Character_SwapWeapon" + 13;
		_10ActionMaps_m_actionNames[0x4c] = (char *)"EInputAction_Character_SwapPrevWeapon" + 13;
		_10ActionMaps_m_actionNames[0x4d] = (char *)"EInputAction_Character_Reload" + 13;
		_10ActionMaps_m_actionNames[0x4e] = (char *)"EInputAction_Character_FreeAim" + 13;
		_10ActionMaps_m_actionNames[0x4f] = (char *)"EInputAction_Character_ForceHolster" + 13;
		_10ActionMaps_m_actionNames[0x50] = (char *)"EInputAction_Character_CentreCamera" + 13;
		_10ActionMaps_m_actionNames[0x51] = (char *)"EInputAction_Character_AimUpDown" + 13;
		_10ActionMaps_m_actionNames[0x52] = (char *)"EInputAction_Character_GetIntoAVehicle" + 13;
		_10ActionMaps_m_actionNames[0x53] = (char *)"EInputAction_Character_Shoot" + 13;
		_10ActionMaps_m_actionNames[0x54] = (char *)"EInputAction_RestartMission" + 13;
		_10ActionMaps_m_actionNames[0x55] = (char *)"EInputAction_Simulation_End" + 13;
		_10ActionMaps_m_actionNames[0x56] = (char *)"EInputAction_Visuals_Begin" + 13;
		_10ActionMaps_m_actionNames[0x57] = (char *)"EInputAction_Camera_Change" + 13;
		_10ActionMaps_m_actionNames[0x58] = (char *)"EInputAction_Camera_Thrill_Pressure" + 13;
		_10ActionMaps_m_actionNames[0x59] = (char *)"EInputAction_Camera_Thrill_Toggle" + 13;
		_10ActionMaps_m_actionNames[0x5a] = (char *)"EInputAction_Camera_Thrill_Switch" + 13;
		_10ActionMaps_m_actionNames[0x5b] = (char *)"EInputAction_Camera_LookLeft" + 13;
		_10ActionMaps_m_actionNames[0x5c] = (char *)"EInputAction_Camera_LookRight" + 13;
		_10ActionMaps_m_actionNames[0x5d] = (char *)"EInputAction_Camera_LookForward" + 13;
		_10ActionMaps_m_actionNames[0x5e] = (char *)"EInputAction_Camera_LookBack" + 13;
		_10ActionMaps_m_actionNames[0x5f] = (char *)"EInputAction_Visuals_End" + 13;
		_10ActionMaps_m_actionNames[0x60] = (char *)"EInputAction_Camera_SecondSpeed" + 13;
		_10ActionMaps_m_actionNames[0x61] = (char *)"EInputAction_Camera_Move_BackForward" + 13;
		_10ActionMaps_m_actionNames[0x62] = (char *)"EInputAction_Camera_Move_LeftRight" + 13;
		_10ActionMaps_m_actionNames[99] = (char *)"EInputAction_Camera_Move_UpDown" + 13;
		_10ActionMaps_m_actionNames[0x65] = (char *)"EInputAction_Camera_Rotate_UpDown" + 13;
		_10ActionMaps_m_actionNames[0x67] = (char *)"EInputAction_PhysicsPrimitiveDebugRendering" + 13;
		_10ActionMaps_m_actionNames[0x66] = (char *)"EInputAction_Camera_Rotate_Z" + 13;
	}
}


// 0x1fbf58 _GLOBAL_$I$z__Projects_Driver4_Settings_ActionMaps.cppFiaaaa
void _GLOBAL__I_z__Projects_Driver4_Settings_ActionMaps_cppFiaaaa() {
                    /* end of inlined section */
  si_0x1fb6b8(1, 0xffff);
  return;
}

// 0x211b80 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x211b80(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		_12sfx_skidmark_g_instance.distanceFromCamera = 0.0f;
		_12sfx_skidmark_g_instance.hModel.handle_m = 0xcccccccc;
		AP_F4(_12sfx_skidmark_g_instance.colour.m_Vector)[0] = 1.0f;
		AP_F4(_12sfx_skidmark_g_instance.colour.m_Vector)[1] = 1.0f;
		AP_F4(_12sfx_skidmark_g_instance.colour.m_Vector)[2] = 1.0f;
		AP_F4(_12sfx_skidmark_g_instance.colour.m_Vector)[3] = 0.0f;
		_12sfx_skidmark_g_instance.roomMask = 1;
		_12sfx_skidmark_g_instance.whichSubstance = 0;
	}
}


// 0x211f90 _GLOBAL_$I$z__Projects_Driver4_Sfx_sfxSkidmarks.cppnEaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_sfxSkidmarks_cppnEaaaa() {
                    /* end of inlined section */
  si_0x211b80(1, 0xffff);
  return;
}

// 0x2165f0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2165f0(int __initialize_p, int __priority) {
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


// 0x2169a0 _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectEmitterInstance.cppTLaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectEmitterInstance_cppTLaaaa() {
                    /* end of inlined section */
  si_0x2165f0(1, 0xffff);
  return;
}

// 0x218090 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x218090(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		PARTICLE_FADE_IN_COMPLETION_POINT = PARTICLE_ATTRACTOR_SEARCH_DIST - PARTICLE_FADE_IN_OUT_DISTANCE;
		PARTICLE_FADE_OUT_START_POINT = PARTICLE_FADE_IN_COMPLETION_POINT;
	}
}


// 0x218488 _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectInstance.cpposaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectInstance_cpposaaaa() {
                    /* end of inlined section */
  si_0x218090(1, 0xffff);
  return;
}

// 0x219a90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x219a90(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CParticleEffectTest__CParticleEffectTest___Create, ESingletonType_ParticleEffectTest);
	}
}


// 0x219bc8 _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectTest.cppXEaaaa
void _GLOBAL__I_z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectTest_cppXEaaaa() {
                    /* end of inlined section */
  si_0x219a90(1, 0xffff);
  return;
}

// 0x21d4e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21d4e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCollisionSoundManager__CCollisionSoundManager___Create, ESingletonType_CollisionSoundManager);
	}
}


// 0x21d7f8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CollisionSoundManager.cpp3Qaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_CollisionSoundManager_cpp3Qaaaa() {
                    /* end of inlined section */
  si_0x21d4e0(1, 0xffff);
  return;
}

// 0x21d818 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21d818(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CCopSoundManager__CCopSoundManager___Create, ESingletonType_CopSoundManager);
	}
}


// 0x21dc48 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CopSoundManager.cpp6Oaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_CopSoundManager_cpp6Oaaaa() {
                    /* end of inlined section */
  si_0x21d818(1, 0xffff);
  return;
}

// 0x21fbb8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x21fbb8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CObjectSoundManager__CObjectSoundManager___Create, ESingletonType_ObjectSoundManager);
	}
}


// 0x21fcd8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_ObjectSoundManager.cpptnaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_ObjectSoundManager_cpptnaaaa() {
                    /* end of inlined section */
  si_0x21fbb8(1, 0xffff);
  return;
}

// 0x225248 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x225248(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CWheelSoundManager__CWheelSoundManager___Create, ESingletonType_WheelSoundManager);
	}
}


// 0x225350 _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_WheelSoundManager.cppEEaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Audio_WheelSoundManager_cppEEaaaa() {
                    /* end of inlined section */
  si_0x225248(1, 0xffff);
  return;
}

// 0x234940 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x234940(int __initialize_p, int __priority) {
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
		// (empty element-constructor loop in the PS2 code: trivial constructors)
	}
}


// 0x234a90 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterCollisionManager.cppSDaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_CCharacterCollisionManager_cppSDaaaa() {
                    /* end of inlined section */
  si_0x234940(1, 0xffff);
  return;
}

// 0x248f88 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x248f88(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		new ((void *)&_7CLookAt_s_cNoTarget) CTarget();
		AP_F4(_7CLookAt_s_qDefault.m_Quaternion)[1] = 0.0f + 0.0f;
		AP_F4(_7CLookAt_s_qDefault.m_Quaternion)[2] = 0.0f + 1.0f;
		AP_F4(_7CLookAt_s_qDefault.m_Quaternion)[3] = 0.0f * 0.0f;
		AP_F4(_7CLookAt_s_qDefault.m_Quaternion)[0] = 0.0f;
	}
}


// 0x2491d0 _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_LookAt.cppRGaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Characters_LookAt_cppRGaaaa() {
                    /* end of inlined section */
  si_0x248f88(1, 0xffff);
  return;
}

// 0x26bf90 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26bf90(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_FrontendInputManager__IInputManager_detail___Create, ESingletonType_InputManager_Frontend);
	}
}


// 0x26c0b0 _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_FrontendInputManager.cppLKaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_InputMap_FrontendInputManager_cppLKaaaa() {
  si_0x26bf90(1, 0xffff);
  return;
}

// 0x26c0d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26c0d0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_SimulationInputManager__IInputManager_detail___Create, ESingletonType_InputManager_Simulation);
	}
}


// 0x26c160 _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_SimulationInputManager.cpp0Laaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_InputMap_SimulationInputManager_cpp0Laaaa() {
  si_0x26c0d0(1, 0xffff);
  return;
}

// 0x26c180 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26c180(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_VisualsInputManager__IInputManager_detail___Create, ESingletonType_InputManager_Visuals);
	}
}


// 0x26c2a0 _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_VisualsInputManager.cppIAaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_InputMap_VisualsInputManager_cppIAaaaa() {
  si_0x26c180(1, 0xffff);
  return;
}

// 0x26d8e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x26d8e8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// (empty element-constructor loop in the PS2 code: trivial constructors)
		// (empty element-constructor loop in the PS2 code: trivial constructors)
	}
}


// 0x26d950 _GLOBAL_$I$z__Projects_Driver4_Simulation_StaticInstances_InteriorFrustum.cppAOaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_StaticInstances_InteriorFrustum_cppAOaaaa() {
                    /* end of inlined section */
  si_0x26d8e8(1, 0xffff);
  return;
}

// 0x270ad8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x270ad8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CVehicleSoundSpec__IVehicleSoundSpecification___Create, EFactoryType_VehicleSoundSpecification);
	}
}


// 0x270b18 _GLOBAL_$I$z__Projects_Driver4_Simulation_Vehicle_CVehicleSoundSpecification.cppDHaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Vehicle_CVehicleSoundSpecification_cppDHaaaa() {
                    /* end of inlined section */
  si_0x270ad8(1, 0xffff);
  return;
}

// 0x276a10 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x276a10(int __initialize_p, int __priority) {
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
		hamster__RegisterObject(hamster__CHamsterObjectCreator_VehicleAcquisitionClass__VehicleAcquisitionClass___Create, ESingletonType_vehicleAcquisition);
	}
}


// 0x276d40 _GLOBAL_$I$z__Projects_Driver4_Simulation_VehicleAcquisition_vehicleAcquisition.cppDFaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_VehicleAcquisition_vehicleAcquisition_cppDFaaaa() {
                    /* end of inlined section */
  si_0x276a10(1, 0xffff);
  return;
}

// 0x27db60 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x27db60(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		// TU-local copy, not the dpl.h global: GadgetLookup::PI_HANDLE_INVALID.handle_m = -1;
	}
}


// 0x27dbc8 _GLOBAL_$I$z__Projects_Driver4_Simulation_Fragments_Types_Flash.cpp0Kaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_Fragments_Types_Flash_cpp0Kaaaa() {
                    /* end of inlined section */
  si_0x27db60(1, 0xffff);
  return;
}

// 0x2831e0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2831e0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_AnimatedObjectManager__AnimatedObjectManager___Create, ESingletonType_AnimatedObjectManager);
		_8anim_obj_InvalidHandle.m_anim_prop = nullptr;
		_8anim_obj_InvalidHandle.m_issue_number = 0;
	}
}


// 0x283680 _GLOBAL_$I$z__Projects_Driver4_Simulation_AnimatedObjects_AnimatedObjectManager.cpp5Eaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_AnimatedObjects_AnimatedObjectManager_cpp5Eaaaa() {
                    /* end of inlined section */
  si_0x2831e0(1, 0xffff);
  return;
}

// 0x283db0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x283db0(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		AP_F4(MAv3Zero.m_Vector)[0] = 0.0f;
		AP_F4(MAv3Zero.m_Vector)[1] = 0.0f;
		AP_F4(MAv3Zero.m_Vector)[2] = 0.0f;
		AP_F4(MAv3Zero.m_Vector)[3] = 0.0f;
	}
}


// 0x283df0 _GLOBAL_$I$z__Projects_Driver4_Simulation_AnimatedObjects_AnimObjectComponent.cppjLaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_AnimatedObjects_AnimObjectComponent_cppjLaaaa() {
                    /* end of inlined section */
  si_0x283db0(1, 0xffff);
  return;
}

// 0x2897d0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2897d0(int __initialize_p, int __priority) {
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


// 0x2898f0 _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_detail_litter_is_undisturbed_by_vehicle.cppwLaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_LitterManager_detail_litter_is_undisturbed_by_vehicle_cppwLaaaa() {
                    /* end of inlined section */
  si_0x2897d0(1, 0xffff);
  return;
}

// 0x289910 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x289910(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		_14litter_manager_g_litter_models.m_size = 0;
	}
}


// 0x289930 _GLOBAL_$I$z__Projects_Driver4_Simulation_LitterManager_detail_litter_model_type.cpp3Jaaaa
void _GLOBAL__I_z__Projects_Driver4_Simulation_LitterManager_detail_litter_model_type_cpp3Jaaaa() {
                    /* end of inlined section */
  si_0x289910(1, 0xffff);
  return;
}

// 0x29bd70 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29bd70(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CFixedCamera__CFixedCamera__25___Create, EFactoryType_Camera_Fixed);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CFixedCamera), alignof(CFixedCamera) > 0x10 ? alignof(CFixedCamera) : 0x10); // PS2: 0x60, 0x10 (PS2 sizeof)
	}
}


// 0x29be70 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFixedCamera.cpp8Aaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CFixedCamera_cpp8Aaaaa() {
                    /* end of inlined section */
  si_0x29bd70(1, 0xffff);
  return;
}

// 0x29d600 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29d600(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CFreeCamera__IFreeCamera__25___Create, EFactoryType_Camera_Free);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CFreeCamera), alignof(CFreeCamera) > 0x10 ? alignof(CFreeCamera) : 0x10); // PS2: 0x90, 0x10 (PS2 sizeof)
	}
}


// 0x29d808 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFreeCamera.cppYpaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CFreeCamera_cppYpaaaa() {
                    /* end of inlined section */
  si_0x29d600(1, 0xffff);
  return;
}

// 0x29dc38 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29dc38(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CMatrixOffsetCamera__IMatrixOffsetCamera__25___Create, EFactoryType_Camera_MatrixOffset);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CMatrixOffsetCamera), alignof(CMatrixOffsetCamera) > 0x10 ? alignof(CMatrixOffsetCamera) : 0x10); // PS2: 0xe0, 0x10 (PS2 sizeof)
	}
}


// 0x29ddc8 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CMatrixOffsetCamera.cppquaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CMatrixOffsetCamera_cppquaaaa() {
                    /* end of inlined section */
  si_0x29dc38(1, 0xffff);
  return;
}

// 0x29e560 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29e560(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CTrackingCamera__CTrackingCamera__25___Create, EFactoryType_Camera_Tracking);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CTrackingCamera), alignof(CTrackingCamera) > 0x10 ? alignof(CTrackingCamera) : 0x10); // PS2: 0xc0, 0x10 (PS2 sizeof)
	}
}


// 0x29e6f0 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CTrackingCamera.cpprDaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CTrackingCamera_cpprDaaaa() {
                    /* end of inlined section */
  si_0x29e560(1, 0xffff);
  return;
}

// 0x29e9d8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x29e9d8(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CTrackingCharacterCamera__CTrackingCharacterCamera__25___Create, EFactoryType_Camera_Tracking_Character);
		hamster__cage_detail__RegisterCagedType(ECageType_Cameras, sizeof(CTrackingCharacterCamera), alignof(CTrackingCharacterCamera) > 0x10 ? alignof(CTrackingCharacterCamera) : 0x10); // PS2: 0xc0, 0x10 (PS2 sizeof)
	}
}


// 0x29eb68 _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CTrackingCharacterCamera.cppEyaaaa
void _GLOBAL__I_z__Projects_Driver4_Visuals_Camera_CTrackingCharacterCamera_cppEyaaaa() {
                    /* end of inlined section */
  si_0x29e9d8(1, 0xffff);
  return;
}

// 0x2c2368 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2c2368(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_Cd3phys__Id3phys___Create, ESingletonType_d3phys);
	}
}


// 0x2c2408 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Physics_source_physics.cppMyaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Physics_source_physics_cppMyaaaa() {
                    /* end of inlined section */
  si_0x2c2368(1, 0xffff);
  return;
}

// 0x2c2428 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2c2428(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_HamsterRandomClass__HamsterRandomClass___Create, EFactoryType_hamsterRandom);
	}
}


// 0x2c2458 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Random_source_random.cppdzaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Random_source_random_cppdzaaaa() {
                    /* end of inlined section */
  si_0x2c2428(1, 0xffff);
  return;
}

// 0x2c8158 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2c8158(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CSystemConfig__ISystemConfig___Create, ESingletonType_SystemConfig);
	}
}


// 0x2c8570 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_SystemConfig_Source_SystemConfig.cpp1Jaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_SystemConfig_Source_SystemConfig_cpp1Jaaaa() {
                    /* end of inlined section */
  si_0x2c8158(1, 0xffff);
  return;
}

// 0x2c8590 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x2c8590(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CGameTime__CGameTime___Create, ESingletonType_Time);
		hamster__RegisterObject(hamster__CHamsterObjectCreator_CFPSCounter__IFPSCounter___Create, EObjectType_FPSCounter);
	}
}


// 0x2c85d0 _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Timer_Source_Timer.cppTzaaaa
void _GLOBAL__I_z__Projects_Hamster_02_28_d4_Hamster_Timer_Source_Timer_cppTzaaaa() {
                    /* end of inlined section */
  si_0x2c8590(1, 0xffff);
  return;
}

