// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMCOPRADIOSAMPLEMANAGER_AIFELONYSYSTEMCOPRADIOSAMPLEMANAGER_H
#define PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMCOPRADIOSAMPLEMANAGER_AIFELONYSYSTEMCOPRADIOSAMPLEMANAGER_H

struct AIFelonySystemCopRadioEventDataClass {
private:
	uint32 m_ui32MaxTimeSinceLastEventOccurance;
	uint32 m_ui32MaxTimeSinceLastEventReportage;
	uint32 m_ui32Priority;
	
public:
	AIFelonySystemCopRadioEventDataClass& operator=();
	AIFelonySystemCopRadioEventDataClass();
	AIFelonySystemCopRadioEventDataClass();
	uint32 GetMaxTimeSinceLastEventOccurance();
	uint32 GetMaxTimeSinceLastEventReportage();
	uint32 GetPriority();
};

struct AIFelonySystemCopRadioEventStatusClass {
private:
	uint32 m_ui32TimeOfLastEventOccurance;
	uint32 m_ui32TimeOfLastEventReportage;
	
public:
	AIFelonySystemCopRadioEventStatusClass& operator=();
	AIFelonySystemCopRadioEventStatusClass();
	AIFelonySystemCopRadioEventStatusClass();
	void SetTimeOfLastEventOccurance();
	uint32 GetTimeOfLastEventOccurance();
	void SetTimeOfLastEventReportage();
	uint32 GetTimeOfLastEventReportage();
};

enum CopRadioHeadingEnum {
	E_CRH_NORTH = 0,
	E_CRH_NORTH_EAST = 1,
	E_CRH_EAST = 2,
	E_CRH_SOUTH_EAST = 3,
	E_CRH_SOUTH = 4,
	E_CRH_SOUTH_WEST = 5,
	E_CRH_WEST = 6,
	E_CRH_NORTH_WEST = 7,
	E_CRH_NUM_OF = 8,
	E_CRH_NONE = 9
};

enum CopRadioLocationEnum {
	E_CRL_NEW_JERSEY = 0,
	E_CRL_BRONX = 1,
	E_CRL_HARLEM = 2,
	E_CRL_MANHATTAN = 3,
	E_CRL_QUEENS = 4,
	E_CRL_BROOKLYN = 5,
	E_CRL_NUM_OF = 6,
	E_CRL_NONE = 7
};

struct AIFelonySystemCopRadioSampleManagerClass {
private:
	bool m_bPlayerIsBeingChased;
	bool m_bPlayerHasBeenDealtWith;
	AIFelonySystemVehicleFelonyTypeEnum m_eLastVehicleFelonyType;
	AIFelonySystemWeaponFelonyTypeEnum m_eLastWeaponFelonyType;
	AIFelonySystemInCarWeaponFelonyTypeEnum m_eLastInCarWeaponFelonyType;
	bool m_bFelonyIsAnonymous;
	CopRadioHeadingEnum m_eCurrentHeading;
	CopRadioLocationEnum m_eCurrentLocation;
	uint32 m_ui32EventTimer;
	uint32 m_ui32TimeOfLastReportage;
	uint8 m_ui8SizeOfLastReportage;
	HamsterRandomClass m_HamsterRandom;
	static AIFelonySystemCopRadioEventDataClass m_CopRadioEventDataClassArray[21];
	AIFelonySystemCopRadioEventStatusClass m_CopRadioEventStatusClassArray[21];
	
public:
	AIFelonySystemCopRadioSampleManagerClass& operator=();
	AIFelonySystemCopRadioSampleManagerClass();
	AIFelonySystemCopRadioSampleManagerClass();
	void SetPlayerIsBeingChased();
	bool GetPlayerIsBeingChased();
	void SetPlayerHasBeenDealtWith();
	bool GetPlayerHasBeenDealtWith();
	void SetFelonyIsAnonymous();
	bool GetFelonyIsAnonymous();
	void Notify_EventOccurance();
	void Notify_EventReportage();
	void Notify_VehicleFelonyOccurance();
	void Notify_WeaponFelonyOccurance();
	void Notify_InCarWeaponFelonyOccurance();
	void Step();
	void SetCurrentHeading();
	CopRadioHeadingEnum GetCurrentHeading();
	void SetCurrentLocation();
	CopRadioLocationEnum GetCurrentLocation();
	void GenerateEventReportage(CopRadioEventEnum eCopRadioEvent);
private:
	void AppendDirectionPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex);
	void AppendSuspectDescriptionPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex, bool locationAllowed, bool directionAllowed, bool vehicleAllowed);
	void AppendLocationPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex);
	void AppendVehiclePhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex);
	void AppendCurrentVehicleFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex);
	void AppendCurrentWeaponFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex);
	void AppendCurrentInCarWeaponFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex);
};

enum ECopSpeech {
	ECopSpeech_None = -1,
	ECopSpeech_Bronx = 0,
	ECopSpeech_Brooklyn = 1,
	ECopSpeech_Harlem = 2,
	ECopSpeech_Manhattan = 3,
	ECopSpeech_NewJersey = 4,
	ECopSpeech_Queens = 5,
	ECopSpeech_North = 6,
	ECopSpeech_NorthEast = 7,
	ECopSpeech_East = 8,
	ECopSpeech_SouthEast = 9,
	ECopSpeech_South = 10,
	ECopSpeech_SouthWest = 11,
	ECopSpeech_West = 12,
	ECopSpeech_NorthWest = 13,
	ECopSpeech_Vehicle_4x4 = 14,
	ECopSpeech_Vehicle_Ambulance = 15,
	ECopSpeech_Black = 16,
	ECopSpeech_Blue = 17,
	ECopSpeech_Brown = 18,
	ECopSpeech_Cream = 19,
	ECopSpeech_Customised = 20,
	ECopSpeech_Dark = 21,
	ECopSpeech_Gold = 22,
	ECopSpeech_Green = 23,
	ECopSpeech_Grey = 24,
	ECopSpeech_Light = 25,
	ECopSpeech_Olive = 26,
	ECopSpeech_Orange = 27,
	ECopSpeech_Peach = 28,
	ECopSpeech_Pink = 29,
	ECopSpeech_Purple = 30,
	ECopSpeech_Red = 31,
	ECopSpeech_Silver = 32,
	ECopSpeech_Tan = 33,
	ECopSpeech_White = 34,
	ECopSpeech_Yellow = 35,
	ECopSpeech_ChopperDown = 36,
	ECopSpeech_CopMeleed = 37,
	ECopSpeech_CopShot = 38,
	ECopSpeech_CopShotDriveBy = 39,
	ECopSpeech_CopRunover = 40,
	ECopSpeech_CopKilled = 41,
	ECopSpeech_PedKilled = 42,
	ECopSpeech_PedKilledRunOver = 43,
	ECopSpeech_Explosion = 44,
	ECopSpeech_ShotsFired = 45,
	ECopSpeech_PedMeleed = 46,
	ECopSpeech_PedShot = 47,
	ECopSpeech_PedShotDriveBy = 48,
	ECopSpeech_GTA = 49,
	ECopSpeech_Collision = 50,
	ECopSpeech_EndangeringPeds = 51,
	ECopSpeech_RecklessDriving = 52,
	ECopSpeech_CarelessDriving = 53,
	ECopSpeech_HitAndRun = 54,
	ECopSpeech_DriveOnPath = 55,
	ECopSpeech_DriveOffRoad = 56,
	ECopSpeech_Speeding = 57,
	ECopSpeech_ExcessiveSpeeding = 58,
	ECopSpeech_RunRedLight = 59,
	ECopSpeech_WrongWay = 60,
	ECopSpeech_RunningACheck = 61,
	ECopSpeech_ChaseInProgress = 62,
	ECopSpeech_ResistingArrest = 63,
	ECopSpeech_UnitDeployed = 64,
	ECopSpeech_BackupDeployed = 65,
	ECopSpeech_SWATDeployed = 66,
	ECopSpeech_ChopperDeployed = 67,
	ECopSpeech_ShootOnSight = 68,
	ECopSpeech_Escaped = 69,
	ECopSpeech_FelonyWiped = 70,
	ECopSpeech_Arrested = 71,
	ECopSpeech_Dead = 72,
	ECopSpeech_Heading = 73,
	ECopSpeech_InA = 74,
	ECopSpeech_OnA = 75,
	ECopSpeech_OnFoot = 76,
	ECopSpeech_ReportsOf = 77,
	ECopSpeech_SuspectIs = 78,
	ECopSpeech_Vehicle_Bulldozer = 79,
	ECopSpeech_Vehicle_Bus = 80,
	ECopSpeech_Vehicle_Convertible = 81,
	ECopSpeech_Vehicle_Coupe = 82,
	ECopSpeech_Vehicle_FireTruck = 83,
	ECopSpeech_Vehicle_Hatchback = 84,
	ECopSpeech_Vehicle_Hotrod = 85,
	ECopSpeech_Vehicle_Limo = 86,
	ECopSpeech_Vehicle_Motorcycle = 87,
	ECopSpeech_Vehicle_PatrolCar = 88,
	ECopSpeech_Vehicle_Sedan = 89,
	ECopSpeech_Vehicle_Sportscar = 90,
	ECopSpeech_Vehicle_StationWagon = 91,
	ECopSpeech_Vehicle_Tank = 92,
	ECopSpeech_Vehicle_Taxi = 93,
	ECopSpeech_Vehicle_Truck = 94,
	ECopSpeech_Vehicle_Van = 95
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern AIFelonySystemCopRadioEventDataClass AIFelonySystemCopRadioSampleManagerClass::m_CopRadioEventDataClassArray[21];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemCopRadioSampleManager_AIFelonySystemCopRadioSampleManager.cppQOaaaa();

#endif // PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMCOPRADIOSAMPLEMANAGER_AIFELONYSYSTEMCOPRADIOSAMPLEMANAGER_H
