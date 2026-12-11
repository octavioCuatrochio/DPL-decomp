// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/Visuals/Camera/Ps2/CInputMap_ChaseCamera_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/Ps2/CInputMap_ChaseCamera_PS2.cpp
#include "dpl.h"
#include "ninput_pool.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a4070 CInputMap_ChaseCamera::DefineInputMap
void CInputMap_ChaseCamera::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CInputModifier_Scale_RemappedInput_ left;
	// struct CInputModifier_Scale_RemappedInput_ right;
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->SetManager((ESingletonType)0x75); // vtable[13]
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[0x75];
	const float fScale = 8.0f;
	const float fAngle = 1.5707964f; // 0x3fc90fdb

	// horizontal camera stick: actions 0x5b (left) / 0x5c (right)
	{
		struct RemappedInput in;
		in.impl_ = manager->get_input((EInputAction)0x5b);
		struct CInputModifier_Scale_RemappedInput_ left = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(in, fScale);
		in.impl_ = manager->get_input((EInputAction)0x5c);
		struct CInputModifier_Scale_RemappedInput_ right = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(in, fScale);
		struct ps2_camera_horz_t_CInputModifier_Scale_RemappedInput__CInputModifier_Scale_RemappedInput___ horz;
		horz.m_left = left;
		horz.m_right = right;
		horz.m_angle = fAngle;
		struct CAutoPtr_IStickInput_int_ stick = this->m_getStick(horz);
		map->RegisterInputAction(stick, (EInputAction)2, 0x20); // vtable[11]
	}
	// vertical camera stick: actions 0x5d / 0x5e
	{
		struct RemappedInput in;
		in.impl_ = manager->get_input((EInputAction)0x5d);
		struct CInputModifier_Scale_RemappedInput_ left = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(in, fScale);
		in.impl_ = manager->get_input((EInputAction)0x5e);
		struct CInputModifier_Scale_RemappedInput_ right = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(in, fScale);
		struct ps2_camera_vert_t_CInputModifier_Scale_RemappedInput__CInputModifier_Scale_RemappedInput___ vert;
		vert.m_left = left;
		vert.m_right = right;
		vert.m_angle = fAngle;
		struct CAutoPtr_IStickInput_int_ stick = this->m_getStick(vert);
		map->RegisterInputAction(stick, (EInputAction)3, 0x20);
	}
}

// 0x3c4a38 CInputMap_ChaseCamera::~CInputMap_ChaseCamera
CInputMap_ChaseCamera::~CInputMap_ChaseCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// TValueType *i;
	// size_t index;
	// struct CAutoPtr_IInput_int_ &r;
	// size_t size;
	// int __in_chrg;
	// the stick inputs are destroyed (deleting destructor, flag 3)
	uint32 count = (uint32)this->m_getStick.m_vInputs.m_size;
	for (uint32 i = 0; i != count; i++) {
		struct IInput *in = this->m_getStick.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) {
			ninput_pooled_delete(in);
		}
	}
}

