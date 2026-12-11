// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_ACTORWATCHES_COLLISION_LIFENODE_COLLISIONWATCH_H
#define PROJECTS_DRIVER4_LIFE_NODES_ACTORWATCHES_COLLISION_LIFENODE_COLLISIONWATCH_H

struct QueryGameInterface<IGetPhysicsObject> : IGetPhysicsObject, IQueryActorInterface {
};

struct SCollisionInfo {
	PHbaseObj *pObject;
	PHv3 vImpulse;
	float fForce;
	ECollisionWatchType eType;
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type CLifeNode_CollisionWatch::IWatchPhysicsObject virtual table[5];
extern __vtbl_ptr_type CLifeNode_CollisionWatch virtual table[19];
extern CFactory<CLifeNode_CollisionWatch,EFactoryType_LifeNode_CollisionWatch,ECageType_MissionNodes_Small> factorytype_lifenode_CollisionWatch;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CLifeNode_CollisionWatch::~CLifeNode_CollisionWatch(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CollisionWatch, ILifeNode, 38>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Collision_LifeNode_CollisionWatch.cpp2Oaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_ACTORWATCHES_COLLISION_LIFENODE_COLLISIONWATCH_H
