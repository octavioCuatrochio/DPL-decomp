// STATUS: NOT STARTED

#include "AIFelonySystemPatrolVehicle.h"

struct SHamsterObject_InCage<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle> {
	SHamsterObject_InCage<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass>,hamster::SHamsterObject_InCage<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle> > : SHamsterObject_InCage<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle> {
};

struct CHamsterObject<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle> : iif_c<false,hamster::SHamsterObject_OnHeap<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass>,hamster::SHamsterObject_InCage<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle> > {
};

struct CFactory<AIFelonySystemPatrolVehicleClass,EFactoryType_PatrolVehicle,ECageType_PatrolVehicle> : CHamsterObject<AIFelonySystemPatrolVehicleClass,hamster::EFactoryType,EFactoryType_PatrolVehicle,AIFelonySystemPatrolVehicleClass,ECageType_PatrolVehicle> {
};

CFactory<AIFelonySystemPatrolVehicleClass,EFactoryType_PatrolVehicle,ECageType_PatrolVehicle> factoryPatrolVehicle;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void AIFelonySystemPatrolVehicleClass::~AIFelonySystemPatrolVehicleClass(int __in_chrg) {}

creator_function_return_type hamster::CCagedObjectCreator<AIFelonySystemPatrolVehicleClass, AIFelonySystemPatrolVehicleClass, 21>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolVehicle_AIFelonySystemPatrolVehicle.cppEEaaaa() {}
