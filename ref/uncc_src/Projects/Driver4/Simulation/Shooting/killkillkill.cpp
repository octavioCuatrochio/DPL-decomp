// STATUS: NOT STARTED

#include "killkillkill.h"

typedef void (*PHpostCollisionCB)(/* parameters unknown */);

typedef struct {
	float initialVelocity;
	float explosionImpulseScale;
	float proximity;
	float explosionRange;
	int32 detonationTimer;
} BallisticsInfo;

struct CAutoPtr<const BallisticsInfo,int> {
	BallisticsInfo *m_pPointer;
	
	CAutoPtr<const BallisticsInfo,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const BallisticsInfo,int>& operator=();
	BallisticsInfo* operator->();
	BallisticsInfo* operator BallisticsInfo *();
	bool operator<();
};

struct Explodee {
	RuntimeInstRef m_instance_ref;
	Handle m_rtprop;
	MAreal m_distance_sq;
	bool m_is_rtprop;
};

typedef fixed_vector<Explodee,200,ri::fuz_container_failure_policy> TExplodees;

struct fixed_vector<Explodee,200,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1200];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<Explodee,200,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Explodee& at();
	Explodee& at();
	Explodee& operator[]();
	Explodee& operator[]();
	Explodee* begin();
	Explodee* begin();
	Explodee* end();
	Explodee* end();
	reverse_iterator<Explodee *> rbegin();
	reverse_iterator<const Explodee *> rbegin();
	reverse_iterator<Explodee *> rend();
	reverse_iterator<const Explodee *> rend();
	Explodee& front();
	Explodee& front();
	Explodee& back();
	Explodee& back();
	void push_back();
	void pop_back();
	fixed_vector<Explodee,200,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Explodee* erase();
	Explodee* erase();
	void clear();
	Explodee* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Explodee* typed_array();
	Explodee* typed_array();
	Explodee* indexed_pointer();
	Explodee* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct FindExplodees : IFindInstances, IFindRuntimeProps {
	TExplodees m_instances;
	
	FindExplodees& operator=();
	FindExplodees();
	FindExplodees();
	/* vtable[1] */ virtual FindExplodees(FindExplodees*, int, void);
	/* vtable[2] */ virtual bool AddResult(Handle rtprop_handle, MAreal dist_sq);
	/* vtable[2] */ virtual bool AddResult();
};

struct Ckillkillkill : Ikillkillkill {
private:
	HamsterRandomClass m_piRandomNumberGenerator;
	
public:
	Ckillkillkill& operator=();
	Ckillkillkill();
	/* vtable[1] */ virtual Ckillkillkill(Ckillkillkill*, int, void);
	Ckillkillkill();
private:
	/* vtable[2] */ virtual void Shoot(MAv4 from, MAv4 realDirection, CAutoPtr<IWeapon,int> piWeapon, CAutoPtr<ICharacter,int> ignore, float fAngularDeviation, CAutoPtr<const BallisticsInfo,int> info);
	/* vtable[3] */ virtual bool LineCheckOnRoleType(MAv4 from, MAv4 direction, MAv4 &positionHit, float distanceToCheckFor, EWeapons weapon, CAutoPtr<ICharacter,int> ignore, ECharacterRoles RoleToCheck);
	void BulletImpactFX(MAv3 &where, PHLineCollisionResult &checkResult, PHLineCollisionParameters &checkparams);
	/* vtable[4] */ virtual void Explosion(MAv3 position, float explosionImpulseScale, float explosionRange, EWeapons weapontype, tCSfxExplosionType explosiontype, CAutoPtr<const IVehicle,int> pIgnoreVehicle);
	/* vtable[6] */ virtual void FakeShoot(MAv4 from, MAv4 realDirection, EWeapons weapon, CAutoPtr<const ICharacter,int> ignore);
	void ShootEffects(EWeapons weapon, CAutoPtr<ICharacter,int> p_character, MAv4 vecBulletStart, MAv4 vecBulletEnd, bool bFatTracers);
	/* vtable[7] */ virtual float LineToCharactersCollision(MAv4 from, MAv4 to, CAutoPtr<ICharacter,int> p_ignore);
	void ShootOneBulletShot(MAv4 from, MAv4 direction, EWeapons weapon, CAutoPtr<ICharacter,int> ignore, CAutoPtr<const BallisticsInfo,int> info, bool bCreateBlood, bool bFatTracers);
	float HitCharacter(MAv4 from, MAv4 direction, CAutoPtr<const ICharacter,int> character, bool generousAiming, bool &wasHitInHead);
	void ShootGrenade(MAv4 from, MAv4 velocity);
	/* vtable[5] */ virtual void ShootRocket(MAv4ref from, MAv4 velocity, CAutoPtr<ICharacter,int> charIgnore, CAutoPtr<IVehicle,int> vehIgnore);
	void FakeShot(MAv4 from, MAv4 direction, EWeapons weapon);
};

struct SHamsterObject_OnHeap<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill> {
	SHamsterObject_OnHeap<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill>,hamster::SHamsterObject_InCage<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill,ECageType_End> > : SHamsterObject_OnHeap<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill> {
};

struct CHamsterObject<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill>,hamster::SHamsterObject_InCage<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill,ECageType_End> > {
};

struct CSingleton<Ckillkillkill,ESingletonType_killkillkill,ECageType_End> : CHamsterObject<Ckillkillkill,hamster::ESingletonType,ESingletonType_killkillkill,Ikillkillkill,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type Ckillkillkill virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::~Ckillkillkill,
		/* .__delta2 = */ 25232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::Shoot,
		/* .__delta2 = */ 11288
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::LineCheckOnRoleType,
		/* .__delta2 = */ 23736
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::Explosion,
		/* .__delta2 = */ 18488
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::ShootRocket,
		/* .__delta2 = */ 25280
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::FakeShoot,
		/* .__delta2 = */ 9728
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Ckillkillkill::LineToCharactersCollision,
		/* .__delta2 = */ 22432
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type FindExplodees::prop::IFindRuntimeProps virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &FindExplodees::~FindExplodees,
		/* .__delta2 = */ 27232
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &FindExplodees::AddResult,
		/* .__delta2 = */ 27704
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type FindExplodees virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FindExplodees::~FindExplodees,
		/* .__delta2 = */ 27232
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FindExplodees::AddResult,
		/* .__delta2 = */ 27384
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type prop::IFindRuntimeProps virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::IFindRuntimeProps::~IFindRuntimeProps,
		/* .__delta2 = */ 27184
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type static_inst::IFindInstances virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &static_inst::IFindInstances::~IFindInstances,
		/* .__delta2 = */ 27136
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<Ckillkillkill,ESingletonType_killkillkill,ECageType_End> singleton_killkillkill;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

void Ckillkillkill::FakeShoot(MAv4 from, MAv4 realDirection, EWeapons weapon, CAutoPtr<const ICharacter,int> ignore) {
	MAv4 direction;
	int numBulletThings;
	int bulletThing;
	float rx;
	float ry;
	float rz;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

void Ckillkillkill::FakeShot(MAv4 from, MAv4 direction, EWeapons weapon) {
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	MAv3 vecInter3;
	MAv3 where;
	MAreal dummy;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	MAv3 vecInter3;
	MAreal dummy;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void Ckillkillkill::Shoot(MAv4 from, MAv4 realDirection, CAutoPtr<IWeapon,int> piWeapon, CAutoPtr<ICharacter,int> ignore, float fAngularDeviation, CAutoPtr<const BallisticsInfo,int> info) {
	MAv4 direction;
	MAv4 vecShooterVelocity;
	EWeapons weapon;
	uint32 uiBloodMask;
	int numBulletThings;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	float rUp;
	float rRight;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	int bulletThing;
	float rx;
	float ry;
	float rz;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

void Ckillkillkill::ShootOneBulletShot(MAv4 from, MAv4 direction, EWeapons weapon, CAutoPtr<ICharacter,int> ignore, CAutoPtr<const BallisticsInfo,int> info, bool bCreateBlood, bool bFatTracers) {
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	ICharacter *hitCharacter;
	float hitCharacterDistance;
	bool hitCharacterHeadShot;
	bool b_NoBulletHoles;
	bool b_smashprop;
	CAutoPtr<const IVehicle,int> ignoreVehicle;
	IWeaponsStore *pi_WeaponStore;
	float range;
	CCharacterManager *p_iCharacterManager;
	ECharacterRoles characterRole;
	CAutoPtr<IVehicle,int> piHitVehicle;
	MAv3 vecInter3;
	MAv3 where;
	float seaHeight;
	bool bBulletHitWater;
	MAv4 splashPos;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *p;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> &lhs;
	bool wasHitInHead;
	bool bIgnore;
	float distance;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> &rcpToCopy;
	CAutoPtr<ICharacter,int> &from;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	MAint callbackdata;
	MAreal dummy;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAm4 m4Transform;
	float angle;
	EHitSide side;
	ICharacter *pToCopy;
	ICharacter *from;
	ICharacter *p;
	ICharacter *from;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal dummy;
	MAreal dummy;
	float t;
	MAv3 v3splashPos;
	MAv2 v2splashPos;
	float fWaterHeight;
	MAreal s;
	MAreal dummy;
	CVSfxBulletImpact *pPuff;
	MAv4 *this;
	MAreal dummy;
	RuntimeInstRef inst_ref;
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	uint32_t inst_index;
	float fakeMom;
	StaticInstSmashData smash_data;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv4 pos;
	STerrainInformation *terrain_info;
	MAv4 *this;
	RuntimeInstRef inst_ref;
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	uint32_t inst_index;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	MAv3 v3Temp;
	void *precallbackdata;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 v4where;
	MAm4 m4Transform;
	ICharacter *pToCopy;
	ICharacter *from;
	ICharacter *p;
	ICharacter *from;
	MAreal damageThroughVehicle;
	ICharacter *pToCopy;
	ICharacter *from;
	ICharacter *p;
	ICharacter *from;
	CollisionInstance inst;
	float fakeMom;
	SmashBase smash_data;
	MAreal dummy;
	uint128_t t2;
	uint128_t t1;
	MAv3 impulse;
	float fakeMass;
	MAreal s;
	MAreal dummy;
}

void Ckillkillkill::BulletImpactFX(MAv3 &where, PHLineCollisionResult &checkResult, PHLineCollisionParameters &checkparams) {
	bool bKickDust;
	CVSfxBulletImpact *pPuff;
	MAv3 where2;
	MAreal dummy;
	MAv3 *this;
	MAm4 matDust;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
}

void Ckillkillkill::Explosion(MAv3 position, float explosionImpulseScale, float explosionRange, EWeapons weapontype, tCSfxExplosionType explosiontype, CAutoPtr<const IVehicle,int> pIgnoreVehicle) {
	DynamicLightSettings light_settings;
	CCharacterManager *p_iCharacterManager;
	ECharacterRoles characterRole;
	FindExplodees explodees;
	MAv3 &rhs;
	MAv3 &rhs;
	MAv3 &rhs;
	MAv4 mav4position;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	CVSfxExplosion *explosionFx;
	CSfx3dDebris *p3ddebris;
	CSfx3dDebris *this;
	float fPosY;
	float fPosZ;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *p;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *this;
	MAv3 dummy;
	MAreal result;
	float strength;
	MAreal dummy;
	CAutoPtr<ICharacter,int> *this;
	Explodee *i;
	size_t index;
	MAv4 relative_position;
	float fakeMom;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	uint128_t t1;
	uint128_t t2;
	Handle prop_handle;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	StaticInstSmashData smash_data;
	uint128_t t1;
	uint128_t t2;
	RuntimeInstSmashData smash_data;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<IVehicle,int> vehicles[8];
	uint nvehicles;
	uint i;
	MAv4 diff;
	MAv4 *this;
	MAreal result;
	MAv4 carpos;
	MAreal dummy;
	CSfx3dDebris *p3ddebris;
	MAv4 *this;
	CSfx3dDebris *this;
	float fPosY;
	float fPosZ;
	float fDirY;
	float fDirZ;
	size_t size;
}

float Ckillkillkill::HitCharacter(MAv4 from, MAv4 direction, CAutoPtr<const ICharacter,int> character, bool generousAiming, bool &wasHitInHead) {
	MAv4 PedCentre;
	float distance;
	MAv4 CloseDisplacement;
	float HeightDiff;
	float HorizontalDiff;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	float fHeadDepth;
	float fHeadHeight;
	float fCharacterHeight;
	float fCharacterRadius;
	float HeightDiff;
	float HorizontalDiff;
	MAreal s;
}

void Ckillkillkill::ShootGrenade(MAv4 from, MAv4 velocity) {
	SCreateGrenade frag;
}

float Ckillkillkill::LineToCharactersCollision(MAv4 from, MAv4 to, CAutoPtr<ICharacter,int> p_ignore) {
	float fDistance;
	bool bHeadShotRef;
	MAv4 vecMin;
	MAv4 vecMax;
	CCharacterManager *p_iCharacterManager;
	ECharacterRoles characterRole;
	int i;
	MAint i;
	MAint i;
	MAint i;
	MAreal x;
	MAreal y;
	MAint i;
	MAint i;
	MAint i;
	MAreal x;
	MAreal y;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *p;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> &lhs;
	MAv4 vecChar;
	CAutoPtr<ICharacter,int> *this;
	MAv4 *this;
	float fDist;
	CAutoPtr<ICharacter,int> &rcpToCopy;
	CAutoPtr<ICharacter,int> &from;
}

void FakeExplosionCallback(PHobject *pObj, MAv3 *position, MAreal range, MAreal strength) {
	MAv3 dir;
	MAreal dist;
	MAv3 impulse;
	MAv3 &rhs;
	MAv3 *this;
	MAv3 &v;
	MAv3 *this;
	MAreal result;
	MAv3 dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	PHpostCollisionCB callBack;
	PHcollisionFrameInfo cfInfo;
	uint128_t t1;
	uint128_t t2;
	MAm3 result;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	MAm3 result;
}

bool Ckillkillkill::LineCheckOnRoleType(MAv4 from, MAv4 direction, MAv4 &positionHit, float distanceToCheckFor, EWeapons weapon, CAutoPtr<ICharacter,int> ignore, ECharacterRoles RoleToCheck) {
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	ICharacter *hitCharacter;
	float hitCharacterDistance;
	CAutoPtr<const IVehicle,int> ignoreVehicle;
	float range;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	MAv3 vecInter3;
	CAutoPtr<ICharacter,int> *p;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> &lhs;
	bool wasHitInHead;
	bool bIgnore;
	float distance;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> &rcpToCopy;
	CAutoPtr<ICharacter,int> &from;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	MAint callbackdata;
	MAreal dummy;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
}

Physical* fragment::Physical::Physical(Physical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val) {
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Physical &val;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Physical &from;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	Physical &val;
	Physical &from;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	Physical &val;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

NonPhysical* fragment::NonPhysical::NonPhysical(NonPhysical &_ctor_arg) {
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment) {
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
}

StaticNonPhysical* fragment::StaticNonPhysical::StaticNonPhysical(StaticNonPhysical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment) {
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val) {
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment) {
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val) {
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &val;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment) {
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val) {
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &val;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment) {
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val) {
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &val;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment) {
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void static_inst::IFindInstances::~IFindInstances(int __in_chrg) {}

void prop::IFindRuntimeProps::~IFindRuntimeProps(int __in_chrg) {}

void FindExplodees::~FindExplodees(int __in_chrg) {
	size_t size;
	IFindInstances *this;
	int __in_chrg;
}

bool FindExplodees::AddResult(RuntimeInstRef inst_ref, MAreal dist_sq) {
	fixed_vector<Explodee,200,ri::fuz_container_failure_policy> *this;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Explodee explodee;
	size_t index;
}

bool FindExplodees::AddResult(Handle rtprop_handle, MAreal dist_sq) {
	Explodee explodee;
	fixed_vector<Explodee,200,ri::fuz_container_failure_policy> *this;
	size_t index;
}

Ckillkillkill* Ckillkillkill::Ckillkillkill() {
	Ikillkillkill *this;
	IInterface *this;
}

void Ckillkillkill::~Ckillkillkill(int __in_chrg) {
	Ikillkillkill *this;
	IInterface *this;
}

void Ckillkillkill::ShootRocket(MAv4ref from, MAv4 velocity, CAutoPtr<ICharacter,int> charIgnore, CAutoPtr<IVehicle,int> vehIgnore) {
	SCreateRocket frag;
	MAreal result;
}

void Ckillkillkill::ShootEffects(EWeapons weapon, CAutoPtr<ICharacter,int> p_character, MAv4 vecBulletStart, MAv4 vecBulletEnd, bool bFatTracers) {
	MAm4 matCharacter;
}

creator_function_return_type hamster::CHamsterObjectCreator<Ckillkillkill, Ikillkillkill>::Create() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Shooting_killkillkill.cppCIaaaa() {}
