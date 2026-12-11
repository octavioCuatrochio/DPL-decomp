// STATUS: PARTIAL _GLOBAL_$I$ 0x1bc4c8 calls __static_initialization_and_destruction_0 (name shared with 0x103c38; tester maps the other copy); the two ContiguousActionArray ctors PASS
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/NewInputs.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/NewInputs.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1bc378 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.
void si_0x1bc378(int __initialize_p, int __priority) {
	if (__priority == 0xffff && __initialize_p != 0) {
		hamster__RegisterObject(hamster__CCagedObjectCreator_CLifeNode_InputWatch__ILifeNode__38___Create, EFactoryType_LifeNode_InputWatch);
		hamster__cage_detail__RegisterCagedType(ECageType_MissionNodes_Small, sizeof(CLifeNode_InputWatch), alignof(CLifeNode_InputWatch) > 8 ? alignof(CLifeNode_InputWatch) : 8); // PS2: 0x38, 8 (PS2 sizeof)
	}
}


// 0x1bc4c8 _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_InputWatch_LifeNode_InputWatch.cppTyaaaa
void _GLOBAL__I_z__Projects_Driver4_Life_Nodes_InputOutput_InputWatch_LifeNode_InputWatch_cppTyaaaa() {
                    /* end of inlined section */
  si_0x1bc378(1, 0xffff);
  return;
}

// 0x3a82b0 __t21ContiguousActionArray312EInputAction6612EInputAction85Q27hamster14ESingletonType116
struct ContiguousActionArray_EInputAction_Character_Walk_BackForward_EInputAction_Simulation_End_ESingletonType_InputManager_Simulation_ *ContiguousActionArray_EInputAction_Character_Walk_BackForward_EInputAction_Simulation_End_ESingletonType_InputManager_Simulation_::__t21ContiguousActionArray312EInputAction6612EInputAction85Q27hamster14ESingletonType116() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int n;
	// PS2 asm: 19 inputs for actions 0x42..0x54, each from the input manager (singleton 0x74) get_input, pressed flag cleared
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[0x74];
	for (unsigned int i = 0; i < 19; ++i) {
		this->inputs[i].input_ = manager->get_input((EInputAction)(0x42 + i));
		this->inputs[i].was_pressed_ = false;
	}
	return this;
}

// 0x3a8380 __t21ContiguousActionArray312EInputAction3912EInputAction83Q27hamster14ESingletonType116
struct ContiguousActionArray_EInputAction_Vehicle_Accelerate_EInputAction_Character_Shoot_ESingletonType_InputManager_Simulation_ *ContiguousActionArray_EInputAction_Vehicle_Accelerate_EInputAction_Character_Shoot_ESingletonType_InputManager_Simulation_::__t21ContiguousActionArray312EInputAction3912EInputAction83Q27hamster14ESingletonType116() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int n;
	// PS2 asm: 44 inputs for actions 0x27..0x52, each from the input manager (singleton 0x74) get_input, pressed flag cleared
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[0x74];
	for (unsigned int i = 0; i < 44; ++i) {
		this->inputs[i].input_ = manager->get_input((EInputAction)(0x27 + i));
		this->inputs[i].was_pressed_ = false;
	}
	return this;
}

