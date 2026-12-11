// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_CLIFEPLAYER_H
#define PROJECTS_DRIVER4_LIFE_CLIFEPLAYER_H

struct IGetShootingCoordinates : IInterface {
	IGetShootingCoordinates& operator=();
	IGetShootingCoordinates();
	IGetShootingCoordinates();
	/* vtable[1] */ virtual IGetShootingCoordinates(IGetShootingCoordinates*, int, void);
	/* vtable[2] */ virtual MAv4 GetShootingPosition();
	/* vtable[3] */ virtual MAv4 GetShootingDirection();
};

struct CAutoPtr<const IGetShootingCoordinates,int> {
	IGetShootingCoordinates *m_pPointer;
	
	CAutoPtr<const IGetShootingCoordinates,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IGetShootingCoordinates,int>& operator=();
	IGetShootingCoordinates* operator->();
	IGetShootingCoordinates* operator IGetShootingCoordinates *();
	bool operator<();
};

struct IPlayerDriverBehaviour : IInterface {
	IPlayerDriverBehaviour& operator=();
	IPlayerDriverBehaviour();
	IPlayerDriverBehaviour();
	/* vtable[1] */ virtual IPlayerDriverBehaviour(IPlayerDriverBehaviour*, int, void);
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void Reset();
	/* vtable[4] */ virtual CAutoPtr<IPlayerDriverBehaviour,int> Initialise();
	/* vtable[5] */ virtual void GetCameraData();
	/* vtable[6] */ virtual bool DrawReticule();
	/* vtable[7] */ virtual bool CheckReticuleLOS();
	/* vtable[8] */ virtual float GetLockTransparency();
	/* vtable[9] */ virtual CAutoPtr<ICharacter,int> GetCharacter();
	/* vtable[10] */ virtual CAutoPtr<IWeapon,int> GetSelectedWeapon();
	/* vtable[11] */ virtual CAutoPtr<CCharacterWeapons,int> GetGunBelt();
	/* vtable[12] */ virtual bool HasShotRecently();
	/* vtable[13] */ virtual void AddAllWeapons();
	/* vtable[14] */ virtual void InvalidateTarget();
	/* vtable[15] */ virtual bool IsFreeAiming();
	/* vtable[16] */ virtual MAm4 GetFreeAimMatrix();
	/* vtable[17] */ virtual void PlayerIsStuck();
};

struct CAutoPtr<ILifeInstance_Character,int> {
	ILifeInstance_Character *m_pPointer;
	
	CAutoPtr<ILifeInstance_Character,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeInstance_Character,int>& operator=();
	ILifeInstance_Character* operator->();
	ILifeInstance_Character* operator ILifeInstance_Character *();
	bool operator<();
};

struct CAutoPtr<IPlayerDriverBehaviour,int> {
	IPlayerDriverBehaviour *m_pPointer;
	
	CAutoPtr<IPlayerDriverBehaviour,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IPlayerDriverBehaviour,int>& operator=();
	IPlayerDriverBehaviour* operator->();
	IPlayerDriverBehaviour* operator IPlayerDriverBehaviour *();
	bool operator<();
};

struct CAutoPtr<ILifePlayer,int> {
	ILifePlayer *m_pPointer;
	
	CAutoPtr<ILifePlayer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifePlayer,int>& operator=();
	ILifePlayer* operator->();
	ILifePlayer* operator ILifePlayer *();
	bool operator<();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern list_entry<LifePlayerCreationEvent> fuz_detail::event::list_entry<LifePlayerCreationEvent>::end;
extern __vtbl_ptr_type CLifePlayer virtual table[27];
extern CFactory<CLifePlayer,EFactoryType_LifePlayer,ECageType_End> factory_lifePlayer;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CLifePlayer::~CLifePlayer(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CHamsterObjectCreator<CLifePlayer, ILifePlayer>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void void hamster::SHamsterDelete::operator()<IPlayerDriverBehaviour>(IPlayerDriverBehaviour *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_CLifePlayer.cppuwaaaa();

#endif // PROJECTS_DRIVER4_LIFE_CLIFEPLAYER_H
