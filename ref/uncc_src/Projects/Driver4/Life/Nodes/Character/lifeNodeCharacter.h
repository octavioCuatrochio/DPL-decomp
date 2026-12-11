// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_LIFENODECHARACTER_H
#define PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_LIFENODECHARACTER_H

struct CAutoPtr<const ILifeActor,int> {
	ILifeActor *m_pPointer;
	
	CAutoPtr<const ILifeActor,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const ILifeActor,int>& operator=();
	ILifeActor* operator->();
	ILifeActor* operator ILifeActor *();
	bool operator<();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	float m_extremityValueArray[2];
	float m_range;
	
public:
	Class& operator=();
	Class();
	Class();
	float* extremityValueArray();
	float extremityValue();
	float range();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void Life::Node::Character::Section::actorPathDataWithinSection(float actorPathParameter, Class &actorPath, Class &section, MAv4 &position, float &returnActorPathParameterWithinSection, MAv4 &returnActorPathPositionWithinSection, MAv4 &returnToActorPathPositionWithinSectionDirection, MAv4 &returnToActorPathPositionWithinSectionDirectionUnit, float &returnToActorPathPositionWithinSectionDistanceSquared, float &returnToActorPathPositionWithinSectionDistance, float &returnReciprocalToActorPathPositionWithinSectionDistance);
MAv4 Life::Node::Character::getActorPosition(CAutoPtr<const ILifeActor,int> actorPtr);
MAv4 Life::Node::Character::getActorPositionChangePerGameStep(CAutoPtr<const ILifeActor,int> actorPtr);
bool Life::Node::Character::getActorAlive(CAutoPtr<const ILifeActor,int> actorPtr);
CAutoPtr<const ILifeActor,int> Life::Node::Character::getClosestAliveActorPtr(CActorSetCollection &attackActorSet, MAv4 &position);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void Life::Node::Character::Section::closestActorPathDataWithinSection(Class &actorPath, Class &section, MAv4 &position, float &returnClosestActorPathParameterWithinSection, MAv4 &returnClosestActorPathPositionWithinSection, MAv4 &returnToClosestActorPathPositionWithinSectionDirection, MAv4 &returnToClosestActorPathPositionWithinSectionDirectionUnit, float &returnToClosestActorPathPositionWithinSectionDistanceSquared, float &returnToClosestActorPathPositionWithinSectionDistance, float &returnReciprocalToClosestActorPathPositionWithinSectionDistance);
void Life::Node::Character::Section::farthestActorPathDataWithinSection(Class &actorPath, Class &section, MAv4 &position, float &returnFarthestActorPathParameterWithinSection, MAv4 &returnFarthestActorPathPositionWithinSection, MAv4 &returnToFarthestActorPathPositionWithinSectionDirection, MAv4 &returnToFarthestActorPathPositionWithinSectionDirectionUnit, float &returnToFarthestActorPathPositionWithinSectionDistanceSquared, float &returnToFarthestActorPathPositionWithinSectionDistance, float &returnReciprocalToFarthestActorPathPositionWithinSectionDistance);
void Life::Node::Character::Target::get(CLifeActor_Character &targetActorCharacter, unsigned int gameStepIndex, MAv4 &returnInitialTargetPosition, MAv4 &returnTargetPositionChangePerGameStep);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Character_lifeNodeCharacter.cppkOaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_CHARACTER_LIFENODECHARACTER_H
