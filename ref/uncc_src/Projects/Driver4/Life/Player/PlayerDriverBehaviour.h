// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_PLAYER_PLAYERDRIVERBEHAVIOUR_H
#define PROJECTS_DRIVER4_LIFE_PLAYER_PLAYERDRIVERBEHAVIOUR_H

// warning: multiple differing types with the same name (size not equal)
struct Input {
private:
	CAutoPtr<const Input_impl,int> input_;
	bool was_pressed_;
	
public:
	Input& operator=();
	Input();
	Input();
	bool IsPressed();
	bool WasPressed();
	bool JustPressed();
	bool JustReleased();
	float GetValue();
	void Update();
};

struct CAutoPtr<CCharacterWeapons,int> {
	CCharacterWeapons *m_pPointer;
	
	CAutoPtr<CCharacterWeapons,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CCharacterWeapons,int>& operator=();
	CCharacterWeapons* operator->();
	CCharacterWeapons* operator CCharacterWeapons *();
	bool operator<();
};

struct IPlayerVehicleBehaviour : IInterface {
	IPlayerVehicleBehaviour& operator=();
	IPlayerVehicleBehaviour();
	IPlayerVehicleBehaviour();
	/* vtable[1] */ virtual IPlayerVehicleBehaviour(IPlayerVehicleBehaviour*, int, void);
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void Initialise();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type attractor::Nearest<SAttractorCharacterSnapToLocation> virtual table[4];
extern __vtbl_ptr_type CPlayerDriverBehaviour::IUserCommand virtual table[4];
extern __vtbl_ptr_type CPlayerDriverBehaviour::ICharacterObserver virtual table[4];
extern __vtbl_ptr_type CPlayerDriverBehaviour virtual table[19];
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CPlayerDriverBehaviour,EFactoryType_PlayerDriverBehaviour,ECageType_End> factory_playerDriverBehaviour;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CPlayerDriverBehaviour::~CPlayerDriverBehaviour(int __in_chrg);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
ContiguousActionArray<EInputAction_Character_Walk_BackForward,EInputAction_Simulation_End,ESingletonType_InputManager_Simulation>* __t21ContiguousActionArray312EInputAction6612EInputAction85Q27hamster14ESingletonType116();
ContiguousActionArray<EInputAction_Vehicle_Accelerate,EInputAction_Character_Shoot,ESingletonType_InputManager_Simulation>* __t21ContiguousActionArray312EInputAction3912EInputAction83Q27hamster14ESingletonType116();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void attractor::Nearest<SAttractorCharacterSnapToLocation>::~Nearest(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<IPlayerVehicleBehaviour>(IPlayerVehicleBehaviour *pPointer);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddSpeedDependentWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<CPlayerDriverBehaviour, IPlayerDriverBehaviour>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Player_PlayerDriverBehaviour.cppuAaaaa();

#endif // PROJECTS_DRIVER4_LIFE_PLAYER_PLAYERDRIVERBEHAVIOUR_H
