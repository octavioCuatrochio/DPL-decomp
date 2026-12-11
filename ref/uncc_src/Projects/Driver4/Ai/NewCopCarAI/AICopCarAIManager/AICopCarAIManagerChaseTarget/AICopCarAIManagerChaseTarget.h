// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGERCHASETARGET_AICOPCARAIMANAGERCHASETARGET_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGERCHASETARGET_AICOPCARAIMANAGERCHASETARGET_H

struct AIChaseTargetClass {
private:
	CAutoPtr<const CCharacter,int> m_piTargetCharacter;
	CAutoPtr<const IMovingObject,int> m_piTargetMovingObject;
	MAv4 m_vec4TargetPosition;
	TargetTypeEnum eTargetType;
	MAreal m_rAttractionStrength;
	uint8 m_ui8BehaviourFlags;
	
public:
	AIChaseTargetClass& operator=();
	AIChaseTargetClass();
	AIChaseTargetClass();
	AIChaseTargetClass();
	AIChaseTargetClass();
	AIChaseTargetClass();
	TargetTypeEnum GetTargetType();
	CAutoPtr<const CCharacter,int> GetTargetCharacter();
	void SetTargetCharacter();
	CAutoPtr<const IMovingObject,int> GetTargetMovingObject();
	void SetTargetMovingObject();
	void SetTargetPosition();
	MAreal GetTargetHeading();
	MAv4 GetTargetHeadingVector();
	MAreal GetTargetSpeed();
	MAv4 GetTargetVelocity();
	MAv4 GetTargetPosition();
	MAreal GetAttractionStrength();
	void SetAttractionStrength();
	bool GetBehaviourFlag();
	void SetBehaviourFlag();
	void InvalidateTarget();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CFactory<AIChaseTargetClass,EFactoryType_ChaseTarget,ECageType_ChaseTarget> factoryChaseTarget;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
creator_function_return_type hamster::CCagedObjectCreator<AIChaseTargetClass, AIChaseTargetClass, 15>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseTarget_AICopCarAIManagerChaseTarget.cpp2Aaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGERCHASETARGET_AICOPCARAIMANAGERCHASETARGET_H
