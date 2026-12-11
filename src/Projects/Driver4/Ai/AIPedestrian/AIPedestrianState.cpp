// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/AIPedestrian/AIPedestrianState.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIPedestrian/AIPedestrianState.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// divu remainder: the PS2 does not trap on division by zero (HI = dividend).
static inline uint32 ps2_remu(uint32 a, uint32 b) { return b != 0 ? a % b : a; }

// 0x157798 PersonalityClass::PersonalityClass
PersonalityClass::PersonalityClass() {
	// locals in the PS2 build (incl. inlined callees):
	// ePedestrianReaction *INpActions;
  fixed_list_node_pointers *pfVar1;
  int iVar2;
  Personality_State_Reaction_Class *INpActions2;
  int iVar4;
  Personality_State_Reaction_Class *INpActions3;
  
  pfVar1 = &(this->m_tReactionBuffer).m_end;
  (this->ACT_Worried).m_pActions = this->eACT_Worried;
  (this->ACT_Scared).m_pActions = this->eACT_Scared;
  (this->ACT_Lost).m_pActions = this->eACT_Lost;
  (this->ACT_Gun_Fight).m_pActions = this->eACT_Gun_Fight;
  (this->ACT_Gun_Fight).m_ui8Num = 0xb;
  (this->ACT_Is_Blocked_Passive).m_pActions = this->eACT_Is_Blocked_Passive;
  (this->ACT_Is_Blocked_Passive).m_ui8Num = 4;
  (this->ACT_Is_Blocked_Agressive).m_pActions = this->eACT_Is_Blocked_Agressive;
  (this->ACT_Is_Blocked_Agressive).m_ui8Num = 5;
  iVar4 = 0xf;
  (this->ACT_Avoid_Moving_Object).m_pActions = this->eACT_Avoid_Moving_Object;
  (this->ACT_Bumped).m_pActions = this->eACT_Bumped;
  (this->ACT_Car_Jacked_Passive).m_pActions = this->eACT_Car_Jacked_Passive;
  (this->ACT_Car_Jacked_Aggressive).m_pActions = this->eACT_Car_Jacked_Aggressive;
  (this->ACT_Hit_By_Car_Passive).m_pActions = this->eACT_Hit_By_Car_Passive;
  (this->ACT_Hit_By_Car_Aggressive).m_pActions = this->eACT_Hit_By_Car_Aggressive;
  (this->ACT_Shot_Miss_Passive).m_pActions = this->eACT_Shot_Miss_Passive;
  (this->ACT_Shot_Miss_Aggressive).m_pActions = this->eACT_Shot_Miss_Agressive;
  (this->ACT_Shot_Hit_Passive).m_pActions = this->eACT_Shot_Hit_Passive;
  (this->ACT_Shot_Hit_Aggressive).m_pActions = this->eACT_Shot_Hit_Aggressive;
  (this->ACT_None).m_pActions = this->eACT_None;
  (this->ACT_None).m_ui8Num = 1;
  (this->ACT_Worried).m_ui8Num = 1;
  (this->ACT_Scared).m_ui8Num = 1;
  (this->ACT_Lost).m_ui8Num = 1;
  (this->ACT_Avoid_Moving_Object).m_ui8Num = 1;
  (this->ACT_Bumped).m_ui8Num = 1;
  (this->ACT_Car_Jacked_Passive).m_ui8Num = 1;
  (this->ACT_Car_Jacked_Aggressive).m_ui8Num = 1;
  (this->ACT_Hit_By_Car_Passive).m_ui8Num = 1;
  (this->ACT_Hit_By_Car_Aggressive).m_ui8Num = 1;
  (this->ACT_Shot_Miss_Passive).m_ui8Num = 1;
  (this->ACT_Shot_Miss_Aggressive).m_ui8Num = 2;
  (this->ACT_Shot_Hit_Passive).m_ui8Num = 1;
  (this->ACT_Shot_Hit_Aggressive).m_ui8Num = 2;
  (this->ACT_Meleed_Passive).m_pActions = this->eACT_Meleed_Passive;
  (this->ACT_Meleed_Aggressive).m_pActions = this->eACT_Meleed_Aggressive;
  (this->ACT_Targeted_Passive).m_pActions = this->eACT_Targeted_Passive;
  (this->ACT_Targeted_Aggressive).m_pActions = this->eACT_Targeted_Aggressive;
  (this->ACT_Targeted_Aggressive).m_ui8Num = 2;
  (this->ACT_BIDI_Blocked).m_pActions = this->eACT_BIDI_Blocked;
  (this->ACT_BIDI_Blocked).m_ui8Num = 1;
  (this->ACT_Meleed_Passive).m_ui8Num = 1;
  (this->ACT_Meleed_Aggressive).m_ui8Num = 2;
  (this->ACT_Targeted_Passive).m_ui8Num = 2;
  INpActions3 = this->Personality_State_Reaction_Matrix[0];
  do {
    iVar4 = iVar4 + -1;
    iVar2 = 2;
    INpActions2 = INpActions3 + 3;
    do {
      ((Personality_State_Reaction_Class *)&INpActions3->m_pActions)->m_pActions =
           (ePedestrianReaction *)0x0;
      iVar2 = iVar2 + -1;
      INpActions3 = INpActions3 + 1;
    } while (iVar2 != -1);
    INpActions3 = INpActions2;
  } while (iVar4 != -1);
  (this->m_tReactionBuffer).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_tReactionBuffer;
  (this->m_tReactionBuffer).m_allocator.m_num_freed = 0;
  (this->m_tReactionBuffer).m_end.prev = pfVar1;
  (this->m_tReactionBuffer).m_allocator.m_size = 0;
  (this->m_tReactionBuffer).m_end.next = pfVar1;
}

// 0x157978 PersonalityClass::initialise
void PersonalityClass::initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// ePedestrianReaction local_None[1];
	// ePedestrianReaction local_Worried[1];
	// ePedestrianReaction local_Scared[1];
	// ePedestrianReaction local_Lost[1];
	// ePedestrianReaction local_Gun_Fight[11];
	// ePedestrianReaction local_Is_Blocked_Passive[4];
	// ePedestrianReaction local_Is_Blocked_Agressive[5];
	// ePedestrianReaction local_Avoid_Moving_Object[1];
	// ePedestrianReaction local_Bumped[1];
	// ePedestrianReaction local_Car_Jacked_Passive[1];
	// ePedestrianReaction local_Car_Jacked_Aggressive[1];
	// ePedestrianReaction local_Hit_By_Car_Passive[1];
	// ePedestrianReaction local_Hit_By_Car_Aggressive[1];
	// ePedestrianReaction local_Shot_Miss_Passive[1];
	// ePedestrianReaction local_Shot_Miss_Agressive[2];
	// ePedestrianReaction local_Shot_Hit_Passive[1];
	// ePedestrianReaction local_Shot_Hit_Aggressive[2];
	// ePedestrianReaction local_Meleed_Passive[1];
	// ePedestrianReaction local_Meleed_Aggressive[2];
	// ePedestrianReaction local_Targeted_Passive[2];
	// ePedestrianReaction local_Targeted_Aggressive[2];
	// ePedestrianReaction local_ACT_BIDI_Blocked[1];
	// struct Personality_State_Reaction_Class Personality_State_Reaction_Matrix_local[16][3];
	// ePedestrianReaction *OUTeReaction;
	// int iDim1;
	// int iDim2;
	// Hand-written from the asm (0x157978): each local reaction list is copied into the member array, then
	// the matrix rows 0..14 get the ACT_* descriptors (row 15 of the local matrix is never copied).
	static const int gunFight[11] = {4, 18, 20, 22, 23, 25, 26, 28, 29, 32, 33};                 // .rodata 0x42d2d8
	static const int isBlockedPassive[4] = {13, 5, 7, 6};          // .rodata 0x42d308
	static const int isBlockedAgressive[5] = {6, 6, 6, 6, 6};        // .rodata 0x42d318
	static const int shotMissAgressive[2] = {22, 23};       // .rodata 0x42d330
	static const int shotHitAggressive[2] = {25, 26};        // .rodata 0x42d338
	static const int meleedAggressive[2] = {28, 29};           // .rodata 0x42d340
	static const int targetedPassive[2] = {30, 31};          // .rodata 0x42d348
	static const int targetedAggressive[2] = {32, 33};       // .rodata 0x42d350
	this->eACT_None[0] = eREACT_NONE;
	this->eACT_Worried[0] = (ePedestrianReaction)2;
	this->eACT_Scared[0] = (ePedestrianReaction)3;
	this->eACT_Lost[0] = (ePedestrianReaction)0xb;
	for (int i = 0; i < 11; i++) this->eACT_Gun_Fight[i] = (ePedestrianReaction)gunFight[i];
	for (int i = 0; i < 4; i++) this->eACT_Is_Blocked_Passive[i] = (ePedestrianReaction)isBlockedPassive[i];
	for (int i = 0; i < 5; i++) this->eACT_Is_Blocked_Agressive[i] = (ePedestrianReaction)isBlockedAgressive[i];
	this->eACT_Avoid_Moving_Object[0] = (ePedestrianReaction)0xa;
	this->eACT_Bumped[0] = (ePedestrianReaction)0xf;
	this->eACT_Car_Jacked_Passive[0] = (ePedestrianReaction)0x11;
	this->eACT_Car_Jacked_Aggressive[0] = (ePedestrianReaction)0x12;
	this->eACT_Hit_By_Car_Passive[0] = (ePedestrianReaction)0x13;
	this->eACT_Hit_By_Car_Aggressive[0] = (ePedestrianReaction)0x14;
	this->eACT_Shot_Miss_Passive[0] = (ePedestrianReaction)0x15;
	for (int i = 0; i < 2; i++) this->eACT_Shot_Miss_Agressive[i] = (ePedestrianReaction)shotMissAgressive[i];
	this->eACT_Shot_Hit_Passive[0] = (ePedestrianReaction)0x18;
	for (int i = 0; i < 2; i++) this->eACT_Shot_Hit_Aggressive[i] = (ePedestrianReaction)shotHitAggressive[i];
	this->eACT_Meleed_Passive[0] = (ePedestrianReaction)0x1b;
	for (int i = 0; i < 2; i++) this->eACT_Meleed_Aggressive[i] = (ePedestrianReaction)meleedAggressive[i];
	for (int i = 0; i < 2; i++) this->eACT_Targeted_Passive[i] = (ePedestrianReaction)targetedPassive[i];
	for (int i = 0; i < 2; i++) this->eACT_Targeted_Aggressive[i] = (ePedestrianReaction)targetedAggressive[i];
	this->eACT_BIDI_Blocked[0] = eREACT_BIDI_BLOCKED;
	struct Personality_State_Reaction_Class m[15][3] = {
		{this->ACT_BIDI_Blocked, this->ACT_BIDI_Blocked, this->ACT_BIDI_Blocked},
		{this->ACT_Is_Blocked_Passive, this->ACT_Is_Blocked_Agressive, this->ACT_Is_Blocked_Passive},
		{this->ACT_Lost, this->ACT_Lost, this->ACT_Lost},
		{this->ACT_None, this->ACT_Bumped, this->ACT_None},
		{this->ACT_Meleed_Passive, this->ACT_Meleed_Aggressive, this->ACT_None},
		{this->ACT_Shot_Miss_Passive, this->ACT_Shot_Miss_Aggressive, this->ACT_None},
		{this->ACT_Shot_Hit_Passive, this->ACT_Shot_Hit_Aggressive, this->ACT_None},
		{this->ACT_Avoid_Moving_Object, this->ACT_Avoid_Moving_Object, this->ACT_Avoid_Moving_Object},
		{this->ACT_Hit_By_Car_Passive, this->ACT_Hit_By_Car_Aggressive, this->ACT_Hit_By_Car_Passive},
		{this->ACT_Car_Jacked_Passive, this->ACT_Car_Jacked_Aggressive, this->ACT_None},
		{this->ACT_Worried, this->ACT_None, this->ACT_None},
		{this->ACT_Scared, this->ACT_Worried, this->ACT_None},
		{this->ACT_Targeted_Passive, this->ACT_Targeted_Aggressive, this->ACT_None},
		{this->ACT_None, this->ACT_None, this->ACT_None},
		{this->ACT_None, this->ACT_Gun_Fight, this->ACT_None},
	};
	for (int iDim1 = 0; iDim1 < 15; iDim1++)
		for (int iDim2 = 0; iDim2 < 3; iDim2++)
			this->Personality_State_Reaction_Matrix[iDim1][iDim2] = m[iDim1][iDim2];
}

// 0x1583b0 PersonalityClass::Overrides
void PersonalityClass::Overrides(uint16 &ui16State) {
  ushort uVar1;
  
  uVar1 = ui16State;
  if ((uVar1 & 2) != 0) {
    ui16State = uVar1 & 0xc007;
    uVar1 = ui16State;
  }
  if ((uVar1 & 4) != 0) {
    ui16State = uVar1 & 0xc007;
  }
  uVar1 = ui16State;
  if ((uVar1 & 0x10) != 0) {
    ui16State = uVar1 & 0xfbf7;
    uVar1 = ui16State;
  }
  if ((uVar1 & 0x20) != 0) {
    ui16State = uVar1 & 0xfb77;
  }
  uVar1 = ui16State;
  if ((uVar1 & 0x40) != 0) {
    ui16State = uVar1 & 0xf957;
    uVar1 = ui16State;
  }
  if ((uVar1 & 0x80) != 0) {
    ui16State = uVar1 & 0xfbff;
  }
  uVar1 = ui16State;
  if ((uVar1 & 0x100) != 0) {
    ui16State = uVar1 & 0xf977;
    uVar1 = ui16State;
  }
  if ((uVar1 & 0x200) != 0) {
    ui16State = uVar1 & 0xfff7;
  }
  uVar1 = ui16State;
  if ((uVar1 & 0x400) != 0) {
    ui16State = uVar1 & 0xdc77;
    uVar1 = ui16State;
  }
  if ((uVar1 & 0x800) != 0) {
    ui16State = uVar1 & 0xf977;
  }
  uVar1 = ui16State;
  if ((uVar1 & 0x1000) != 0) {
    ui16State = uVar1 & 0xf977;
    uVar1 = ui16State;
  }
  if ((uVar1 & 0x2000) != 0) {
    ui16State = uVar1 & 0xf957;
  }
  if ((ui16State & 0x4000U) != 0) {
    ui16State = ui16State & 0xc007;
  }
  return;
}

// 0x1584c0 PersonalityClass::GetReaction
ePedestrianReaction PersonalityClass::GetReaction(uint16 INui16Personality, uint16 INui16State) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 ui16Personality;
	// uint16 ui16State;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_ePedestrianReaction_35_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itBuffer;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// uint16 iPersonality;
	// uint16 iState;
	// uint16 shift;
	// uint16 Mask;
	// struct fixed_node_ePedestrianReaction_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_ePedestrianReaction_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// uint32 ii;
	// Hand-written from the asm (0x1584c0); the fixed_list operations are inlined in the original.
	typedef struct fixed_list_node_ePedestrianReaction_ Node;
	struct fixed_list_ePedestrianReaction_35_ri__fuz_container_failure_policy_ &buffer = this->m_tReactionBuffer;
	struct AIPedestrianManager *manager = (struct AIPedestrianManager *)_7hamster_g_aSingletons[0x26];
	uint32 ui16Personality = INui16Personality;
	if (!manager->GetAgressivePedestriansAllowed()) {
		ui16Personality &= 0xfffd;
		if (ui16Personality == 0)
			ui16Personality = 1;
	}
	uint16 ui16State = INui16State;
	Overrides(ui16State);
	if (ui16State == 0)
		return (ePedestrianReaction)0;
	// clear(): pop_back size times
	for (uint32 s = (uint32)buffer.m_allocator.m_size - 1; s != 0xffffffffu; s--) {
		struct fixed_list_node_pointers *p = buffer.m_end.prev;
		struct fixed_list_node_pointers *new_back = p->prev;
		p->prev = buffer.m_allocator.m_next_free;
		buffer.m_allocator.m_next_free = p;
		buffer.m_allocator.m_num_freed = (uint32)buffer.m_allocator.m_num_freed + 1;
		buffer.m_allocator.m_size = (uint32)buffer.m_allocator.m_size - 1;
		new_back->next = &buffer.m_end;
		buffer.m_end.prev = new_back;
	}
	for (uint32 iPersonality = 1; iPersonality < 4; iPersonality++) {
		uint32 personalityMask = (1u << (iPersonality - 1)) & 0xffff;
		for (uint32 iState = 1; iState < 0x10; iState++) {
			if ((personalityMask & ui16Personality) == 0)
				continue;
			if (((1u << (iState - 1)) & ui16State) == 0)
				continue;
			struct Personality_State_Reaction_Class &cell = this->Personality_State_Reaction_Matrix[iState - 1][iPersonality - 1];
			uint32 r = manager->GetRandomUInt32();
			ePedestrianReaction reaction = cell.m_pActions[ps2_remu(r, (uint32)cell.m_ui8Num)];
			// find
			struct fixed_list_node_pointers *it = buffer.m_end.next;
			while (it != &buffer.m_end && reinterpret_cast<Node *>(it)->value != reaction)
				it = it->next;
			if (it != &buffer.m_end)
				continue;
			// push_front (no capacity check in the inlined code)
			Node *new_node = reinterpret_cast<Node *>(buffer.m_allocator.m_next_free);
			if ((uint32)buffer.m_allocator.m_num_freed != 0) {
				struct fixed_list_node_pointers *next_next_free = buffer.m_allocator.m_next_free->prev;
				new_node->value = reaction;
				buffer.m_allocator.m_next_free = next_next_free;
				buffer.m_allocator.m_num_freed = (uint32)buffer.m_allocator.m_num_freed - 1;
			} else {
				new_node->value = reaction;
				buffer.m_allocator.m_next_free = &(new_node + 1)->pointers;
			}
			buffer.m_allocator.m_size = (uint32)buffer.m_allocator.m_size + 1;
			new_node->pointers.prev = &buffer.m_end;
			new_node->pointers.next = buffer.m_end.next;
			buffer.m_end.next->prev = &new_node->pointers;
			buffer.m_end.next = &new_node->pointers;
		}
	}
	uint32 r = manager->GetRandomUInt32();
	uint32 count = ps2_remu(r, (uint32)buffer.m_allocator.m_size);
	struct fixed_list_node_pointers *itBuffer = buffer.m_end.next;
	for (uint32 ii = 0; ii < count; ii++)
		itBuffer = itBuffer->next;
	return reinterpret_cast<Node *>(itBuffer)->value;
}

// 0x1588a8 PedestrianAction::PedestrianAction
PedestrianAction::PedestrianAction(ePedestrianAction INeAction, MAreal INrTime, BehaviourPersistence ePersist, uint8 uiCount) {
  this->eAction = INeAction;
  this->rTime = INrTime;
  this->m_ePersist = ePersist;
  this->m_uiCount = uiCount;
}

