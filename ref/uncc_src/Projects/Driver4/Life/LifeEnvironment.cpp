// STATUS: NOT STARTED

#include "LifeEnvironment.h"

struct SHamsterObject_OnHeap<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment> {
	SHamsterObject_OnHeap<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment>,hamster::SHamsterObject_InCage<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment,ECageType_End> > : SHamsterObject_OnHeap<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment> {
};

struct CHamsterObject<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment>,hamster::SHamsterObject_InCage<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment,ECageType_End> > {
};

struct CSingleton<CLifeEnvironment,ESingletonType_LifeEnvironment,ECageType_End> : CHamsterObject<CLifeEnvironment,hamster::ESingletonType,ESingletonType_LifeEnvironment,CLifeEnvironment,ECageType_End> {
};

__vtbl_ptr_type CLifeEnvironment virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEnvironment::~CLifeEnvironment,
		/* .__delta2 = */ -1960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEnvironment::AreYouDoneYet,
		/* .__delta2 = */ 21272
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CLifeEnvironment,ESingletonType_LifeEnvironment,ECageType_End> g_MissionEnvironment;
float blend;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

void CLifeEnvironment::Initialise(char *moodFilename) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CLifeEnvironment *pToCopy;
	CLifeEnvironment *from;
	CLifeEnvironment *p;
	ITask *from;
}

bool CLifeEnvironment::ParseMoodSequenceFile() {
	char moodName[128];
	char moodFlag[128];
	uint moodStart;
	SDataRequest dataRequests[4];
	char *moodTitles[10];
	int moodnum;
	char Token[32];
	bool found;
	MAreal startTime;
	uint i;
}

void CLifeEnvironment::Step() {
	SLifeTime *this;
	MAreal numSeconds;
	CLifeEnvironment *this;
	uint i;
	uint hour;
	uint time1;
	uint time2;
	float diff;
}

void CLifeEnvironment::Draw(CAutoPtr<IViewport,int> piViewport) {
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	uint64_t x80000000twice;
	uint64_t tmp64;
	uint128_t tmp;
}

void CLifeEnvironment::UpdateEnvironment() {
	static MAreal xval = 1.f;
	static MAreal zval = 0.f;
	static MAv4 vec;
	uint128_t t1;
	uint128_t t2;
}

void CLifeEnvironment::UpdateMainDebugOptions() {
	uint32 nNumDebugOptions;
	uint32 nOptionNum;
	static int32 timeOnOffOptionIndex = -1;
	static int32 timeSettingIndex = -1;
	static int32 timeRateSettingIndex = -1;
	static int32 timeRateOverrideIndex = -1;
	char *string;
	CLifeEnvironment *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeEnvironment, CLifeEnvironment>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeEnvironment::~CLifeEnvironment(int __in_chrg) {
	ITask *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CLifeEnvironment* CLifeEnvironment::CLifeEnvironment() {
	ITask *this;
	IInterface *this;
}

void CLifeEnvironment::Release() {}

void CLifeEnvironment::Reset() {}

bool CLifeEnvironment::AreYouDoneYet() {}

MAreal CLifeEnvironment::GetNightTimeLighting() {}

MAv4& CLifeEnvironment::GetAmbientLightColour() {}

MAv4& CLifeEnvironment::GetDirectionalLightColour() {}

MAv4& CLifeEnvironment::GetDirectionalLightDirection() {}

MAv4& CLifeEnvironment::GetSunDirection() {}

MAv4& CLifeEnvironment::GetShinyRoadColour() {}

MAv4& CLifeEnvironment::GetShinyWaterColour() {}

MAv4& CLifeEnvironment::GetShoreWaveColour() {}

MAv4& CLifeEnvironment::GetCarSpecularColour() {}

MAv4& CLifeEnvironment::GetParticleColour() {}

int CLifeEnvironment::GetHeadLights() {}

MAv4& CLifeEnvironment::GetNearWaterColour() {}

bool CLifeEnvironment::IsNightTime() {}

char* CLifeEnvironment::GetMusicFilename() {}

MAv4& CLifeEnvironment::GetShadowDirection() {}

float CLifeEnvironment::GetKerbHeightForStreetlights() {}

MAv4& CLifeEnvironment::GetCheapHeadlightColour() {}

MAv4& CLifeEnvironment::GetHeadlightFlareColour() {}

MAv4& CLifeEnvironment::GetSunMoonColour() {}

SLifeTime& CLifeEnvironment::GetLifeTime() {}

void CLifeEnvironment::SetLifeTime(MAreal timeinseconds) {
	MAreal numSeconds;
}

void CLifeEnvironment::SetShortestDayRate() {}

void CLifeEnvironment::SetAmbientLight(MAv4 &colour) {}

void CLifeEnvironment::SetDirectionalLight(MAv4 &direction, MAv4 &colour) {}

void CLifeEnvironment::SetShadowDirection(MAv4 &direction) {}

void CLifeEnvironment::SetFog(SFog *pFog) {}

void CLifeEnvironment::SetShinyRoadColour(MAv4 &colour) {}

void CLifeEnvironment::SetShinyWaterColour(MAv4 &colour) {}

void CLifeEnvironment::SetShoreWaveColour(MAv4 &colour) {}

void CLifeEnvironment::SetCarSpecularColour(MAv4 &colour) {}

void CLifeEnvironment::SetParticleColour(MAv4 &colour) {}

void CLifeEnvironment::SetHeadLights(int value) {}

void CLifeEnvironment::SetKerbHeightForStreetlights(float kheight) {}

bool CLifeEnvironment::UpdateDebugOptions() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEnvironment.cppsyaaaa() {}
