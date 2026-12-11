// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLEBEHAVIOUR_INPUTMAP_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLEBEHAVIOUR_INPUTMAP_H

extern float PLAYER_STEER_START;
extern float PLAYER_STEER_DROPOFF;
extern float PAD_STEER_MAX_OUTWARD_SLEW;
extern float CVehicleBehaviour_InputMap::m_fMaxAccelerateInput;
extern bool g_DebugNitro;
extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type CVehicleBehaviour_InputMap virtual table[5];
extern float PAD_STEER_MAX_INWARD_SLEW;
extern CFactory<CVehicleBehaviour_InputMap,EFactoryType_VehicleBehaviour_InputMap,ECageType_InputMaps> factory_vehicleBehaviour_InputMap;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool g_bdisablePlayerInput;
extern bool g_bPlayerHandbrake;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

void CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput>::Step();
CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CVehicleBehaviour_InputMap::~CVehicleBehaviour_InputMap(int __in_chrg);
MAreal GetExitSpeed();
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CVehicleBehaviour_InputMap, IVehicleBehaviour_InputMap, 27>::Create();
void ri_detail::singleton::delete_all();
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleBehaviour_InputMap.cpp0laaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLEBEHAVIOUR_INPUTMAP_H
