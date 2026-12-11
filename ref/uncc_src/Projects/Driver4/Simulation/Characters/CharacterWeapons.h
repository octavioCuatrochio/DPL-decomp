// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CHARACTERWEAPONS_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CHARACTERWEAPONS_H

enum EWeapons {
	eWeapon_Invalid = -1,
	eWeapon70_Revolver = 0,
	eWeapon70_Glock = 1,
	eWeapon70_Magnum = 2,
	eWeapon70_Uzi = 3,
	eWeapon70_AR10 = 4,
	eWeapon70_Shotgun = 5,
	eWeapon70_GrenadeLauncher = 6,
	eWeapon00_Beretta = 7,
	eWeapon00_DesertEagle = 8,
	eWeapon00_P90 = 9,
	eWeapon00_MP7 = 10,
	eWeapon00_Styer = 11,
	eWeapon00_Bullpup = 12,
	eWeapon00_HK69 = 13,
	eWeapon00_MiniGun = 14,
	eWeapon70_Grenade = 15,
	eWeapon00_Rocket = 16,
	eWeapon70_SpeedGun = 17
};

struct IWeapon : IInterface {
	IWeapon& operator=();
	IWeapon();
	IWeapon();
	/* vtable[1] */ virtual IWeapon(IWeapon*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual bool Shoot();
	/* vtable[4] */ virtual bool Reload();
	/* vtable[5] */ virtual bool ReloadSingleBullet();
	/* vtable[6] */ virtual bool CanShoot();
	/* vtable[7] */ virtual bool CanReload();
	/* vtable[8] */ virtual bool IsFireCounterZero();
	/* vtable[9] */ virtual void AddClip();
	/* vtable[10] */ virtual void AddAmmo();
	/* vtable[11] */ virtual void SetInfiniteAmmo();
	/* vtable[12] */ virtual uint32 GetAmmo();
	/* vtable[13] */ virtual void SetAmmo();
	/* vtable[14] */ virtual EWeapons GetWeaponType();
	/* vtable[15] */ virtual bool HasInfinteAmmo();
	/* vtable[16] */ virtual void Step();
	/* vtable[17] */ virtual bool IsAutomatic();
	/* vtable[18] */ virtual WeaponData* GetWeaponData();
	/* vtable[19] */ virtual uint32 totalAmmo();
	/* vtable[20] */ virtual void SetTotalAmmo();
	/* vtable[21] */ virtual uint32 GetMaxAmmoCarryable();
	/* vtable[22] */ virtual uint32 GetClipSize();
	/* vtable[23] */ virtual int32 fireCounter();
	/* vtable[24] */ virtual float GetCurrentDeviation();
};

struct CAutoPtr<const IWeapon,int> {
	IWeapon *m_pPointer;
	
	CAutoPtr<const IWeapon,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IWeapon,int>& operator=();
	IWeapon* operator->();
	IWeapon* operator IWeapon *();
	bool operator<();
};

struct fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<IWeapon,int>& front();
	CAutoPtr<IWeapon,int>& front();
	CAutoPtr<IWeapon,int>& back();
	CAutoPtr<IWeapon,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<IWeapon,int>& operator*();
	CAutoPtr<IWeapon,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct CCharacterWeapons {
private:
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> m_weapons_list;
	CAutoPtr<IWeapon,int> m_piCurrentWeapon;
	CAutoPtr<IWeapon,int> m_piReadyToSelectWeapon;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_readyToSelectWeapon_it;
	uint32 m_SelectionRestrictions;
	
public:
	CCharacterWeapons& operator=();
	CCharacterWeapons();
	CCharacterWeapons();
	CCharacterWeapons(CCharacterWeapons*, int, void);
	void ClearAllWeapons();
	bool AddWeapon(CAutoPtr<IWeapon,int> piWeapon);
	void AddWeapon();
	void AddWeaponAmmo(EWeapons eWeaponType, uint32 numAmmo);
	void RemoveWeapon();
	void RemoveSpecificWeapon(EWeapons eWeaponType);
	uint32 GetWeaponAmmo(EWeapons eWeaponType);
	EWeapons ToggleWeapon(bool reverse);
	bool CheckWeaponPriority(EWeapons eWeapon);
	bool SetBestWeapon(bool allowAllWeapons);
	bool SelectWeapon();
	void HolsterWeapon();
	bool CheckWeaponChange();
	EWeapons GetWeaponType();
	EWeapons GetNextWeaponType();
	CAutoPtr<IWeapon,int> GetWeapon();
	CAutoPtr<const IWeapon,int> GetToggledWeapon();
	bool Shoot();
	bool Reload();
	uint32 GetSelectionRestrictions();
	void SetSelectionRestrictions(uint32 restrictions);
	uint32 GetNumWeapons();
	CAutoPtr<IWeapon,int> FindSpecificWeapon(EWeapons eWeaponType);
private:
	IWeapon* HaveWeapon(EWeapons eWeapon);
	bool GunAvailable(CAutoPtr<const IWeapon,int> piWeapon);
};

extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CCharacterWeapons::~CCharacterWeapons(int __in_chrg);
fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __upper_bound<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, hamster::CAutoPtr<IWeapon, int>, SWeaponPriority, int>(fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, CAutoPtr<IWeapon,int> &__val, SWeaponPriority __comp);
reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > > find<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >, hamster::CAutoPtr<IWeapon, int> >(reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > __first, reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > __last, CAutoPtr<IWeapon,int> &__val);
void void hamster::SHamsterDelete::operator()<IWeapon>(IWeapon *pPointer);

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CHARACTERWEAPONS_H
