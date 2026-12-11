// STATUS: NOT STARTED

#include "AICopCarCoordinator.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10861;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AICopCarCoordinatorBehaviourStepClass& operator*();
	AICopCarCoordinatorBehaviourStepClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AICopCarCoordinatorCopStatusClass& operator*();
	AICopCarCoordinatorCopStatusClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass, 3, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AICopCarCoordinatorCopStatusClass& operator*();
	AICopCarCoordinatorCopStatusClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<AICopCarAIClass,int>& operator*();
	CAutoPtr<AICopCarAIClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<AICopCarAIClass,int>& operator*();
	CAutoPtr<AICopCarAIClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	targetLocomotiveDataPacket& operator*();
	targetLocomotiveDataPacket* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket, 30, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	targetLocomotiveDataPacket& operator*();
	targetLocomotiveDataPacket* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AICopCarCoordinatorBehaviourClass& operator*();
	AICopCarCoordinatorBehaviourClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass, 3, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AICopCarCoordinatorBehaviourClass& operator*();
	AICopCarCoordinatorBehaviourClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct SHamsterObject_InCage<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator> {
	SHamsterObject_InCage<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass>,hamster::SHamsterObject_InCage<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator> > : SHamsterObject_InCage<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator> {
};

struct CHamsterObject<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator> : iif_c<false,hamster::SHamsterObject_OnHeap<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass>,hamster::SHamsterObject_InCage<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator> > {
};

struct CFactory<AICopCarCoordinatorClass,EFactoryType_ChaseCarCoordinator,ECageType_ChaseCarCoordinator> : CHamsterObject<AICopCarCoordinatorClass,hamster::EFactoryType,EFactoryType_ChaseCarCoordinator,AICopCarCoordinatorClass,ECageType_ChaseCarCoordinator> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CFactory<AICopCarCoordinatorClass,EFactoryType_ChaseCarCoordinator,ECageType_ChaseCarCoordinator> factoryChaseCarCoordinator;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void AICopCarCoordinatorCopStatusClass::~AICopCarCoordinatorCopStatusClass(int __in_chrg) {
	CAutoPtr<AICopCarAIClass,int> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

AICopCarCoordinatorClass* AICopCarCoordinatorClass::AICopCarCoordinatorClass() {
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
}

AICopCarCoordinatorClass* AICopCarCoordinatorClass::AICopCarCoordinatorClass(AICopCarCoordinatorBehaviourParserClass &inBehaviourParser, AISearchPathFinderCellMapClass &inAISearchMacroPathFinderCellMap, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, AICopCarCoordinatorSatelliteLibraryClass &inSatelliteLibrary, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &inPathFinderMemory) {
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
}

AICopCarCoordinatorClass* AICopCarCoordinatorClass::AICopCarCoordinatorClass(AICopCarCoordinatorBehaviourParserClass &inBehaviourParser, AISearchPathFinderCellMapClass &inAISearchMacroPathFinderCellMap, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, AICopCarCoordinatorSatelliteLibraryClass &inSatelliteLibrary, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &inPathFinderMemory, CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr) {
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	MAv4 v4TargetPosition;
	AIVector3FloatClass v3TargetPosition;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChaseTargetClass,int> *this;
}

void AICopCarCoordinatorClass::Initialise(AICopCarCoordinatorBehaviourParserClass &inBehaviourParser, AISearchPathFinderCellMapClass &inAISearchMacroPathFinderCellMap, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, AICopCarCoordinatorSatelliteLibraryClass &inSatelliteLibrary, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &inPathFinderMemory, CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr) {
	MAv4 v4TargetPosition;
	AIVector3FloatClass v3TargetPosition;
	MAreal rTargetHeading;
	targetLocomotiveDataPacket initialiserTargetLocomotiveDataPacket;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAv4ref inTargetHeadingVector;
	MAreal inTargetHeading;
	int32 count;
}

void AICopCarCoordinatorClass::~AICopCarCoordinatorClass(int __in_chrg) {
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void AICopCarCoordinatorClass::SetChaseTarget(CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr) {
	MAv4 v4TargetPosition;
	AIVector3FloatClass v3TargetPosition;
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChaseTargetClass,int> *this;
}

AICopCarCoordinatorClass& AICopCarCoordinatorClass::operator=(AICopCarCoordinatorClass &rhs) {
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
}

bool AICopCarCoordinatorClass::RegisterCop(CAutoPtr<AICopCarAIClass,int> copCarAIPtr) {
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	AICopCarCoordinatorClass *inCorrespondingCopCarCoordinatorPtr;
}

bool AICopCarCoordinatorClass::UnregisterCop(CAutoPtr<AICopCarAIClass,int> copCarAIPtr) {
	bool copFound;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

bool AICopCarCoordinatorClass::IsCopRegistered(CAutoPtr<AICopCarAIClass,int> copCarAIPtr) {
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
}

bool AICopCarCoordinatorClass::UnregisterAllCops() {
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

void AICopCarCoordinatorClass::Update() {
	targetLocomotiveDataPacket oldTargetLocomotiveData;
	MAv4 mav4TargetPosition;
	AIVector3FloatClass v3TargetPosition;
	MAreal rTargetHeading;
	MAreal rAbsTargetSpeed;
	MAv4 mav4TargetHeadingVector;
	targetLocomotiveDataPacket newTargetLocomotiveData;
	TargetTypeEnum eTargetType;
	bool ramTarget;
	bool stopNear;
	bool ramMovingTarget;
	bool newBehaviour;
	AIVector2FloatClass satelliteOffsetVector;
	AIVector3FloatClass v3SatelliteOffsetVector;
	AIVector3FloatClass pixieChaseDistanceOffsetVector;
	AIVector3FloatClass targetHeadingRelativeTargetOffsetVector;
	AIVector3FloatClass unitVectorInTargetHeadingDirection;
	AIVector3FloatClass v3AbsoluteTargetOffsetVector;
	AIVector3FloatClass v3SansPixieTargetOffsetVector;
	bool newTarget;
	AICopCarCoordinatorClass *this;
	AICopCarCoordinatorClass *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	MAreal dummy;
	MAv4 *this;
	float x;
	float y;
	float z;
	MAreal result;
	MAreal dummy;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAv4ref inTargetPosition;
	MAv4ref inTargetHeadingVector;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	uint8 convoyHeadCount;
	bool convoyIntact;
	MAreal nearestPursuersNotAtDistanceSquared;
	bool waitForMates;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAreal result;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal probabilityTestValueA;
	MAreal probabilityTestValueB;
	float strategyScoresArray[10];
	MAreal totalStrategyScores;
	AICopCarCoordinatorBehaviourStrategyEnum currentStrategyEnum;
	MAreal strategySelectorValue;
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> outBehaviourList;
	uint8 strategyTypeAsInt;
	AICopCarCoordinatorBehaviourParserClass *this;
	MAreal aggressionScore;
	MAreal obstructionScore;
	MAreal riskScore;
	AICopCarCoordinatorBehaviourParserClass *this;
	AICopCarCoordinatorBehaviourParserClass *this;
	AICopCarCoordinatorBehaviourParserClass *this;
	AICopCarCoordinatorBehaviourParserClass *this;
	uint8 strategyTypeAsInt;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AICopCarCoordinatorCopStatusClass newCoordinatorCopStatus;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	AICopCarCoordinatorBehaviourStrategyClass theBehaviourStrategyClass;
	AICopCarCoordinatorBehaviourParserClass *this;
	uint8 currentStrategyMember;
	AICopCarCoordinatorCopStatusClass newCoordinatorCopStatus;
	ChaseCarPosEnum eChaseCarPos;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	bool needToAbort;
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > k;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	ECopStatus currentCopStatus;
	AIVector3FloatClass unitVectorInTargetHeadingDirection;
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > k;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AICopCarCoordinatorSatelliteClass *this;
	fixed_list_node_pointers *ptrs;
	AICopCarCoordinatorSatelliteClass *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	fixed_list_node_pointers *ptrs;
	MAreal inTargetHeading;
	AIVector3FloatClass currentTargetPosition;
	bool convoyIntact;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > firstCopNotAtIter;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAreal inTargetHeading;
	MAv3 chaseCarPosition;
	AIVector3FloatClass v3ChaseCarPosition;
	MAv3 *this;
	float x;
	float y;
	float z;
	MAreal inTargetHeading;
	MAreal inTargetHeading;
	MAreal thrustOverride;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAv3 chaseCarPosition;
	AIVector3FloatClass v3ChaseCarPosition;
	MAv3 *this;
	float x;
	float y;
	float z;
	MAreal inThrustOverride;
	MAv4 chaseCarPosition;
	AIVector3FloatClass v3ChaseCarPosition;
	MAreal chaseCarToTargetDistanceSquared;
	MAreal cosAngleBetweenTargetHeadingAndTargetToPursuerVector;
	MAreal diffHeading;
	AIVector3FloatClass milesAway;
	MAv4 *this;
	float x;
	float y;
	float z;
	MAreal dummy;
	MAreal inTargetHeading;
	MAreal x;
	MAreal inTargetHeading;
	MAreal inTargetHeading;
	CAutoPtr<AIChasePursuerClass,int> pPursuer;
	MAv4 pursuerPosition;
	AIVector3FloatClass v3PursuerPosition;
	AIVector3FloatClass v3PursuerPositionToCurrentTargetPosition;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AICopCarCoordinatorClass::UpdateTargetCellMapState(AIVector3FloatClass &v3TargetsNewPosition, MAreal rTargetsNewHeading) {
	AIVector2FloatClass v2TargetsNewPosition;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass newTargetState;
	AISearchPathFinderCellMapPortalClass *pPortal;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalClass tempPortal;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalListClass *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	CAutoPtr<AIChaseTargetClass,int> *this;
	AISearchPathFinderCellMapPortalClass *pPortal;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass tempPortal;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalListClass *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val) {
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchPathFinderStateClass &from;
	void *place;
	AISearchPathFinderStateClass &val;
	AISearchPathFinderStateClass &rhs;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchPathFinderStateClass &from;
	void *place;
	AISearchPathFinderStateClass &val;
	AISearchPathFinderStateClass &rhs;
}

void fuz::fixed_list<AISearchPathFinderCellMapPortalClass, 16, ri::fuz_container_failure_policy>::push_back(AISearchPathFinderCellMapPortalClass &val) {
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass &val;
	fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass &from;
	fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AISearchPathFinderCellMapPortalClass &val;
	AISearchPathFinderCellMapPortalClass &_ctor_arg;
	AISearchPathFinderCellMapPortalClass &from;
	fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AISearchPathFinderCellMapPortalClass &val;
	AISearchPathFinderCellMapPortalClass &_ctor_arg;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
}

uint8 AISearchPathFinderCellMapPortalListClass::RemoveOldestPortal() {
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
}

uint8 AISearchPathFinderCellMapPortalListClass::IncrementUpperPortalIndex() {}

AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::operator=(AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> &_ctor_arg) {
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAreal AIChasePursuerClass::GetPursuerHeading() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
}

MAreal AIChasePursuerClass::GetPursuerSpeed() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	MAreal result;
}

AICopCarCoordinatorCopStatusClass* AICopCarCoordinatorCopStatusClass::AICopCarCoordinatorCopStatusClass() {
	CAutoPtr<AICopCarAIClass,int> *this;
}

AICopCarCoordinatorCopStatusClass* AICopCarCoordinatorCopStatusClass::AICopCarCoordinatorCopStatusClass(CAutoPtr<AICopCarAIClass,int> inCopCarPointer) {}

void fuz::fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket, 30, ri::fuz_container_failure_policy>::push_back(targetLocomotiveDataPacket &val) {
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	targetLocomotiveDataPacket &val;
	fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	targetLocomotiveDataPacket &from;
	fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers> *to;
	void *place;
	targetLocomotiveDataPacket &val;
	targetLocomotiveDataPacket &from;
	fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers> *to;
	void *place;
	targetLocomotiveDataPacket &val;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass, 3, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AICopCarCoordinatorCopStatusClass &val) {
	fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers> *to;
	AICopCarCoordinatorCopStatusClass &from;
	void *place;
	AICopCarCoordinatorCopStatusClass &val;
	AICopCarCoordinatorCopStatusClass &_ctor_arg;
	fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers> *to;
	AICopCarCoordinatorCopStatusClass &from;
	void *place;
	AICopCarCoordinatorCopStatusClass &val;
	AICopCarCoordinatorCopStatusClass &_ctor_arg;
}

fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy>& fuz::fixed_list<AICopCarCoordinatorCopStatusClass, 3, ri::fuz_container_failure_policy>::operator=(fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> *this;
}

fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy>& fuz::fixed_list<hamster::CAutoPtr<AICopCarAIClass, int>, 5, ri::fuz_container_failure_policy>::operator=(fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> *this;
}

creator_function_return_type hamster::CCagedObjectCreator<AICopCarCoordinatorClass, AICopCarCoordinatorClass, 14>::Create() {}

AIVector2FloatClass& AISearchPathFinderStateClass::GetPositionVector() {}

int32 AISearchPathFinderStateClass::GetRegionIndex() {}

AIVector2U32Class AISearchPathFinderStateClass::GetCellMapCoords() {
	AIVector2IntegerClassTemplate<unsigned int> *this;
}

uint8 AISearchPathFinderStateClass::GetHeightLevel() {}

uint8 AISearchPathFinderStateClass::GetHeadingDirection() {}

int8 AISearchPathFinderStateClass::GetParentTurning() {}

uint8 AISearchPathFinderStateClass::GetPortalIndex() {}

int32 HamsterRandomClass::asInt32() {}

fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy>* fuz::fixed_list<AISearchPathFinderStateClass, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> &rhs) {
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate(fixed_list_node_pointers *ptr) {
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
}

uint8 AISearchPathFinderCellMapPortalListClass::IncrementLowerPortalIndex() {}

AICopCarCoordinatorBehaviourScriptClass* AICopCarCoordinatorBehaviourScriptClass::AICopCarCoordinatorBehaviourScriptClass(AICopCarCoordinatorBehaviourScriptClass &_ctor_arg) {
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> &rhs;
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<AICopCarCoordinatorBehaviourStepClass, 6, ri::fuz_container_failure_policy>::push_back(AICopCarCoordinatorBehaviourStepClass &val) {
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AICopCarCoordinatorBehaviourStepClass &val;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AICopCarCoordinatorBehaviourStepClass &from;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AICopCarCoordinatorBehaviourStepClass &val;
	AICopCarCoordinatorBehaviourStepClass &from;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AICopCarCoordinatorBehaviourStepClass &val;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinator.cpprDaaaa() {}
