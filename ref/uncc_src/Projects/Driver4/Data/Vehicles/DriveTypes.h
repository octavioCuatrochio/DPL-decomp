// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_VEHICLES_DRIVETYPES_H
#define PROJECTS_DRIVER4_DATA_VEHICLES_DRIVETYPES_H

enum EAnimDriveType {
	eADrive_Default = 0,
	eADrive_Sedan = 1,
	eADrive_SportsCar = 2,
	eADrive_Truck = 3,
	eADrive_FWD = 4,
	eADrive_SportsBike = 5,
	eADrive_CruiserBike = 6,
	eADrive_ScooterBike = 7,
	eADrive_Boat = 8,
	eADrive_FPS = 9,
	eADrive_Passenger_Sedan = 10,
	eADrive_Passenger_SportsCar = 11,
	eADrive_Passenger_Truck = 12,
	eADrive_Passenger_FWD = 13,
	eADrive_Passenger_BSL_Sedan = 14,
	eADrive_Passenger_BSR_Sedan = 15,
	eADrive_Passenger_HardCoded = 16,
	eADrive_Passenger_Boat = 17,
	eADrive_End = 18
};

enum EVehicleDriveType {
	EVehicleDriveType_Sedan = 2,
	EVehicleDriveType_Sports = 1,
	EVehicleDriveType_Truck = 4,
	EVehicleDriveType_4WD = 3,
	EVehicleDriveType_Bike_Sports = 6,
	EVehicleDriveType_Bike_Harley = 7,
	EVehicleDriveType_Bike_Scooter = 8,
	EVehicleDriveType_Boat = 5
};

struct IDriveTypeLookup : IInterface {
	IDriveTypeLookup& operator=();
	IDriveTypeLookup();
	IDriveTypeLookup();
	/* vtable[1] */ virtual IDriveTypeLookup(IDriveTypeLookup*, int, void);
	/* vtable[2] */ virtual EVehicleDriveType GetDriveType();
	/* vtable[3] */ virtual Type GetDriveTypeProper();
	/* vtable[4] */ virtual EAnimDriveType GetAnimDriveType();
	/* vtable[5] */ virtual EAnimDriveType GetAnimDriveType();
};

extern CSingleton<CDriveTypeLookup,ESingletonType_DriveTypeLookup,ECageType_End> singleton_DriveTypeLookup;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CDriveTypeLookup virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<CDriveTypeLookup, IDriveTypeLookup>::Create();
void CDriveTypeLookup::~CDriveTypeLookup(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Vehicles_DriveTypes.cpp0Faaaa();

#endif // PROJECTS_DRIVER4_DATA_VEHICLES_DRIVETYPES_H
