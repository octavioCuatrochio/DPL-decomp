// STATUS: PORTED intended: PC sizes (RegisterInputAction/RegisterAction: input wrappers are 16 bytes on PS2, 32 on PC with the 8-byte vptr, so CAllocation hands out a block from another table); note: GetButton/WasPressed crash only on garbage vtables of tester-built inputs
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Input/CInputMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Input/CInputMap.cpp
#include "dpl.h"
#include "ninput_pool.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// inlined fixed_list pop-back loop of the destructor (size times: unlink the last node, push it on the free list)
template <class List> static void im_clear(List &list) {
	for (uint32 n = (uint32)list.m_allocator.m_size; n != 0; n--) {
		struct fixed_list_node_pointers *last = list.m_end.prev;
		struct fixed_list_node_pointers *prev = last->prev;
		last->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = last;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}

// 0x2bec20 CInputMap::~CInputMap
CInputMap::~CInputMap() {
	// PS2: vtable store (no PC equivalent)
	im_clear(m_mButtons.m_list);
	im_clear(m_mSticks.m_list);
	im_clear(m_mGeneric.m_list);
	void_hamster__SHamsterDelete d;
	d = void_hamster__SHamsterDelete();
	d.operator()(m_piDefine.m_pPointer);
	// inlined CGetInput destructors: virtual deleting destructor (flag 3) of every non-null input, sticks first
	for (size_t i = 0; i < m_getStick.m_vInputs.m_size; i++) {
		struct IInput *in = m_getStick.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) ninput_pooled_delete(in);
	}
	for (size_t i = 0; i < m_getButton.m_vInputs.m_size; i++) {
		struct IInput *in = m_getButton.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) ninput_pooled_delete(in);
	}
}

// 0x2beff0 CInputMap::Step
void CInputMap::Step() {
	{
		auto &list = this->m_mButtons.m_list;
		using Node = fuz_inline::node_t<std::remove_reference_t<decltype(list)>>;
		for (struct fixed_list_node_pointers *p = list.m_end.next; p != &list.m_end; p = p->next) {
			auto &button = fuz_inline::value<Node>(p).second;
			button.bWasPressed = button.piInput.m_pPointer->IsPressed();
			button.piInput.m_pPointer->Step();
		}
	}
	{
		auto &list = this->m_mSticks.m_list;
		using Node = fuz_inline::node_t<std::remove_reference_t<decltype(list)>>;
		for (struct fixed_list_node_pointers *p = list.m_end.next; p != &list.m_end; p = p->next) {
			fuz_inline::value<Node>(p).second.m_pPointer->Step();
		}
	}
	{
		auto &list = this->m_mGeneric.m_list;
		using Node = fuz_inline::node_t<std::remove_reference_t<decltype(list)>>;
		for (struct fixed_list_node_pointers *p = list.m_end.next; p != &list.m_end; p = p->next) {
			fuz_inline::value<Node>(p).second.m_pPointer->Step();
		}
	}
}

// 0x2bf108 CInputMap::GetButton
struct SButton CInputMap::GetButton(EInputAction eAction) {
	EInputAction key = eAction;
	SButton result;
	auto er = this->m_mButtons.equal_range__c(key);
	struct fixed_list_node_pointers *it = (er.first.debug.ptr == er.second.debug.ptr) ? &this->m_mButtons.m_list.m_end : er.first.debug.ptr;
	if (it != &this->m_mButtons.m_list.m_end) {
		using Node = fuz_inline::node_t<decltype(this->m_mButtons.m_list)>;
		return fuz_inline::value<Node>(it).second;
	}
	auto eg = this->m_mGeneric.equal_range__c(key);
	IInput *input;
	if (eg.first.debug.ptr == eg.second.debug.ptr) {
		// PS2: the end sentinel's +0xc is the m_piDefine word
		input = reinterpret_cast<IInput *>(this->m_piDefine.m_pPointer);
	} else {
		using Node = fuz_inline::node_t<decltype(this->m_mGeneric.m_list)>;
		input = fuz_inline::value<Node>(eg.first.debug.ptr).second.m_pPointer;
	}
	result.piInput.m_pPointer = static_cast<IButtonInput *>(input);
	result.bWasPressed = static_cast<IButtonInput *>(input)->IsPressed();
	return result;
}

// 0x2bf1d0 CInputMap::GetInput
struct CAutoPtr_const_IInput_int_ CInputMap::GetInput(EInputAction eAction) {
	EInputAction key = eAction;
	CAutoPtr_const_IInput_int_ result;
	auto es = this->m_mSticks.equal_range__c(key);
	struct fixed_list_node_pointers *it = (es.first.debug.ptr == es.second.debug.ptr) ? &this->m_mSticks.m_list.m_end : es.first.debug.ptr;
	if (it != &this->m_mSticks.m_list.m_end) {
		using Node = fuz_inline::node_t<decltype(this->m_mSticks.m_list)>;
		result.m_pPointer = fuz_inline::value<Node>(it).second.m_pPointer;
		return result;
	}
	auto eb = this->m_mButtons.equal_range__c(key);
	it = (eb.first.debug.ptr == eb.second.debug.ptr) ? &this->m_mButtons.m_list.m_end : eb.first.debug.ptr;
	if (it != &this->m_mButtons.m_list.m_end) {
		using Node = fuz_inline::node_t<decltype(this->m_mButtons.m_list)>;
		result.m_pPointer = fuz_inline::value<Node>(it).second.piInput.m_pPointer;
		return result;
	}
	auto eg = this->m_mGeneric.equal_range__c(key);
	if (eg.first.debug.ptr == eg.second.debug.ptr) {
		// PS2: the end sentinel's +0xc is the m_piDefine word
		result.m_pPointer = reinterpret_cast<IInput *>(this->m_piDefine.m_pPointer);
		return result;
	}
	using Node = fuz_inline::node_t<decltype(this->m_mGeneric.m_list)>;
	result.m_pPointer = fuz_inline::value<Node>(eg.first.debug.ptr).second.m_pPointer;
	return result;
}

// 0x2bf470 CInputMap::IsPressed
bool CInputMap::IsPressed(EInputAction eAction) {
  CAutoPtr_const_IInput_int_ input;
  float fVar2;
  
                    /* end of inlined section */
  input = this->GetInput(eAction);
  fVar2 = BITCAST(float,((input.m_pPointer))->GetValue());
  return fVar2 != 0.0f;
}

// 0x2bf4c0 CInputMap::WasPressed
bool CInputMap::WasPressed(EInputAction eAction) {
	return this->GetButton(eAction).bWasPressed;
}

// 0x2bf4e8 CInputMap::GetValue
float CInputMap::GetValue(EInputAction eAction) {
  CAutoPtr_const_IInput_int_ input;
  float fVar2;
  
  input = this->GetInput(eAction);
  fVar2 = BITCAST(float,((input.m_pPointer))->GetValue());
  return fVar2;
}

// 0x2bf518 CInputMap::GetPadID
GAMEPAD_ID CInputMap::GetPadID() {
  return this->m_ePadID;
}

// 0x2bf520 CInputMap::Initialise
void CInputMap::Initialise(GAMEPAD_ID ePadID, EFactoryType eDefineInputMap) {
	this->m_ePadID = ePadID;
	IDefineInputMap *define = (IDefineInputMap *)hamster__CreateObject(eDefineInputMap);
	hamster__GetFactoryName(eDefineInputMap);
	this->m_piDefine.m_pPointer = define;
	CAutoPtr_IRegisterInputMap_int_ piInputMap;
	piInputMap.m_pPointer = static_cast<IRegisterInputMap *>(this);
	define->DefineInputMap(piInputMap, ePadID);
	this->CInputMap::Step();
}

// 0x2bf5a0 CInputMap::RegisterInputAction
void CInputMap::RegisterInputAction(GAMEPAD_BUTTON eButton, EInputAction eAction, unsigned int n) {
	NHamsterInput__CButton button;
	button.m_eButton = eButton;
	button.m_ePadID = this->m_ePadID;
	button.m_fValue = 0.0f;
	button.Step();
	CAutoPtr_IButtonInput_int_ piInput = this->m_getButton.operator()(button);
	this->RegisterInputAction(piInput, eAction, n);
}

// 0x2bf630 CInputMap::RegisterInputAction
void CInputMap::RegisterInputAction(struct CAutoPtr_IButtonInput_int_ piInput, EInputAction eAction, unsigned int unused2) {
	EInputAction key = eAction;
	SButton &slot = this->m_mButtons.operator[](key);
	bool pressed = piInput.m_pPointer->IsPressed();
	slot.piInput = piInput;
	slot.bWasPressed = pressed;
}

// 0x2bf698 CInputMap::RegisterInputAction
void CInputMap::RegisterInputAction(GAMEPAD_STICK eStick, EInputAction eAction, unsigned int n) {
	NHamsterInput__CStick stick;
	stick.m_eStick = eStick;
	stick.m_ePadID = this->m_ePadID;
	stick.m_fValue = 0.0f;
	stick.Step();
	CAutoPtr_IStickInput_int_ piInput = this->m_getStick.operator()(stick);
	this->RegisterInputAction(piInput, eAction, n);
}

// 0x2bf728 CInputMap::RegisterInputAction
void CInputMap::RegisterInputAction(struct CAutoPtr_IStickInput_int_ piInput, EInputAction eAction, unsigned int unused2) {
	EInputAction key = eAction;
	this->m_mSticks.operator[](key).m_pPointer = piInput.m_pPointer;
}

// 0x2bf768 CInputMap::RegisterAction
void CInputMap::RegisterAction(EInputAction eAction) {
	RemappedInput remapped;
	remapped.impl_ = this->m_piManager.m_pPointer->get_input(eAction);
	CAutoPtr_IButtonInput_int_ piInput = this->m_getButton.operator()(remapped);
	EInputAction key = eAction;
	this->m_mGeneric.operator[](key).m_pPointer = piInput.m_pPointer;
}

// 0x2bf7e0 CInputMap::SetManager
void CInputMap::SetManager(ESingletonType e) {
	// locals in the PS2 build (incl. inlined callees):
	// void *&r;
  (this->m_piManager).m_pPointer = (struct IInputManager_detail *)(_7hamster_g_aSingletons[e]);
  return;
}

