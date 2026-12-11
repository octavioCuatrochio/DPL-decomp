// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_PHYSICS_SOURCE_PHYSICS_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_PHYSICS_SOURCE_PHYSICS_H

struct Id3phys : IPhysics_HamsterBypass {
	Id3phys& operator=();
	Id3phys();
	Id3phys();
	/* vtable[1] */ virtual Id3phys(Id3phys*, int, void);
	/* vtable[3] */ virtual void Initialise();
	/* vtable[4] */ virtual void update(Id3phys*, int, void);
};

extern SPhysicsMaterialData g_PhysicsMaterial[66];
extern CSingleton<Cd3phys,ESingletonType_d3phys,ECageType_End> singleton_d3phys;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type Cd3phys virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

void PostCollisionCallbackHandler(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, PHv3 *impulse);
void MaterialCallback(PHint nIndex, PHmaterialData *materialDataOut);
creator_function_return_type hamster::CHamsterObjectCreator<Cd3phys, Id3phys>::Create();
void Cd3phys::~Cd3phys(int __in_chrg);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Physics_source_physics.cppMyaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_PHYSICS_SOURCE_PHYSICS_H
