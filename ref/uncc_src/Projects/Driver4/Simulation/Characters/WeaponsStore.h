// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_WEAPONSSTORE_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_WEAPONSSTORE_H

struct IWeaponsStore : IInterface {
	IWeaponsStore& operator=();
	IWeaponsStore();
	IWeaponsStore();
	/* vtable[1] */ virtual IWeaponsStore(IWeaponsStore*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual CAutoPtr<IWeapon,int> GetWeapon();
	/* vtable[4] */ virtual float GetRange();
	/* vtable[5] */ virtual float GetDamage();
	/* vtable[6] */ virtual float GetMinDeviation();
	/* vtable[7] */ virtual float GetMaxDeviation();
	/* vtable[8] */ virtual eWeaponAnimType GetAnimType();
	/* vtable[9] */ virtual WeaponData& weaponData();
	/* vtable[10] */ virtual void Step();
};

struct WeaponData {
	EWeapons m_eWeapon;
	type m_gadget;
	uint32 m_clipSize;
	uint32 ammoLeft;
	eWeaponAnimType m_eWeaponAnimType;
	uint8 m_priority;
	float maxRange;
	float m_fireDelay;
	bool m_automatic;
	float m_fMinDeviation;
	float m_fMaxDeviation;
	uint32 m_maxAmmoCarryable;
};

struct CWeapon : IWeapon {
private:
	WeaponData *m_weaponData;
	uint32 m_totalAmmo;
	uint32 m_ammo;
	bool m_bInfiniteClips;
	int32 m_fireCounter;
	int32 m_accuracyCounter;
	
public:
	CWeapon& operator=();
	CWeapon();
	/* vtable[1] */ virtual CWeapon(CWeapon*, int, void);
	CWeapon();
	CWeapon();
	CWeapon();
	/* vtable[2] */ virtual void Initialise(WeaponData *weaponDataPtr, int32 totalAmmo, bool infiniteClips, int32 fireCounter);
	/* vtable[3] */ virtual bool Shoot();
	/* vtable[4] */ virtual bool Reload();
	/* vtable[5] */ virtual bool ReloadSingleBullet();
	/* vtable[6] */ virtual bool CanShoot();
	/* vtable[8] */ virtual bool IsFireCounterZero();
	/* vtable[7] */ virtual bool CanReload();
	/* vtable[9] */ virtual void AddClip(uint32 numClips);
	/* vtable[10] */ virtual void AddAmmo(uint32 numAmmo);
	/* vtable[11] */ virtual void SetInfiniteAmmo(bool infinitAmmo);
	/* vtable[12] */ virtual uint32 GetAmmo();
	/* vtable[13] */ virtual void SetAmmo(uint32 ammo);
	/* vtable[20] */ virtual void SetTotalAmmo(uint32 totalAmmo);
	/* vtable[21] */ virtual uint32 GetMaxAmmoCarryable();
	/* vtable[22] */ virtual uint32 GetClipSize();
	/* vtable[14] */ virtual EWeapons GetWeaponType();
	/* vtable[15] */ virtual bool HasInfinteAmmo();
	/* vtable[16] */ virtual void Step();
	/* vtable[17] */ virtual bool IsAutomatic();
	/* vtable[18] */ virtual WeaponData* GetWeaponData();
	/* vtable[24] */ virtual float GetCurrentDeviation();
	/* vtable[19] */ virtual uint32 totalAmmo();
	/* vtable[23] */ virtual int32 fireCounter();
};

extern __vtbl_ptr_type CWeaponsStore virtual table[12];
extern __vtbl_ptr_type CWeapon virtual table[26];
extern CSingleton<CWeaponsStore,ESingletonType_WeaponsStore,ECageType_End> factory_weaponsStore;
extern CFactory<CWeapon,EFactoryType_Weapon,ECageType_Weapon> factory_weapons;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CCagedObjectCreator<CWeapon, IWeapon, 22>::Create();
void CWeapon::~CWeapon(int __in_chrg);
void CWeaponsStore::~CWeaponsStore(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CWeaponsStore, IWeaponsStore>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_WeaponsStore.cppbmaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_WEAPONSSTORE_H
