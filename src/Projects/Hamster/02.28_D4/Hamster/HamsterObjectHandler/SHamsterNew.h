// STATUS: PORTED (allocation size is the PC sizeof) untested: 0x3c8928 (reviewed vs asm)
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SHamsterNew.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/SHamsterNew.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b4658 hamster::SHamsterNew<CCharacterManager>::New
struct CCharacterManager *hamster__SHamsterNew_CCharacterManager___New() {
	// PS2: __builtin_new(0xb48) (PC: sizeof), the inlined CCharacterManager ctor: empty containers,
	// m_piRandomNumberGenerator.seed(0x1e22b), then the (out-of-line) CCharEnterExitManager ctor.
	CCharacterManager *p = (CCharacterManager *)__builtin_new((unsigned int)sizeof(CCharacterManager));
	// seed runs before the member ctor CCharEnterExitManager(); the implicit CCharacterManager ctor below
	// default-initialises the (trivial) random generator, so the seeded state is kept.
	p->m_piRandomNumberGenerator.seed(0x1e22b);
	new ((void *)p) CCharacterManager;   // vptr + CCharEnterExitManager() (0x3b4708)
	for (int i = 0; i < 6; i++) {
		p->m_characterContainers[i].m_size = 0;
	}
	fixed_list_node_pointers *end = &p->m_createdCharacters.m_end;
	p->m_createdCharacters.m_end.prev = end;
	p->m_createdCharacters.m_end.next = end;
	p->m_createdCharacters.m_allocator.m_next_free = (fixed_list_node_pointers *)&p->m_createdCharacters.m_allocator.m_array[0];
	p->m_freeCharacters.m_size = 0;
	p->m_createdCharacters.m_allocator.m_num_freed = 0;
	p->m_createdCharacters.m_allocator.m_size = 0;
	return p;
}

// 0x3c8928 hamster::SHamsterNew<CFramework_PS2>::New
struct CFramework_PS2 *hamster__SHamsterNew_CFramework_PS2___New() {
	// PS2: __builtin_new(0x1c) (PC: sizeof); the IFramework / CFramework_PS2 ctors are inlined (vtable stores)
	CFramework_PS2 *p = new (__builtin_new((unsigned int)sizeof(CFramework_PS2))) CFramework_PS2;
	_7hamster_g_aSingletons[0xf] = hamster__CreateObject(EObjectType_HamsterInitialisation);
	p->m_piHamsterInitialisationData.m_pPointer = (struct IInterface *)_7hamster_g_aSingletons[0xf];
	p->m_bForceQuit = false;
	return p;
}

// 0x3cbf40 hamster::SHamsterNew<CTowTruck>::New
struct CTowTruck *hamster__SHamsterNew_CTowTruck___New() {
	// PS2: __builtin_new(0x48) (PC: sizeof), IVehicle() (out of line), then the inlined CTowTruck ctor
	CTowTruck *p = new (__builtin_new((unsigned int)sizeof(CTowTruck))) CTowTruck;   // IVehicle() 0x3cc348
	p->m_CBHandle.pChain = nullptr;
	return p;
}

// 0x3cc008 hamster::SHamsterNew<CTank>::New
struct CTank *hamster__SHamsterNew_CTank___New() {
	// PS2: __builtin_new(0x80) (PC: sizeof), IVehicle() (out of line), then the inlined CTank ctor
	CTank *p = new (__builtin_new((unsigned int)sizeof(CTank))) CTank;   // IVehicle() 0x3cc348
	p->m_CBHandle.pChain = nullptr;
	p->m_lastpkt.rotateturret = 0.0f;
	p->m_lastpkt.liftgun = 0.0f;
	p->m_lastpkt.fire = false;
	return p;
}

