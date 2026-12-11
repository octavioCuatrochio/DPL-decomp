// STATUS: PORTED intended: PC sizes (ctor: actions_ m_type is raw storage holding an Input_impl with pointers; the PC object layout differs in those words)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Input/InputManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Input/InputManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>

// 0x2bf298 InputManager::InputManager
InputManager::InputManager(EInputAction first, union DataUnion *data, union DataUnion *check) {
	union DataUnion *current_datum;
	unsigned int n;
	unsigned int action_count;
	this->first_action_ = first;
	this->mappings_buffer_end_ = check;
	this->mappings_ = data;
	this->actions_.m_size = 0;
	current_datum = data + 1;
	action_count = (data->h).number_of_actions;
	for (n = 0; n != action_count; ) {
		// PS2 temporary on the stack (zero-filled here so the unwritten bytes copied below are deterministic)
		alignas(Input_impl) unsigned char tmpStorage[sizeof(Input_impl)] = {};
		Input_impl &tmp = *new (tmpStorage) Input_impl(current_datum, this->mappings_buffer_end_);
		n = n + 1;
		struct CAutoObject_Input_impl_ *elem = &this->actions_.m_array[this->actions_.m_size];
		*reinterpret_cast<Input_impl *>(&elem->m_type) = tmp;
		elem->m_ptr.m_pPointer = reinterpret_cast<Input_impl *>(&elem->m_type);
		this->actions_.m_size = this->actions_.m_size + 1;
	}
}

// 0x2bf800 InputManager::~InputManager
InputManager::~InputManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  size_t sVar1;
  int iVar2;
  
  sVar1 = (this->actions_).m_size;
  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }
  return;
}

// 0x2bf868 InputManager::Step
void InputManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// union DataUnion *current_datum;
	// struct CAutoObject_Input_impl_ *i;
	// size_t index;
	union DataUnion *current_datum = this->mappings_ + 1;
	if (this->actions_.m_size != 0) {
		size_t index = 0;
		do {
			reinterpret_cast<Input_impl *>(&this->actions_.m_array[index].m_type)->Update(current_datum, this->mappings_buffer_end_);
			index = index + 1;
		} while (index != this->actions_.m_size);
	}
}

// 0x2bf8f8 InputManager::Reconnect
void InputManager::Reconnect() {
	// locals in the PS2 build (incl. inlined callees):
	// union DataUnion *current_datum;
	// struct CAutoObject_Input_impl_ *i;
	// size_t index;
	union DataUnion *current_datum = this->mappings_ + 1;
	if (this->actions_.m_size != 0) {
		size_t index = 0;
		do {
			reinterpret_cast<Input_impl *>(&this->actions_.m_array[index].m_type)->Reconnect(current_datum, this->mappings_buffer_end_);
			index = index + 1;
		} while (index != this->actions_.m_size);
	}
}

// 0x2bf988 InputManager::Reconnect
void InputManager::Reconnect(struct CAutoPtr_const_Input_impl_int_ input) {
	// locals in the PS2 build (incl. inlined callees):
	// union DataUnion *current_datum;
	// struct CAutoObject_Input_impl_ *i;
	// size_t index;
	union DataUnion *current_datum = this->mappings_ + 1;
	if (this->actions_.m_size != 0) {
		size_t index = 0;
		do {
			struct CAutoObject_Input_impl_ *i = &this->actions_.m_array[index];
			struct CAutoPtr_Input_impl_int_ addressed = hamster__CAutoPtr_Input_impl__int__hamster__addr_Input_impl_(*i);
			if (input.m_pPointer == addressed.m_pPointer) {
				reinterpret_cast<Input_impl *>(&i->m_type)->Reconnect(current_datum, this->mappings_buffer_end_);
			} else {
				detail__SkipAction(current_datum, this->mappings_buffer_end_);
			}
			index = index + 1;
		} while (index != this->actions_.m_size);
	}
}

// 0x2bfa40 InputManager::get_input
struct CAutoPtr_const_Input_impl_int_ InputManager::get_input(EInputAction action) {
	// PS2: address of the CAutoObject at actions_[action - first_action_] (element stride 0xc on PS2)
	struct CAutoPtr_Input_impl_int_ addressed = hamster__CAutoPtr_Input_impl__int__hamster__addr_Input_impl_(this->actions_.m_array[action - this->first_action_]);
	struct CAutoPtr_const_Input_impl_int_ result;
	result.m_pPointer = addressed.m_pPointer;
	return result;
}

