// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_MANAGER_CHARACTER_AIMANAGERCHARACTER_H
#define PROJECTS_DRIVER4_AI_MANAGER_CHARACTER_AIMANAGERCHARACTER_H

struct AIVirtualCharacterClass {
private:
	ECharacterType m_eCharacterType;
	
public:
	AIVirtualCharacterClass& operator=();
	AIVirtualCharacterClass();
	AIVirtualCharacterClass();
	AIVirtualCharacterClass();
	bool operator==();
	void AIVirtualCharacterInitialise();
	ECharacterType GetCharacterType();
	void SetCharacterType();
};

struct CAutoPtr<AIVehicleClass,int> {
	AIVehicleClass *m_pPointer;
	
	CAutoPtr<AIVehicleClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIVehicleClass,int>& operator=();
	AIVehicleClass* operator->();
	AIVehicleClass* operator AIVehicleClass *();
	bool operator<();
};

struct AIManagerCharacterClass : ResidentAreaDependantInterface {
private:
	CAutoPtr<ICharacter,int> m_characterAutoPtr;
	AIVirtualCharacterClass m_VirtualCharacter;
	CAutoPtr<AIVehicleClass,int> m_AIVehicleAutoPtr;
	bool m_goingToGetOut;
	float m_timeToGetOut;
	
public:
	AIManagerCharacterClass& operator=();
	AIManagerCharacterClass();
	AIManagerCharacterClass();
	/* vtable[1] */ virtual AIManagerCharacterClass(AIManagerCharacterClass*, int, void);
	bool AIManagerCharacterInitialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, bool goingToGetOut, float timeToGetOut, ECharacterType characterType);
	void release();
	bool operator==(AIManagerCharacterClass &rhs);
	CAutoPtr<ICharacter,int> AIManagerCharacterCharacterAutoPtr();
	AIVirtualCharacterClass GetVirtualCharacter();
	CAutoPtr<const AIVehicleClass,int> GetAIVehicleAutoPtr();
	void SetAIVehicleAutoPtr(CAutoPtr<AIVehicleClass,int> inAIVehicleAutoPtr);
	bool AIManagerCharacterGoingToGetOut();
	float AIManagerCharacterTimeToGetOut();
	void AIManagerCharacterDecrementTimeToGetOut(float timeSinceLastAIManagerCharacterDecrementTimeToGetOut);
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
	bool Devirtualise();
};

struct CAutoPtr<const AIVehicleClass,int> {
	AIVehicleClass *m_pPointer;
	
	CAutoPtr<const AIVehicleClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const AIVehicleClass,int>& operator=();
	AIVehicleClass* operator->();
	AIVehicleClass* operator AIVehicleClass *();
	bool operator<();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type AIManagerCharacterClass virtual table[5];
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void AIManagerCharacterClass::~AIManagerCharacterClass(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Manager_Character_AIManagerCharacter.cppwyaaaa();

#endif // PROJECTS_DRIVER4_AI_MANAGER_CHARACTER_AIMANAGERCHARACTER_H
