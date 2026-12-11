// STATUS: NOT STARTED

#include "CInitialisationData.h"

struct SExportedCivSettings {
	bool bUseCustomCivSettings;
	unsigned int uiNumCivCarsDriving;
	unsigned int uiNumCivCarsParked;
	float fCivPingIn;
	float fCivPingOut;
};

struct SMissionSummaryData {
	float afStartPosition[2];
	uint32 nCity;
	uint16 nMood;
	uint16 nID;
	uint32 nVersionCheck;
	SExportedCivSettings civSettings;
};

struct CInitialisationData : IInitialisationData {
private:
	EMS_MissionID m_eMission;
	SMissionSummaryData m_data;
	tVehicleModelUID m_eStartVehicle;
	bool m_bStartLocationChanged;
	MAv4 m_startLocation;
	
public:
	CInitialisationData& operator=();
	CInitialisationData();
	CInitialisationData();
	/* vtable[1] */ virtual CInitialisationData(CInitialisationData*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IInitialisationData,int> Initialise();
	/* vtable[3] */ virtual void SetLevel(uint32 levelIndex);
	/* vtable[4] */ virtual void SetMission(EMS_MissionID eMission);
	/* vtable[5] */ virtual void SetStartLocation(MAv4ref startLocation);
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
	/* vtable[16] */ virtual tVehicleModelUID GetPlayerSelectedVehicle(unsigned int i);
	/* vtable[17] */ virtual quick_fixed_string<64> GetMissionFilename();
	/* vtable[18] */ virtual tVehicleModelUID GetStartVehicle();
	/* vtable[19] */ virtual MAv4 GetStartLocation();
	/* vtable[20] */ virtual bool GetForcedStartLocation(MAv4 &location);
	/* vtable[21] */ virtual char* GetMood();
	/* vtable[22] */ virtual char* GetMapName();
	/* vtable[24] */ virtual float GetWetness();
	/* vtable[25] */ virtual char* GetMissionTextPackageFilename();
	bool MissionVehicleIsPlayerSelected();
	/* vtable[23] */ virtual char* GetLifeSpoolFile();
};

struct SHamsterObject_OnHeap<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData> {
	SHamsterObject_OnHeap<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData>,hamster::SHamsterObject_InCage<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData,ECageType_End> > : SHamsterObject_OnHeap<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData> {
};

struct CHamsterObject<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData>,hamster::SHamsterObject_InCage<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData,ECageType_End> > {
};

struct CSingleton<CInitialisationData,ESingletonType_InitialisationData,ECageType_End> : CHamsterObject<CInitialisationData,hamster::ESingletonType,ESingletonType_InitialisationData,IInitialisationData,ECageType_End> {
};

__vtbl_ptr_type CInitialisationData virtual table[32] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::~CInitialisationData,
		/* .__delta2 = */ -3472
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::Initialise,
		/* .__delta2 = */ -2920
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::SetLevel,
		/* .__delta2 = */ -2904
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::SetMission,
		/* .__delta2 = */ -2856
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::SetStartLocation,
		/* .__delta2 = */ -2872
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetMission,
		/* .__delta2 = */ -2848
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetEra,
		/* .__delta2 = */ -2840
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetCity,
		/* .__delta2 = */ -2808
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetCityName,
		/* .__delta2 = */ -2800
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetCityFilename,
		/* .__delta2 = */ -2728
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetCharactersFilename,
		/* .__delta2 = */ -2664
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetCharacterAnimationsFilename,
		/* .__delta2 = */ -2600
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetSpooledVehicleFilename,
		/* .__delta2 = */ -2536
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetVehicleGlobalTexturesFilename,
		/* .__delta2 = */ -2472
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetNumberOfPlayerSelectedVehicles,
		/* .__delta2 = */ -2408
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetPlayerSelectedVehicle,
		/* .__delta2 = */ -2400
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetMissionFilename,
		/* .__delta2 = */ -2360
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetStartVehicle,
		/* .__delta2 = */ -2296
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetStartLocation,
		/* .__delta2 = */ -3080
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetForcedStartLocation,
		/* .__delta2 = */ -2288
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetMood,
		/* .__delta2 = */ -2224
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetMapName,
		/* .__delta2 = */ -2192
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetLifeSpoolFile,
		/* .__delta2 = */ -2760
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetWetness,
		/* .__delta2 = */ -2160
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInitialisationData::GetMissionTextPackageFilename,
		/* .__delta2 = */ -2144
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IInitialisationData::CopSwingingBumpersAllowed,
		/* .__delta2 = */ -3512
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IInitialisationData::VehicleSpoolingIsFrozen,
		/* .__delta2 = */ -3504
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IInitialisationData::RigTruckWheelsAreUndetachable,
		/* .__delta2 = */ -3496
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IInitialisationData::RigTruckCannotDisconnect,
		/* .__delta2 = */ -3488
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IInitialisationData::LooseCarDoorsDisallowed,
		/* .__delta2 = */ -3480
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CInitialisationData,ESingletonType_InitialisationData,ECageType_End> singleton_InitialisationData;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

MAv4 CInitialisationData::GetStartLocation() {
	MAv4 startPos;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool IInitialisationData::CopSwingingBumpersAllowed() {}

bool IInitialisationData::VehicleSpoolingIsFrozen() {}

bool IInitialisationData::RigTruckWheelsAreUndetachable() {}

bool IInitialisationData::RigTruckCannotDisconnect() {}

bool IInitialisationData::LooseCarDoorsDisallowed() {}

void CInitialisationData::~CInitialisationData(int __in_chrg) {
	IInitialisationData *this;
	IInterface *this;
}

CAutoPtr<IInitialisationData,int> CInitialisationData::Initialise() {
	CInitialisationData *pToCopy;
	CInitialisationData *from;
	CInitialisationData *p;
	IInitialisationData *from;
}

void CInitialisationData::SetLevel(uint32 levelIndex) {}

void CInitialisationData::SetStartLocation(MAv4ref startLocation) {}

void CInitialisationData::SetMission(EMS_MissionID eMission) {}

EMS_MissionID CInitialisationData::GetMission() {}

EType CInitialisationData::GetEra() {}

EMS_City CInitialisationData::GetCity() {}

char* CInitialisationData::GetCityName() {}

char* CInitialisationData::GetLifeSpoolFile() {}

quick_fixed_string<64> CInitialisationData::GetCityFilename() {
	quick_fixed_string<64> *this;
}

quick_fixed_string<64> CInitialisationData::GetCharactersFilename() {
	quick_fixed_string<64> *this;
}

quick_fixed_string<64> CInitialisationData::GetCharacterAnimationsFilename() {
	quick_fixed_string<64> *this;
}

quick_fixed_string<64> CInitialisationData::GetSpooledVehicleFilename() {
	quick_fixed_string<64> *this;
}

quick_fixed_string<64> CInitialisationData::GetVehicleGlobalTexturesFilename() {
	quick_fixed_string<64> *this;
}

bool CInitialisationData::MissionVehicleIsPlayerSelected() {}

unsigned int CInitialisationData::GetNumberOfPlayerSelectedVehicles() {}

tVehicleModelUID CInitialisationData::GetPlayerSelectedVehicle(unsigned int i) {}

quick_fixed_string<64> CInitialisationData::GetMissionFilename() {
	quick_fixed_string<64> *this;
}

tVehicleModelUID CInitialisationData::GetStartVehicle() {}

bool CInitialisationData::GetForcedStartLocation(MAv4 &location) {
	bool startChanged;
}

char* CInitialisationData::GetMood() {}

char* CInitialisationData::GetMapName() {}

float CInitialisationData::GetWetness() {}

char* CInitialisationData::GetMissionTextPackageFilename() {}

creator_function_return_type hamster::CHamsterObjectCreator<CInitialisationData, IInitialisationData>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_InitialisationData_CInitialisationData.cppCLaaaa() {}
