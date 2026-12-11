// STATUS: NOT STARTED

#include "CLifeActor_Character.h"

typedef fixed_vector<AI::Collider::Class,64,ri::fuz_container_failure_policy> AIColliderVectorClass;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > PositionCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > PositionChangePerGameStepCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ConstrainPositionChangeCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > PhysicsObjectTypesCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > HeadingCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > HeadingChangePerGameStepCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > CrouchCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > StrafeAndWeaponDrawnCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ShootIfWeaponDrawnCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > MeleeCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > WeaponDrawnCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > VehiclePtrCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > VehicleDoorCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > TargetPositionCallBackIterator;
typedef fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > TargetInaccuracyCallBackIterator;

struct SHamsterObject_InCage<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large> {
	SHamsterObject_InCage<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large> > : SHamsterObject_InCage<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large> {
};

struct CHamsterObject<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large> > {
};

struct CFactory<CLifeActor_Character,EFactoryType_LifeActor_Character,ECageType_LifeSystemActors_Large> : CHamsterObject<CLifeActor_Character,hamster::EFactoryType,EFactoryType_LifeActor_Character,ILifeActor,ECageType_LifeSystemActors_Large> {
};

struct fixed_vector<AI::Collider::Class,64,ri::fuz_container_failure_policy> {
private:
	a8 m_array[192];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AI::Collider::Class,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Class& at();
	Class& at();
	Class& operator[]();
	Class& operator[]();
	Class* begin();
	Class* begin();
	Class* end();
	Class* end();
	reverse_iterator<AI::Collider::Class *> rbegin();
	reverse_iterator<const AI::Collider::Class *> rbegin();
	reverse_iterator<AI::Collider::Class *> rend();
	reverse_iterator<const AI::Collider::Class *> rend();
	Class& front();
	Class& front();
	Class& back();
	Class& back();
	void push_back();
	void pop_back();
	fixed_vector<AI::Collider::Class,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Class* erase();
	Class* erase();
	void clear();
	Class* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Class* typed_array();
	Class* typed_array();
	Class* indexed_pointer();
	Class* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::PositionCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::PositionChangePerGameStepCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::ConstrainPositionChangeCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::PhysicsObjectTypesCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::HeadingCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::HeadingChangePerGameStepCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::CrouchCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::ShootIfWeaponDrawnCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::MeleeCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::WeaponDrawnCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::VehiclePtrCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::VehicleDoorCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::TargetPositionCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<Life::Actor::Character::TargetInaccuracyCallBackClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& operator*();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeActor_Character::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::~CLifeActor_Character,
		/* .__delta2 = */ 3048
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::Update,
		/* .__delta2 = */ 6952
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::Render,
		/* .__delta2 = */ 5160
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Character virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::~CLifeActor_Character,
		/* .__delta2 = */ 3048
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::Initialise,
		/* .__delta2 = */ 4152
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::GetUID,
		/* .__delta2 = */ 5152
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::CreateInstance,
		/* .__delta2 = */ 5376
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::Create,
		/* .__delta2 = */ 5968
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::Delete,
		/* .__delta2 = */ 13456
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::hamsterFactoryType,
		/* .__delta2 = */ 5144
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::QueryInterface,
		/* .__delta2 = */ 6696
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Character::QueryInterface,
		/* .__delta2 = */ 6824
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CLifeActor_Character,EFactoryType_LifeActor_Character,ECageType_LifeSystemActors_Large> factory_lifeActor_character;
AIColliderVectorClass Life::Actor::Character::AIColliderVector;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CLifeActor_Character* CLifeActor_Character::CLifeActor_Character() {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::~CLifeActor_Character(int __in_chrg) {
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
	ILifeActor *from;
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

CAutoPtr<ILifeActor,int> CLifeActor_Character::Initialise(CAutoPtr<CLifePropertyStream,int> piProperties, unsigned int nActorReference, uint64 uid, SLifeDataObjects *pDataObjects) {
	int nFlags;
	CAutoPtr<ILifeActor,int> vehicleLifeActorPtr;
	MAv2 pos;
	bool bIsPresent;
	int weaponProperty;
	float healthProperty;
	ILifeActor *p;
	ILifeActor *p;
	MAv4 startPosition;
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
	ILifeActor *from;
	int type;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	CAutoPtr<CLifeEventData,int> *this;
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
	ILifeActor *from;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
	ILifeActor *from;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_Character::CreateInstance() {
	CAutoPtr<ILifeInstance,int> piLI;
	CWeapon weaponToHandIn;
	creator_function_return_type p;
	ILifeInstance_Character *result;
	ILifeInstance_Vehicle *result;
	ILifeInstance_Character *p;
	ISpoolableMissionObject *from;
}

bool CLifeActor_Character::Create() {}

bool CLifeActor_Character::CreateAtSafePositionNearPoint(MAv4 point, float heading) {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Character::QueryInterface(EActorInterface eInterface) {
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Character::QueryInterface(EActorInterface eInterface) {
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
	ILifeInstance_Character *p;
}

int CLifeActor_Character::Update() {
	EPhysicsObjectTypes physicsObjectTypes;
	ECollisionType collisionType;
	bool desiredMove;
	CAutoPtr<CLifeActor_Vehicle,int> vehiclePtr;
	MAv4 playersPosition;
	bool isIncapacitated;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_Character *this;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<ILifeInstance_Vehicle,int> beforeStepInstanceVehiclePtr;
	CAutoPtr<ILifeInstance_Vehicle,int> afterStepInstanceVehiclePtr;
	MAv4 afterStepPosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAv4 positionAfterStep;
	MAv2 positionChange2d;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv2 result;
}

void CLifeActor_Character::pushPositionCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> positionCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	PositionCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushPositionChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> positionChangePerGameStepCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	PositionChangePerGameStepCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushConstrainPositionChangeCallBackPtr(CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> constrainPositionChangeCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	ConstrainPositionChangeCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushPhysicsObjectTypesCallBackPtr(CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> physicsObjectTypesCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	PhysicsObjectTypesCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushHeadingCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> headingCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	HeadingCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> headingChangePerGameStepCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	HeadingChangePerGameStepCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushCrouchCallBackPtr(CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> crouchCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	CrouchCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushStrafeAndWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> strafeAndWeaponDrawnCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	StrafeAndWeaponDrawnCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushShootIfWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> shootIfWeaponDrawnCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	ShootIfWeaponDrawnCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushMeleeCallBackPtr(CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> meleeCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	MeleeCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> weaponDrawnCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	WeaponDrawnCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushVehiclePtrCallBackPtr(CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> vehiclePtrCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	VehiclePtrCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushVehicleDoorCallBackPtr(CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> vehicleDoorCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	VehicleDoorCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushTargetPositionCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> targetPositionCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	TargetPositionCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void CLifeActor_Character::pushTargetInaccuracyCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> targetInaccuracyCallBackPtr) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	TargetInaccuracyCallBackIterator i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
}

bool CLifeActor_Character::RequestSpooledCharacterAtNewLocation(MAv4 position, float heading) {
	MAv2 twoDimensionalPositionNew;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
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

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

EFactoryType CLifeActor_Character::hamsterFactoryType() {}

bool CLifeActor_Character::IsDriving() {}

uint64 CLifeActor_Character::GetUID() {}

CAutoPtr<const ILifeInstance_Character,int> CLifeActor_Character::lifeInstance_CharacterPtr() {}

CAutoPtr<ILifeInstance_Character,int> CLifeActor_Character::lifeInstance_CharacterPtr() {}

void CLifeActor_Character::Render() {}

unsigned int CLifeActor_Character::initialGameStepIndex() {}

MAv4& CLifeActor_Character::initialPosition() {}

MAv4 CLifeActor_Character::positionChangePerGameStep() {}

bool CLifeActor_Character::constrainPositionChange() {}

float CLifeActor_Character::initialHeading() {}

float CLifeActor_Character::headingChangePerGameStep() {}

void Life::Actor::Character::step() {
	size_t size;
}

AIColliderVectorClass& Life::Actor::Character::getAIColliderVector() {}

bool Life::Actor::Character::addAIColliderPossible() {}

void Life::Actor::Character::addAICollider(Class &AICollider) {
	Class &val;
	Class &from;
}

CAutoPtr<CTarget,int> CLifeActor_Character::GetActualTarget() {}

void CLifeActor_Character::Delete() {
	CLifeActor_Character *pToCopy;
	CLifeActor_Character *from;
	CLifeActor_Character *p;
}

MAv4 CLifeActor_Character::GetTargettablePosition() {}

MAreal CLifeActor_Character::GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType) {}

bool CLifeActor_Character::HasATail() {}

MAv4 CLifeActor_Character::position(unsigned int gameStepIndex) {}

unsigned int CLifeActor_Character::numberOfGameStepsUntilUpdate() {}

CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> CLifeActor_Character::positionCallBackPtr() {}

void CLifeActor_Character::removePositionCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> positionCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> CLifeActor_Character::positionChangePerGameStepCallBackPtr() {}

void CLifeActor_Character::removePositionChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> positionChangePerGameStepCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> CLifeActor_Character::constrainPositionChangeCallBackPtr() {}

void CLifeActor_Character::removeConstrainPositionChangeCallBackPtr(CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> constrainPositionChangeCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> CLifeActor_Character::physicsObjectTypesCallBackPtr() {}

void CLifeActor_Character::removePhysicsObjectTypesCallBackPtr(CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> physicsObjectTypesCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> CLifeActor_Character::headingCallBackPtr() {}

void CLifeActor_Character::removeHeadingCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> headingCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> CLifeActor_Character::headingChangePerGameStepCallBackPtr() {}

void CLifeActor_Character::removeHeadingChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> headingChangePerGameStepCallBackPtr) {}

float CLifeActor_Character::heading(unsigned int gameStepIndex) {}

bool CLifeActor_Character::crouch() {}

CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> CLifeActor_Character::crouchCallBackPtr() {}

void CLifeActor_Character::removeCrouchCallBackPtr(CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> crouchCallBackPtr) {}

bool CLifeActor_Character::cowerIfCrouched() {}

bool CLifeActor_Character::strafeAndWeaponDrawn() {}

CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> CLifeActor_Character::strafeAndWeaponDrawnCallBackPtr() {}

void CLifeActor_Character::removeStrafeAndWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> strafeAndWeaponDrawnCallBackPtr) {}

CWeapon CLifeActor_Character::weapon() {
	CWeapon *this;
	IWeapon *this;
	IInterface *this;
}

bool CLifeActor_Character::shootIfWeaponDrawn() {}

bool CLifeActor_Character::melee() {}

bool CLifeActor_Character::weaponDrawn() {}

bool CLifeActor_Character::isReloading() {}

PHobject* CLifeActor_Character::floorPHObjectPtr() {}

bool CLifeActor_Character::standingOnMissionTruck() {}

bool CLifeActor_Character::inVehicle() {}

CAutoPtr<IVehicle,int> CLifeActor_Character::IVehiclePtr() {}

CAutoPtr<ILifeInstance_Vehicle,int> CLifeActor_Character::instanceVehiclePtr() {}

CAutoPtr<CLifeActor_Vehicle,int> CLifeActor_Character::actorVehiclePtr() {}

void CLifeActor_Character::setActorVehiclePtr(CAutoPtr<CLifeActor_Vehicle,int> vehiclePtr) {}

CAutoPtr<const IVehicle,int> CLifeActor_Character::enteringIVehiclePtr() {}

EVehicleDoor CLifeActor_Character::vehicleDoor() {}

MAv4 CLifeActor_Character::targetPosition() {}

bool CLifeActor_Character::PlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot, bool startNow) {}

void CLifeActor_Character::KillMissionAnimations() {}

eMissionAnimationPlayingState CLifeActor_Character::IsPlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot) {}

bool CLifeActor_Character::arrested() {}

float CLifeActor_Character::health() {}

void CLifeActor_Character::setVulnerability(MAreal vulnerability) {}

void CLifeActor_Character::setHealth(float health) {}

float CLifeActor_Character::speed(Enum AICharacterSpeed) {}

float CLifeActor_Character::walkSpeed() {}

float CLifeActor_Character::runSpeed() {}

float CLifeActor_Character::dashSpeed() {}

float CLifeActor_Character::strafeSpeed() {}

void CLifeActor_Character::DealWtihPlayerCollision(MAv4 &PlayersLocation, MAv4 &CharactersLocation, MAv4 &PositionChange) {
	float CharacterWidth;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
}

CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> CLifeActor_Character::shootIfWeaponDrawnCallBackPtr() {}

void CLifeActor_Character::removeShootIfWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> shootIfWeaponDrawnCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> CLifeActor_Character::meleeCallBackPtr() {}

void CLifeActor_Character::removeMeleeCallBackPtr(CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> meleeCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> CLifeActor_Character::weaponDrawnCallBackPtr() {}

void CLifeActor_Character::removeWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> weaponDrawnCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> CLifeActor_Character::vehiclePtrCallBackPtr() {}

void CLifeActor_Character::removeVehiclePtrCallBackPtr(CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> vehiclePtrCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> CLifeActor_Character::vehicleDoorCallBackPtr() {}

void CLifeActor_Character::removeVehicleDoorCallBackPtr(CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> vehicleDoorCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> CLifeActor_Character::targetPositionCallBackPtr() {}

void CLifeActor_Character::removeTargetPositionCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> targetPositionCallBackPtr) {}

void CLifeActor_Character::removeTargetInaccuracyCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> targetInaccuracyCallBackPtr) {}

CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> CLifeActor_Character::targetInaccuracyCallBackPtr() {}

EDriverEmbarkationState CLifeActor_Character::GetEmbarkationState() {}

bool CLifeActor_Character::IsExitingMissionTruck() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Character, ILifeActor, 32>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PositionCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PositionChangePerGameStepCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::ConstrainPositionChangeCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PhysicsObjectTypesCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::HeadingCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::HeadingChangePerGameStepCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::CrouchCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::ShootIfWeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::MeleeCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::WeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::VehiclePtrCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::VehicleDoorCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::TargetPositionCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::TargetInaccuracyCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_CLifeActor_Character.cppWsaaaa() {}
