// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_VEHICLEINTERACTION_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_VEHICLEINTERACTION_H

enum EVehicleDoor {
	EVehicleDoor_Bad = -3,
	EVehicleDoor_Undef = -2,
	EVehicleDoor_None = -1,
	EVehicleDoor_FrontLeft = 0,
	EVehicleDoor_FrontRight = 1,
	EVehicleDoor_MiddleLeft = 2,
	EVehicleDoor_MiddleRight = 3,
	EVehicleDoor_SideBackLeft = 4,
	EVehicleDoor_SideBackRight = 5,
	EVehicleDoor_BackLeft = 6,
	EVehicleDoor_BackRight = 7,
	EVehicleDoor_Boat = 8,
	EVehicleDoor_Left = 0,
	EVehicleDoor_Right = 1,
	EVehicleDoor_RearLeft = 2,
	EVehicleDoor_RearRight = 3
};

struct CAutoPtr<const IVehicle,int> {
	IVehicle *m_pPointer;
	
	CAutoPtr<const IVehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IVehicle,int>& operator=();
	IVehicle* operator->();
	IVehicle* operator IVehicle *();
	bool operator<();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

Type VerifyVehicleDriveType(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr);
MAv4 getSideStandVehicleSpacePosition(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor);
MAq getSideStandVehicleSpaceOrientation(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor);
MAv4 getSeatVehicleSpacePosition(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor);
MAv4 getDoorAnimStartVehicleSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor);
MAv4 getSideStandWorldSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor);
MAv4 getDoorAnimStartVehicleSpacePositionByVehicleClass(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor, bool bDoor);
MAv4 getDoorAnimStartVehicleSpacePositionByVehicleClass(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor);
MAv2* getDoorAnimAimSpaceBounds(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor);
void GetDoorAnimStartPosition(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, bool bDoor, MAv4 &worldPosition);
bool IgnoreDoorOpen(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, float &doorPosition, ePartSubType &doorPart, float doorOpenPosition);
bool HasSeatAtDoor(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor vehicleDoor);
bool NoStaticCollisionsBetweenPoints(MAv4 &startPos, MAv4 &attemptPos);
bool FindSafeTeleportPosition(MAv4 &startPos);
MAv4 getDoorAnimStartVehicleSpacePosition(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor, bool bDoor);
MAv4 getDoorAnimStartWorldSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor);
MAv4 getSideStandVehicleSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor);
MAv4 getDoorAnimStartWorldSpacePositionByVehicleClass(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor);
float getDoorAnimStartVehicleSpaceHeading();
float getDoorAnimStartWorldSpaceHeading(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor);
void GetSeatedOffset(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAv4 &offset);
void GetSeatedOffset(CAutoPtr<const IVehicleSpecification,int> vehiclePtr, MAm4ref vehicleMatrix, EVehicleDoor door, MAv4 &offset);
void GetSideStandingOffset(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAv4 &offset);
void GetSideStandingOrientationOffset(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAq &offset);
ePartSubType DoorToDoorPart(EVehicleDoor door);

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_VEHICLEINTERACTION_H
