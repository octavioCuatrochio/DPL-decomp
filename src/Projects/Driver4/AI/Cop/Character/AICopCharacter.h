// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/AI/Cop/Character/AICopCharacter.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/Cop/Character/AICopCharacter.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x395f50 AI::Cop::Character::Class::Class
AI__Cop__Character__Class::AI__Cop__Character__Class(struct AI__Cop__Character__Class &_ctor_arg) : m_cCharacterPtr(_ctor_arg.m_cCharacterPtr), m_shouldArrest(_ctor_arg.m_shouldArrest), m_inVehicle(_ctor_arg.m_inVehicle), m_weapon(_ctor_arg.m_weapon), m_vehicleState(_ctor_arg.m_vehicleState), m_vehicleStateGetIn(_ctor_arg.m_vehicleStateGetIn), m_state(_ctor_arg.m_state), m_stateNoFelon(_ctor_arg.m_stateNoFelon), m_stateInvestigateAnonymousFelon(_ctor_arg.m_stateInvestigateAnonymousFelon), m_stateRespondToFelonSuspect(_ctor_arg.m_stateRespondToFelonSuspect), m_collisionResponse(_ctor_arg.m_collisionResponse), m_possiblyStuckStepCount(_ctor_arg.m_possiblyStuckStepCount), m_stuckDirectionUnit2d(_ctor_arg.m_stuckDirectionUnit2d) {
	// Member-initialiser copies: the PS2 copy is all inline stores (m_weapon gets CWeapon's vtable, no
	// CWeapon::CWeapon call). Assigning in the body would first default-construct the members on PC, which
	// calls CWeapon::CWeapon (0x26b688): an extra call. m_vehicleStateGetOut (0x38) is NOT copied by the PS2
	// code (empty class: it reads one byte of its own copy into the stack frame and drops it).
	m_stuckCount = _ctor_arg.m_stuckCount;   // the other members: initialiser list above
}

