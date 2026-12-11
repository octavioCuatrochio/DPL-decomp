// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_INITIALISATIONDATA_CINITIALISATIONDATA_H
#define PROJECTS_DRIVER4_INITIALISATIONDATA_CINITIALISATIONDATA_H

enum EMS_City {
	EMS_C_None = 0,
	EMS_C_NewYorkPast = 1,
	EMS_C_NewYorkPresent = 2
};

struct IInitialisationData : IInterface {
	IInitialisationData& operator=();
	IInitialisationData();
	IInitialisationData();
	/* vtable[1] */ virtual IInitialisationData(IInitialisationData*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IInitialisationData,int> Initialise();
	/* vtable[3] */ virtual void SetLevel();
	/* vtable[4] */ virtual void SetMission();
	/* vtable[5] */ virtual void SetStartLocation();
	/* vtable[6] */ virtual EMS_MissionID GetMission();
	/* vtable[7] */ virtual EType GetEra();
	/* vtable[8] */ virtual EMS_City GetCity();
	/* vtable[9] */ virtual char* GetCityName();
	/* vtable[10] */ virtual quick_fixed_string<64> GetCityFilename();
	/* vtable[11] */ virtual quick_fixed_string<64> GetCharactersFilename();
	/* vtable[12] */ virtual quick_fixed_string<64> GetCharacterAnimationsFilename();
	/* vtable[13] */ virtual quick_fixed_string<64> GetSpooledVehicleFilename();
	/* vtable[14] */ virtual quick_fixed_string<64> GetVehicleGlobalTexturesFilename();
	/* vtable[15] */ virtual unsigned int GetNumberOfPlayerSelectedVehicles();
	/* vtable[16] */ virtual tVehicleModelUID GetPlayerSelectedVehicle();
	/* vtable[17] */ virtual quick_fixed_string<64> GetMissionFilename();
	/* vtable[18] */ virtual tVehicleModelUID GetStartVehicle();
	/* vtable[19] */ virtual MAv4 GetStartLocation();
	/* vtable[20] */ virtual bool GetForcedStartLocation();
	/* vtable[21] */ virtual char* GetMood();
	/* vtable[22] */ virtual char* GetMapName();
	/* vtable[23] */ virtual char* GetLifeSpoolFile();
	/* vtable[24] */ virtual float GetWetness();
	/* vtable[25] */ virtual char* GetMissionTextPackageFilename();
	/* vtable[26] */ virtual bool CopSwingingBumpersAllowed();
	/* vtable[27] */ virtual bool VehicleSpoolingIsFrozen();
	/* vtable[28] */ virtual bool RigTruckWheelsAreUndetachable();
	/* vtable[29] */ virtual bool RigTruckCannotDisconnect();
	/* vtable[30] */ virtual bool LooseCarDoorsDisallowed();
};

struct quick_fixed_string<64> {
	char m_str[65];
	
	quick_fixed_string<64>& operator=();
	quick_fixed_string();
	quick_fixed_string();
	quick_fixed_string();
	size_t length();
	size_t size();
	char* c_str();
	char* data();
	quick_fixed_string<64> substr();
	quick_fixed_string<64>& erase();
	quick_fixed_string<64>& insert();
	size_t find();
	size_t find_first_of();
	size_t find_first_not_of();
	char* begin();
	char* end();
};

struct CAutoPtr<IInitialisationData,int> {
	IInitialisationData *m_pPointer;
	
	CAutoPtr<IInitialisationData,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IInitialisationData,int>& operator=();
	IInitialisationData* operator->();
	IInitialisationData* operator IInitialisationData *();
	bool operator<();
};

extern __vtbl_ptr_type CInitialisationData virtual table[32];
extern CSingleton<CInitialisationData,ESingletonType_InitialisationData,ECageType_End> singleton_InitialisationData;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CInitialisationData::~CInitialisationData(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CInitialisationData, IInitialisationData>::Create();
void _GLOBAL_$I$z__Projects_Driver4_InitialisationData_CInitialisationData.cppCLaaaa();

#endif // PROJECTS_DRIVER4_INITIALISATIONDATA_CINITIALISATIONDATA_H
