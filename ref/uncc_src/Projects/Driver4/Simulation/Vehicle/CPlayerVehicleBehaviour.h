// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_VEHICLE_CPLAYERVEHICLEBEHAVIOUR_H
#define PROJECTS_DRIVER4_SIMULATION_VEHICLE_CPLAYERVEHICLEBEHAVIOUR_H

typedef CAutoPtr<IVehicle,int> CVehicleManipulator;

struct IVehicleBehaviour_InputMap : IInterface {
	IVehicleBehaviour_InputMap& operator=();
	IVehicleBehaviour_InputMap();
	IVehicleBehaviour_InputMap();
	/* vtable[1] */ virtual IVehicleBehaviour_InputMap(IVehicleBehaviour_InputMap*, int, void);
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void Initialise();
};

struct CAutoPtr<IVehicleBehaviour_InputMap,int> {
	IVehicleBehaviour_InputMap *m_pPointer;
	
	CAutoPtr<IVehicleBehaviour_InputMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleBehaviour_InputMap,int>& operator=();
	IVehicleBehaviour_InputMap* operator->();
	IVehicleBehaviour_InputMap* operator IVehicleBehaviour_InputMap *();
	bool operator<();
};

extern CFactory<CPlayerVehicleBehaviour,EFactoryType_PlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> factory_playerVehicleBehaviour;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CPlayerVehicleBehaviour virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CCagedObjectCreator<CPlayerVehicleBehaviour, IPlayerVehicleBehaviour, 24>::Create();
void CPlayerVehicleBehaviour::~CPlayerVehicleBehaviour(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IVehicleBehaviour_InputMap>(IVehicleBehaviour_InputMap *pPointer);
void void hamster::SHamsterDelete::operator()<IInputMap>(IInputMap *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Vehicle_CPlayerVehicleBehaviour.cpp7Aaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_VEHICLE_CPLAYERVEHICLEBEHAVIOUR_H
