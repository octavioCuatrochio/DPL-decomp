// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_SOFTSAVES_SOFTSAVE_H
#define PROJECTS_DRIVER4_LIFE_SOFTSAVES_SOFTSAVE_H

struct SWeapons {
	int m_weapon;
	uint32 m_ammo;
};

struct SCharacterSoftSaveState {
	MAm4 m_matrix;
	float m_fHealth;
	float m_fVulnerability;
	int m_iPersonality;
	int m_iWeapon;
	int32 m_money;
	bool m_bAddToFelonyManager;
	bool m_bDoNotUseIdleAnims;
	int m_numWeapons;
	SWeapons m_weapons[20];
	float m_characterFelony[2];
	
	SCharacterSoftSaveState& operator=();
	SCharacterSoftSaveState();
	SCharacterSoftSaveState();
	void SetState(CAutoPtr<CLifeInstance_Character,int> pMICharacter);
	void SaveState(CAutoPtr<CLifeInstance_Character,int> pMICharacter);
};

struct SVehicleSoftSaveState {
	MAm4 m_matrix;
	sCustomCar m_softSave_customCar;
	cVehicleProperties m_softSave_vehicleProps;
	sCustomCar *m_softSave_customCarPtr;
	cVehicleProperties *m_softSave_vehiclePropsPtr;
	float m_fISoftness;
	float m_fESoftness;
	float m_fIFragility;
	int m_iTintValue;
	bool m_bInvincibleTyres;
	bool m_bMustangHandling;
	bool m_bCanSmashStuff;
	eVehicleControl m_ePhysicsPriority;
	float m_vehicleFelony[2];
	
	SVehicleSoftSaveState& operator=();
	SVehicleSoftSaveState();
	SVehicleSoftSaveState();
	void SetState(CAutoPtr<CLifeInstance_Vehicle,int> pMIVehicle);
	void SaveLifeInstanceState(CAutoPtr<CLifeInstance_Vehicle,int> pMIVehicle);
	void SaveState(CAutoPtr<IVehicle,int> pVehicle);
	void SetVehicleState(CAutoPtr<IVehicle,int> pVehicle);
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern SSoftSave g_softSaveData;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_SoftSaves_SoftSave.cppRLaaaa();

#endif // PROJECTS_DRIVER4_LIFE_SOFTSAVES_SOFTSAVE_H
