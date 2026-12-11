// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_SHOOTING_KILLKILLKILL_H
#define PROJECTS_DRIVER4_SIMULATION_SHOOTING_KILLKILLKILL_H

typedef struct {
	PHstatus result;
	PHreal intercept;
	PHreal water_intercept;
	PHint material;
	PHv3 normal;
	PHobject *hitObj;
	Instance *hitStatic;
	PHcollisionModel *model;
	PHint imodelPrimitive;
} PHLineCollisionResult;

typedef struct {
	PHobject *exclude;
	PHv3 point;
	PHv3 direction;
	PHreal length;
	PHushort lineCheck;
} PHLineCollisionParameters;

struct Ikillkillkill : IInterface {
	Ikillkillkill& operator=();
	Ikillkillkill();
	Ikillkillkill();
	/* vtable[1] */ virtual Ikillkillkill(Ikillkillkill*, int, void);
	/* vtable[2] */ virtual void Shoot();
	/* vtable[3] */ virtual bool LineCheckOnRoleType();
	/* vtable[4] */ virtual void Explosion();
	/* vtable[5] */ virtual void ShootRocket();
	/* vtable[6] */ virtual void FakeShoot();
	/* vtable[7] */ virtual float LineToCharactersCollision();
};

struct IFindRuntimeProps {
	__vtbl_ptr_type *$vf14435;
	
	IFindRuntimeProps& operator=();
	IFindRuntimeProps();
	IFindRuntimeProps();
	/* vtable[1] */ virtual IFindRuntimeProps(IFindRuntimeProps*, int, void);
	/* vtable[2] */ virtual bool AddResult();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type Ckillkillkill virtual table[9];
extern __vtbl_ptr_type FindExplodees::prop::IFindRuntimeProps virtual table[4];
extern __vtbl_ptr_type FindExplodees virtual table[4];
extern __vtbl_ptr_type prop::IFindRuntimeProps virtual table[4];
extern __vtbl_ptr_type static_inst::IFindInstances virtual table[4];
extern CSingleton<Ckillkillkill,ESingletonType_killkillkill,ECageType_End> singleton_killkillkill;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void FakeExplosionCallback(PHobject *pObj, MAv3 *position, MAreal range, MAreal strength);
void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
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
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void static_inst::IFindInstances::~IFindInstances(int __in_chrg);
void prop::IFindRuntimeProps::~IFindRuntimeProps(int __in_chrg);
void FindExplodees::~FindExplodees(int __in_chrg);
void Ckillkillkill::~Ckillkillkill(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<Ckillkillkill, Ikillkillkill>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Shooting_killkillkill.cppCIaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_SHOOTING_KILLKILLKILL_H
