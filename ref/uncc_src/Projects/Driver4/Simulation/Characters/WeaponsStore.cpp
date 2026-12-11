// STATUS: NOT STARTED

#include "WeaponsStore.h"

enum eRangeType {
	eInvalidRange = 0,
	eLinearRange = 1,
	eBlastRange = 2
};

struct SWeaponDamage {
	float m_fDamageValues[5];
	eRangeType m_eRangeType;
};

struct CWeaponsStore : IWeaponsStore {
private:
	WeaponData m_aWeapons[18];
	SWeaponDamage m_sWeaponDamageValues[18];
	CAutoPtr<IWeapon,int> m_apWeapons;
	float m_fLinearRangeLimits[5];
	float m_fBlastDamageLimits[5];
	
public:
	CWeaponsStore& operator=();
	CWeaponsStore();
	CWeaponsStore();
	/* vtable[1] */ virtual CWeaponsStore(CWeaponsStore*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual CAutoPtr<IWeapon,int> GetWeapon(EWeapons eWeapon);
	/* vtable[4] */ virtual float GetRange(EWeapons eWeapon);
	/* vtable[5] */ virtual float GetDamage(EWeapons eWeapon, float range);
	/* vtable[6] */ virtual float GetMinDeviation(EWeapons eWeapon);
	/* vtable[7] */ virtual float GetMaxDeviation(EWeapons eWeapon);
	/* vtable[8] */ virtual eWeaponAnimType GetAnimType(EWeapons eWeapon);
	/* vtable[9] */ virtual WeaponData& weaponData(EWeapons weapon);
	/* vtable[10] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore> {
	SHamsterObject_OnHeap<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore>,hamster::SHamsterObject_InCage<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore,ECageType_End> > : SHamsterObject_OnHeap<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore> {
};

struct CHamsterObject<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore>,hamster::SHamsterObject_InCage<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore,ECageType_End> > {
};

struct CSingleton<CWeaponsStore,ESingletonType_WeaponsStore,ECageType_End> : CHamsterObject<CWeaponsStore,hamster::ESingletonType,ESingletonType_WeaponsStore,IWeaponsStore,ECageType_End> {
};

struct SHamsterObject_InCage<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon> {
	SHamsterObject_InCage<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon>,hamster::SHamsterObject_InCage<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon> > : SHamsterObject_InCage<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon> {
};

struct CHamsterObject<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon> : iif_c<false,hamster::SHamsterObject_OnHeap<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon>,hamster::SHamsterObject_InCage<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon> > {
};

struct CFactory<CWeapon,EFactoryType_Weapon,ECageType_Weapon> : CHamsterObject<CWeapon,hamster::EFactoryType,EFactoryType_Weapon,IWeapon,ECageType_Weapon> {
};

__vtbl_ptr_type CWeaponsStore virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::~CWeaponsStore,
		/* .__delta2 = */ -19352
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::Initialise,
		/* .__delta2 = */ -24240
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::GetWeapon,
		/* .__delta2 = */ -19776
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::GetRange,
		/* .__delta2 = */ -18984
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::GetDamage,
		/* .__delta2 = */ -19192
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::GetMinDeviation,
		/* .__delta2 = */ -18928
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::GetMaxDeviation,
		/* .__delta2 = */ -18872
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::GetAnimType,
		/* .__delta2 = */ -19032
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::weaponData,
		/* .__delta2 = */ -19256
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeaponsStore::Step,
		/* .__delta2 = */ -18816
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CWeapon virtual table[26] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::~CWeapon,
		/* .__delta2 = */ 22392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::Initialise,
		/* .__delta2 = */ -18680
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::Shoot,
		/* .__delta2 = */ -18112
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::Reload,
		/* .__delta2 = */ -19608
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::ReloadSingleBullet,
		/* .__delta2 = */ -17952
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::CanShoot,
		/* .__delta2 = */ -18256
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::CanReload,
		/* .__delta2 = */ -18208
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::IsFireCounterZero,
		/* .__delta2 = */ -18224
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::AddClip,
		/* .__delta2 = */ -18488
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::AddAmmo,
		/* .__delta2 = */ -18376
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::SetInfiniteAmmo,
		/* .__delta2 = */ -18280
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::GetAmmo,
		/* .__delta2 = */ -17768
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::SetAmmo,
		/* .__delta2 = */ -17760
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::GetWeaponType,
		/* .__delta2 = */ -17784
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::HasInfinteAmmo,
		/* .__delta2 = */ -17560
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::Step,
		/* .__delta2 = */ -17992
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::IsAutomatic,
		/* .__delta2 = */ -17552
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::GetWeaponData,
		/* .__delta2 = */ -17536
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::totalAmmo,
		/* .__delta2 = */ 22448
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::SetTotalAmmo,
		/* .__delta2 = */ -17752
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::GetMaxAmmoCarryable,
		/* .__delta2 = */ -17648
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::GetClipSize,
		/* .__delta2 = */ -17576
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::fireCounter,
		/* .__delta2 = */ 22456
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWeapon::GetCurrentDeviation,
		/* .__delta2 = */ -17528
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CWeaponsStore,ESingletonType_WeaponsStore,ECageType_End> factory_weaponsStore;
CFactory<CWeapon,EFactoryType_Weapon,ECageType_Weapon> factory_weapons;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void CWeaponsStore::Initialise() {}

CAutoPtr<IWeapon,int> CWeaponsStore::GetWeapon(EWeapons eWeapon) {
	WeaponData *pWeapon;
	creator_function_return_type p;
	uint32 i;
}

bool CWeapon::Reload() {
	bool bReload;
	uint32 ammoWanted;
}

CWeaponsStore* CWeaponsStore::CWeaponsStore() {
	IWeaponsStore *this;
	IInterface *this;
}

creator_function_return_type hamster::CCagedObjectCreator<CWeapon, IWeapon, 22>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CWeapon::~CWeapon(int __in_chrg) {
	IWeapon *this;
	IInterface *this;
}

CWeapon* CWeapon::CWeapon(WeaponData &weaponData, uint32 totalAmmo, uint32 ammo, bool infiniteClips, int32 fireCounter) {
	IWeapon *this;
	IInterface *this;
}

CWeapon* CWeapon::CWeapon(WeaponData &weaponData, int32 totalAmmo, bool infiniteClips, int32 fireCounter) {
	IWeapon *this;
	IInterface *this;
}

uint32 CWeapon::totalAmmo() {}

int32 CWeapon::fireCounter() {}

void CWeaponsStore::~CWeaponsStore(int __in_chrg) {
	IWeaponsStore *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

WeaponData& CWeaponsStore::weaponData(EWeapons weapon) {
	unsigned int weaponDataIndex;
}

float CWeaponsStore::GetDamage(EWeapons eWeapon, float range) {
	uint32 i;
	float damage;
	float *LimitsToUse;
	uint j;
}

eWeaponAnimType CWeaponsStore::GetAnimType(EWeapons eWeapon) {
	uint32 i;
}

float CWeaponsStore::GetRange(EWeapons eWeapon) {
	uint32 i;
}

float CWeaponsStore::GetMinDeviation(EWeapons eWeapon) {
	uint32 i;
}

float CWeaponsStore::GetMaxDeviation(EWeapons eWeapon) {
	uint32 i;
}

void CWeaponsStore::Step() {}

CWeapon* CWeapon::CWeapon() {
	IWeapon *this;
	IInterface *this;
}

void CWeapon::Initialise(WeaponData *weaponDataPtr, int32 totalAmmo, bool infiniteClips, int32 fireCounter) {}

void CWeapon::AddClip(uint32 numClips) {
	uint32 maxammo;
}

void CWeapon::AddAmmo(uint32 numAmmo) {
	uint32 maxammo;
}

void CWeapon::SetInfiniteAmmo(bool infinitAmmo) {}

bool CWeapon::CanShoot() {}

bool CWeapon::IsFireCounterZero() {}

bool CWeapon::CanReload() {}

bool CWeapon::Shoot() {
	bool bShoot;
}

void CWeapon::Step() {}

bool CWeapon::ReloadSingleBullet() {
	bool bReload;
}

EWeapons CWeapon::GetWeaponType() {}

uint32 CWeapon::GetAmmo() {}

void CWeapon::SetAmmo(uint32 ammo) {}

void CWeapon::SetTotalAmmo(uint32 totalAmmo) {}

uint32 CWeapon::GetMaxAmmoCarryable() {}

uint32 CWeapon::GetClipSize() {}

bool CWeapon::HasInfinteAmmo() {}

bool CWeapon::IsAutomatic() {}

WeaponData* CWeapon::GetWeaponData() {}

float CWeapon::GetCurrentDeviation() {}

creator_function_return_type hamster::CHamsterObjectCreator<CWeaponsStore, IWeaponsStore>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_WeaponsStore.cppbmaaaa() {}
