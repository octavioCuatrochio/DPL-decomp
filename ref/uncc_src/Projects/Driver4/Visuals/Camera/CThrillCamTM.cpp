// STATUS: NOT STARTED

#include "CThrillCamTM.h"

struct IThrillCamTM : ICamera {
	IThrillCamTM& operator=();
	IThrillCamTM();
	IThrillCamTM();
	/* vtable[1] */ virtual IThrillCamTM(IThrillCamTM*, int, void);
	/* vtable[5] */ virtual IThrillCamTM* Initialise();
	/* vtable[6] */ virtual IThrillCamTM* Initialise();
	/* vtable[7] */ virtual void SetPressure();
	/* vtable[8] */ virtual void SetSpeedAndBlur();
};

struct CThrillCamTM : IThrillCamTM {
private:
	float m_fProfileMotionBlur;
	bool m_bProfilePressure;
	float m_fPreviousMotionBlur;
	float m_fCurrentMotionBlur;
	float m_fDesiredMotionBlur;
	float m_fPreviousSpeed;
	float m_fCurrentSpeed;
	float m_fDesiredSpeed;
	CAutoPtr<ICamera,int> m_piCamera;
	IVehicle *m_piVehicle;
	bool m_bOverlaysEnabled;
	
public:
	CThrillCamTM& operator=();
	CThrillCamTM();
	CThrillCamTM();
	/* vtable[1] */ virtual CThrillCamTM(CThrillCamTM*, int, void);
	/* vtable[5] */ virtual IThrillCamTM* Initialise(CAutoPtr<const IVehicle,int> piVehicle, float fPlaybackSpeed, float fBlur);
	/* vtable[6] */ virtual IThrillCamTM* Initialise();
	/* vtable[7] */ virtual void SetPressure(float fPressure);
	/* vtable[8] */ virtual void SetSpeedAndBlur(float fSpeed, float fBlur);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
private:
	void InitialiseProfileData();
	void InitialiseCommon(CAutoPtr<const IVehicle,int> piVehicle, float fSpeed, float fBlur);
	float GetBlurFromPressure(float fPressure);
	float GetSpeedFromPressure(float fPressure);
};

struct SHamsterObject_InCage<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras> {
	SHamsterObject_InCage<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM>,hamster::SHamsterObject_InCage<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras> > : SHamsterObject_InCage<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras> {
};

struct CHamsterObject<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM>,hamster::SHamsterObject_InCage<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras> > {
};

struct CFactory<CThrillCamTM,EFactoryType_ThrillCamTM,ECageType_Cameras> : CHamsterObject<CThrillCamTM,hamster::EFactoryType,EFactoryType_ThrillCamTM,IThrillCamTM,ECageType_Cameras> {
};

__vtbl_ptr_type CThrillCamTM virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::~CThrillCamTM,
		/* .__delta2 = */ -8472
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::GetMatrix,
		/* .__delta2 = */ -8000
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::Step,
		/* .__delta2 = */ -7936
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::Draw,
		/* .__delta2 = */ -7824
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::Initialise,
		/* .__delta2 = */ -8320
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::Initialise,
		/* .__delta2 = */ -8200
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::SetPressure,
		/* .__delta2 = */ -8104
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CThrillCamTM::SetSpeedAndBlur,
		/* .__delta2 = */ -8016
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CThrillCamTM,EFactoryType_ThrillCamTM,ECageType_Cameras> g_cThrillCamTM;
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

void CThrillCamTM::InitialiseCommon(CAutoPtr<const IVehicle,int> piVehicle, float fSpeed, float fBlur) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CThrillCamTM::~CThrillCamTM(int __in_chrg) {
	SHamsterDelete d;
	IThrillCamTM *this;
	int __in_chrg;
	int __in_chrg;
	ICamera *this;
	IInterface *this;
	int __in_chrg;
}

IThrillCamTM* CThrillCamTM::Initialise(CAutoPtr<const IVehicle,int> piVehicle, float fPressure) {}

IThrillCamTM* CThrillCamTM::Initialise(CAutoPtr<const IVehicle,int> piVehicle, float fPlaybackSpeed, float fBlur) {}

void CThrillCamTM::SetPressure(float fPressure) {}

void CThrillCamTM::SetSpeedAndBlur(float fSpeed, float fBlur) {}

MAm4 CThrillCamTM::GetMatrix() {}

void CThrillCamTM::Step() {}

void CThrillCamTM::Draw(SCameraDrawData &rDrawData) {}

void CThrillCamTM::InitialiseProfileData() {}

float CThrillCamTM::GetBlurFromPressure(float fPressure) {}

float CThrillCamTM::GetSpeedFromPressure(float fPressure) {}

creator_function_return_type hamster::CCagedObjectCreator<CThrillCamTM, IThrillCamTM, 25>::Create() {}

void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer) {
	ECageType eCage;
	ICamera *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CThrillCamTM.cppTAaaaa() {}
