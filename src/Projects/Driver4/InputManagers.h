// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/InputManagers.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/InputManagers.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b5938 FrontendInputManager::~FrontendInputManager
FrontendInputManager::~FrontendInputManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// inlined ~CContainedNonHamsterObject<InputManager>: destroy the InputManager living in m_manager's buffer
	reinterpret_cast<InputManager *>(&this->m_manager.m_buffer)->~InputManager();
	// PS2: IInterface vtable pointer store; `__in_chrg & 1 -> delete` is C++ delete's job.
}

// 0x3b59c0 SimulationInputManager::~SimulationInputManager
SimulationInputManager::~SimulationInputManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// inlined ~CContainedNonHamsterObject<InputManager>: destroy the InputManager living in m_manager's buffer
	reinterpret_cast<InputManager *>(&this->m_manager.m_buffer)->~InputManager();
	// PS2: IInterface vtable pointer store; `__in_chrg & 1 -> delete` is C++ delete's job.
}

// 0x3b5a48 VisualsInputManager::~VisualsInputManager
VisualsInputManager::~VisualsInputManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// inlined ~CContainedNonHamsterObject<InputManager>: destroy the InputManager living in m_manager's buffer
	reinterpret_cast<InputManager *>(&this->m_manager.m_buffer)->~InputManager();
	// PS2: IInterface vtable pointer store; `__in_chrg & 1 -> delete` is C++ delete's job.
}

