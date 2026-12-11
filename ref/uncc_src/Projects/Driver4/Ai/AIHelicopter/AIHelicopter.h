// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIHELICOPTER_AIHELICOPTER_H
#define PROJECTS_DRIVER4_AI_AIHELICOPTER_AIHELICOPTER_H

struct CAutoPtr<const CCharacter,int> {
	CCharacter *m_pPointer;
	
	CAutoPtr<const CCharacter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CCharacter,int>& operator=();
	CCharacter* operator->();
	CCharacter* operator CCharacter *();
	bool operator<();
};

enum EHelicopterType {
	Police = 0,
	Goon = 1
};

struct AIHelicopterClass : IMovingObject, IObjectGetSFX, ICallbackReceiver {
	PI_HANDLE helicopter_model_handle;
	PI_HANDLE mainrotor_model_handle;
	PI_HANDLE tailrotor_model_handle;
	Handle m_helicopter_prop_handle;
	Handle m_helicopter_mainRotor_prop_handle;
	Handle m_helicopter_TailRotor_prop_handle;
	CWeapon m_Weapon;
	HamsterRandomClass m_randomNumberGenerator;
	MAv4 m_v4Position;
	MAv4 m_v4DesiredPosition;
	MAv4 m_v4PositionSnappedToRoad;
	MAv4 m_v4Velocity;
	MAv4 m_v4DesiredVelocity;
	MAv4 m_v4Tangent;
	MAv4 m_v4Normal;
	MAv4 m_v4Binormal;
	MAv4 m_v4Heading;
	MAv3 m_v3Size;
	MAreal m_rXAxisRoll;
	MAreal m_rZAxisRoll;
	MAreal m_rWobble_X;
	MAreal m_rWobble_Y;
	MAreal m_rWobble_Z;
	MAreal m_rDesiredHeading;
	EHelicopterType m_eHelicopterType;
	CAutoPtr<CParticleEffectManager,int> m_pParticleEffectManager;
	PARTICLE_EFFECT_HANDLE m_hEngineSmoke;
	PARTICLE_EFFECT_HANDLE m_hDustEffect;
	MAreal m_rDamage;
	MAreal rMainRotorAngle;
	MAreal rTailRotorAngle;
private:
	MAreal rHelicopterWobbleHeight;
	MAreal rHelicopterWobbleDamage;
	MAreal m_rFallenTurned;
	MAreal m_rDamageScale;
	MAreal m_rFallenSoFar;
	bool m_bDestroyable;
	bool m_bCanShoot;
	bool m_bDestroyed;
	bool m_bFallingFromSky;
	bool m_bPreviousUpdateWasHelicopterOnlySpline;
	CAutoPtr<const IVehicleSpecification,int> m_piVehicleSpecification;
	int32 m_i32Tint;
public:
	uint16 m_ui16FireTimer;
	uint8 m_ui8BurstFireCount;
private:
	int32 m_BURST_DELAY_TIME_MEAN;
	int32 m_BURST_DELAY_TIME_VARIANCE;
	int16 m_RELOAD_TIME;
	MAreal m_WEAPON_ACCURACY;
	bool bSpotLightTargetValid;
	MAv4 v4SpotLightTargetPosition;
	uint8 ui8GroundHeightCounter;
	MAreal rDustEffectGroundHeight;
	
public:
	AIHelicopterClass& operator=();
	AIHelicopterClass();
private:
	/* vtable[2] */ virtual eVehiclePriority SFXRenderingPriority();
public:
	AIHelicopterClass();
	/* vtable[1] */ virtual AIHelicopterClass(AIHelicopterClass*, int, void);
	void AIHelicopterInitialise(MAv4ref inPosition, MAv4ref inVelocity, MAreal inHeading, bool isGoonHelicopter, bool bHelicopterOnlySpline, bool bIsLanded, bool bDestroyable);
	/* vtable[5] */ virtual bool OnRuntimePropCollision(Handle handle, RuntimeInstSmashData &smash_data, void *pData);
private:
	void SetRotorPositions();
	MAv4 GetHelicopterGroundPosition();
	bool ClearShot(CAutoPtr<const CCharacter,int> &pTargetCharacter);
	void KillMe();
public:
	MAm4 GetCurrentMainRotorMatrix();
	MAm4 GetCurrentTailRotorMatrix();
	MAm4 GetWeaponMatrix(MAv4 v4DirectionUnit);
	MAm4 GetCurrentEngineSmokeMatrix();
	MAv4 GetMainRotorOffset();
	MAv4 GetTailRotorOffset();
	MAv4 GetWeaponOffset();
	MAv4 GetSpotlightOffset();
	MAv4 GetEngineSmokeOffset();
	MAreal GetLowestZFromPivot();
	PHobject* GetPhysicsObject();
	void StepHelicopterWeapon();
	bool IsDestroyed();
	void SetHelicopterVulnerability(MAreal rVulnerability);
	void UpdateHelicopterMotion();
	void UpdateDamage();
	void ShootAtFelon(CAutoPtr<const CCharacter,int> &pTargetCharacter);
	MAv4 GetTargetablePosition();
	MAreal GetHealth();
	float GetScale();
	bool IsAggressiveToPlayer();
	void NotifyTargeted(CAutoPtr<const CCharacter,int> pCCharacter);
	CAutoPtr<const IVehicleSpecification,int> GetVehicleSpecificationPtr();
	void SetVehicleSpecificationPtr(CAutoPtr<const IVehicleSpecification,int> inVehicleSpecification);
	int32 GetTint();
	void SetTint(int32 inTint);
	/* vtable[3] */ virtual MAv4 GetPosition();
	void SetPosition(MAv4ref inPosition);
	MAv4 GetTangent();
	void SetTangent(MAv4ref inTangent);
	MAv4 GetNormal();
	void SetNormal(MAv4ref inNormal);
	MAv4 GetBinormal();
	void SetBinormal(MAv4ref inBinormal);
	/* vtable[8] */ virtual MAv4 GetVelocity();
	void SetVelocity(MAv4ref inVelocity);
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[5] */ virtual MAreal GetHeading();
	void SetHeading(MAreal inHeading);
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	void SetDesiredPosition(MAv4 newPosition);
	void SetDesiredVelocity(MAv4 newVelocity);
	void SetDesiredHeading(MAreal rNewHeading);
	void SetXAxisRoll(MAreal rInXAxisRoll);
	void SetZAxisRoll(MAreal rInZAxisRoll);
	MAreal GetXAxisRoll();
	MAreal GetZAxisRoll();
	MAv4 GetDesiredPosition();
	MAv4 GetDesiredVelocity();
	MAreal GetDesiredSpeed();
	MAreal GetDesiredHeading();
	void SetPositionSnappedToRoad(MAv4 position);
	MAv4 GetPositionSnappedToRoad();
	MAreal GetDamage();
	void SetHelicopterFlyHeight();
	void SetLandingAltitude(MAreal rFlyAtHeight);
	void SetDestroyable(bool bDestroyable);
	bool GetDestroyable();
	void FallFromSky();
	bool CanShoot();
	void SetCanShoot(bool bCanShoot);
	bool GetPreviousUpdateWasHelicopterOnlySpline();
	MAv4 GetSpotLightPosition();
	MAreal GroundHeightCheck(MAv4 v4CheckPosition);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
};

struct RuntimeInstSmashData : SmashBase {
	Handle m_rtprop_handle;
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type AIHelicopterClass::prop::ICallbackReceiver virtual table[8];
extern __vtbl_ptr_type AIHelicopterClass virtual table[15];
extern __vtbl_ptr_type AIHelicopterClass::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type prop::ICallbackReceiver virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<AIHelicopterClass,EFactoryType_Helicopter,ECageType_Helicopter> factoryHelicopter;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AIHelicopterClass::~AIHelicopterClass(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment);
void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment);
void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment);
void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment);
void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container);
void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<AIHelicopterClass, AIHelicopterClass, 19>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_AIHelicopter_AIHelicopter.cppbJaaaa();

#endif // PROJECTS_DRIVER4_AI_AIHELICOPTER_AIHELICOPTER_H
