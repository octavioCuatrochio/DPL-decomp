// STATUS: NOT STARTED

#include "CollisionWatchList.h"

struct SHamsterObject_OnHeap<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList> {
	SHamsterObject_OnHeap<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList>,hamster::SHamsterObject_InCage<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList,ECageType_End> > : SHamsterObject_OnHeap<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList> {
};

struct CHamsterObject<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList>,hamster::SHamsterObject_InCage<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList,ECageType_End> > {
};

struct CSingleton<CCollisionWatchList,ESingletonType_CollisionWatchList,ECageType_End> : CHamsterObject<CCollisionWatchList,hamster::ESingletonType,ESingletonType_CollisionWatchList,CCollisionWatchList,ECageType_End> {
};

CSingleton<CCollisionWatchList,ESingletonType_CollisionWatchList,ECageType_End> singleton_collisionWatchList;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CCollisionWatchList::AddCollision(PHbaseObj *pObject, PHbaseObj *pObject2, PHv3 *v3Impulse, ECollisionWatchType eType) {
	SCollisionInfo collisionInfo;
	PHbaseObj *pPHobject;
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	MAv3 *this;
	MAv3 &v;
	MAv3 *this;
	MAreal result;
	MAv3 dummy;
	MAv3 *this;
	MAv3 &v;
	MAv3 *this;
	MAreal result;
	MAv3 dummy;
}

void CCollisionWatchList::RegisterPhysicsWatch(CAutoPtr<IWatchPhysicsObject,int> pWatch) {
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CCollisionWatchList::Initialise() {}

void CCollisionWatchList::Step() {}

void CCollisionWatchList::UnRegisterPhysicsWatch(CAutoPtr<IWatchPhysicsObject,int> pWatch) {}

creator_function_return_type hamster::CHamsterObjectCreator<CCollisionWatchList, CCollisionWatchList>::Create() {}

void fuz::fixed_list<hamster::CAutoPtr<IWatchPhysicsObject, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<IWatchPhysicsObject,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<IWatchPhysicsObject,int> &rhs;
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_CollisionWatchList.cpp8Laaaa() {}
