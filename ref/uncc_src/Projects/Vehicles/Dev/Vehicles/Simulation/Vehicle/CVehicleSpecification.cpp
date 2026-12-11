// STATUS: NOT STARTED

#include "CVehicleSpecification.h"

struct sKeyValue {
	eVPropID key;
	sValue val;
};

enum eVLID {
	ePanels = 0,
	eWheels = 1,
	eLamps = 2,
	eMovingParts = 3,
	eNumVLs = 4
};

struct SHamsterObject_OnHeap<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification> {
	SHamsterObject_OnHeap<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification>,hamster::SHamsterObject_InCage<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification,ECageType_End> > : SHamsterObject_OnHeap<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification> {
};

struct CHamsterObject<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification>,hamster::SHamsterObject_InCage<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification,ECageType_End> > {
};

struct CFactory<IVehicleSpecificationInternal,EFactoryType_VehicleSpecification,ECageType_End> : CHamsterObject<IVehicleSpecificationInternal,hamster::EFactoryType,EFactoryType_VehicleSpecification,IVehicleSpecification,ECageType_End> {
};

struct CAutoPtr<IVehicleSpecificationManager,int> {
	IVehicleSpecificationManager *m_pPointer;
	
	CAutoPtr<IVehicleSpecificationManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleSpecificationManager,int>& operator=();
	IVehicleSpecificationManager* operator->();
	IVehicleSpecificationManager* operator IVehicleSpecificationManager *();
	bool operator<();
};

size_t sizeof_cvehiclespecification = 8032;
bool CVehicleSpecification::g_bTankEnable = false;
char nCVehicleSpecification::VO3namebuffer[32];

char nCVehicleSpecification::VO3pathbuffer[260] = {
	/* [0] = */ 86,
	/* [1] = */ 101,
	/* [2] = */ 104,
	/* [3] = */ 105,
	/* [4] = */ 99,
	/* [5] = */ 108,
	/* [6] = */ 101,
	/* [7] = */ 115,
	/* [8] = */ 92,
	/* [9] = */ 67,
	/* [10] = */ 111,
	/* [11] = */ 110,
	/* [12] = */ 102,
	/* [13] = */ 105,
	/* [14] = */ 103,
	/* [15] = */ 115,
	/* [16] = */ 92,
	/* [17] = */ 118,
	/* [18] = */ 101,
	/* [19] = */ 104,
	/* [20] = */ 105,
	/* [21] = */ 99,
	/* [22] = */ 48,
	/* [23] = */ 48,
	/* [24] = */ 48,
	/* [25] = */ 46,
	/* [26] = */ 86,
	/* [27] = */ 79,
	/* [28] = */ 51,
	/* [29] = */ 0,
	/* [30] = */ 0,
	/* [31] = */ 0,
	/* [32] = */ 0,
	/* [33] = */ 0,
	/* [34] = */ 0,
	/* [35] = */ 0,
	/* [36] = */ 0,
	/* [37] = */ 0,
	/* [38] = */ 0,
	/* [39] = */ 0,
	/* [40] = */ 0,
	/* [41] = */ 0,
	/* [42] = */ 0,
	/* [43] = */ 0,
	/* [44] = */ 0,
	/* [45] = */ 0,
	/* [46] = */ 0,
	/* [47] = */ 0,
	/* [48] = */ 0,
	/* [49] = */ 0,
	/* [50] = */ 0,
	/* [51] = */ 0,
	/* [52] = */ 0,
	/* [53] = */ 0,
	/* [54] = */ 0,
	/* [55] = */ 0,
	/* [56] = */ 0,
	/* [57] = */ 0,
	/* [58] = */ 0,
	/* [59] = */ 0,
	/* [60] = */ 0,
	/* [61] = */ 0,
	/* [62] = */ 0,
	/* [63] = */ 0,
	/* [64] = */ 0,
	/* [65] = */ 0,
	/* [66] = */ 0,
	/* [67] = */ 0,
	/* [68] = */ 0,
	/* [69] = */ 0,
	/* [70] = */ 0,
	/* [71] = */ 0,
	/* [72] = */ 0,
	/* [73] = */ 0,
	/* [74] = */ 0,
	/* [75] = */ 0,
	/* [76] = */ 0,
	/* [77] = */ 0,
	/* [78] = */ 0,
	/* [79] = */ 0,
	/* [80] = */ 0,
	/* [81] = */ 0,
	/* [82] = */ 0,
	/* [83] = */ 0,
	/* [84] = */ 0,
	/* [85] = */ 0,
	/* [86] = */ 0,
	/* [87] = */ 0,
	/* [88] = */ 0,
	/* [89] = */ 0,
	/* [90] = */ 0,
	/* [91] = */ 0,
	/* [92] = */ 0,
	/* [93] = */ 0,
	/* [94] = */ 0,
	/* [95] = */ 0,
	/* [96] = */ 0,
	/* [97] = */ 0,
	/* [98] = */ 0,
	/* [99] = */ 0,
	/* [100] = */ 0,
	/* [101] = */ 0,
	/* [102] = */ 0,
	/* [103] = */ 0,
	/* [104] = */ 0,
	/* [105] = */ 0,
	/* [106] = */ 0,
	/* [107] = */ 0,
	/* [108] = */ 0,
	/* [109] = */ 0,
	/* [110] = */ 0,
	/* [111] = */ 0,
	/* [112] = */ 0,
	/* [113] = */ 0,
	/* [114] = */ 0,
	/* [115] = */ 0,
	/* [116] = */ 0,
	/* [117] = */ 0,
	/* [118] = */ 0,
	/* [119] = */ 0,
	/* [120] = */ 0,
	/* [121] = */ 0,
	/* [122] = */ 0,
	/* [123] = */ 0,
	/* [124] = */ 0,
	/* [125] = */ 0,
	/* [126] = */ 0,
	/* [127] = */ 0,
	/* [128] = */ 0,
	/* [129] = */ 0,
	/* [130] = */ 0,
	/* [131] = */ 0,
	/* [132] = */ 0,
	/* [133] = */ 0,
	/* [134] = */ 0,
	/* [135] = */ 0,
	/* [136] = */ 0,
	/* [137] = */ 0,
	/* [138] = */ 0,
	/* [139] = */ 0,
	/* [140] = */ 0,
	/* [141] = */ 0,
	/* [142] = */ 0,
	/* [143] = */ 0,
	/* [144] = */ 0,
	/* [145] = */ 0,
	/* [146] = */ 0,
	/* [147] = */ 0,
	/* [148] = */ 0,
	/* [149] = */ 0,
	/* [150] = */ 0,
	/* [151] = */ 0,
	/* [152] = */ 0,
	/* [153] = */ 0,
	/* [154] = */ 0,
	/* [155] = */ 0,
	/* [156] = */ 0,
	/* [157] = */ 0,
	/* [158] = */ 0,
	/* [159] = */ 0,
	/* [160] = */ 0,
	/* [161] = */ 0,
	/* [162] = */ 0,
	/* [163] = */ 0,
	/* [164] = */ 0,
	/* [165] = */ 0,
	/* [166] = */ 0,
	/* [167] = */ 0,
	/* [168] = */ 0,
	/* [169] = */ 0,
	/* [170] = */ 0,
	/* [171] = */ 0,
	/* [172] = */ 0,
	/* [173] = */ 0,
	/* [174] = */ 0,
	/* [175] = */ 0,
	/* [176] = */ 0,
	/* [177] = */ 0,
	/* [178] = */ 0,
	/* [179] = */ 0,
	/* [180] = */ 0,
	/* [181] = */ 0,
	/* [182] = */ 0,
	/* [183] = */ 0,
	/* [184] = */ 0,
	/* [185] = */ 0,
	/* [186] = */ 0,
	/* [187] = */ 0,
	/* [188] = */ 0,
	/* [189] = */ 0,
	/* [190] = */ 0,
	/* [191] = */ 0,
	/* [192] = */ 0,
	/* [193] = */ 0,
	/* [194] = */ 0,
	/* [195] = */ 0,
	/* [196] = */ 0,
	/* [197] = */ 0,
	/* [198] = */ 0,
	/* [199] = */ 0,
	/* [200] = */ 0,
	/* [201] = */ 0,
	/* [202] = */ 0,
	/* [203] = */ 0,
	/* [204] = */ 0,
	/* [205] = */ 0,
	/* [206] = */ 0,
	/* [207] = */ 0,
	/* [208] = */ 0,
	/* [209] = */ 0,
	/* [210] = */ 0,
	/* [211] = */ 0,
	/* [212] = */ 0,
	/* [213] = */ 0,
	/* [214] = */ 0,
	/* [215] = */ 0,
	/* [216] = */ 0,
	/* [217] = */ 0,
	/* [218] = */ 0,
	/* [219] = */ 0,
	/* [220] = */ 0,
	/* [221] = */ 0,
	/* [222] = */ 0,
	/* [223] = */ 0,
	/* [224] = */ 0,
	/* [225] = */ 0,
	/* [226] = */ 0,
	/* [227] = */ 0,
	/* [228] = */ 0,
	/* [229] = */ 0,
	/* [230] = */ 0,
	/* [231] = */ 0,
	/* [232] = */ 0,
	/* [233] = */ 0,
	/* [234] = */ 0,
	/* [235] = */ 0,
	/* [236] = */ 0,
	/* [237] = */ 0,
	/* [238] = */ 0,
	/* [239] = */ 0,
	/* [240] = */ 0,
	/* [241] = */ 0,
	/* [242] = */ 0,
	/* [243] = */ 0,
	/* [244] = */ 0,
	/* [245] = */ 0,
	/* [246] = */ 0,
	/* [247] = */ 0,
	/* [248] = */ 0,
	/* [249] = */ 0,
	/* [250] = */ 0,
	/* [251] = */ 0,
	/* [252] = */ 0,
	/* [253] = */ 0,
	/* [254] = */ 0,
	/* [255] = */ 0,
	/* [256] = */ 0,
	/* [257] = */ 0,
	/* [258] = */ 0,
	/* [259] = */ 0
};

__vtbl_ptr_type CVehicleSpecification virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecification::~CVehicleSpecification,
		/* .__delta2 = */ 17288
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecification::GetDriveType,
		/* .__delta2 = */ 17456
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

cVehicleProperties nVehicleHardcodedDefaults::DefaultHandling;
sKeyValue nVehicleHardcodedDefaults::TruckHandlingDefaults[10];
sKeyValue nVehicleHardcodedDefaults::TrailerHandlingDefaults[7];
sKeyValue nVehicleHardcodedDefaults::NiceTruckHandlingDefaults[10];
sKeyValue nVehicleHardcodedDefaults::SuperCarHandlingDefaults[11];
sKeyValue nVehicleHardcodedDefaults::TomsSpecialDefaults[13];
cVehicleProperties nVehicleHardcodedDefaults::TruckHandling;
cVehicleProperties nVehicleHardcodedDefaults::TrailerHandling;
cVehicleProperties nVehicleHardcodedDefaults::NiceTruckHandling;
cVehicleProperties nVehicleHardcodedDefaults::SuperCarHandling;
cVehicleProperties nVehicleHardcodedDefaults::TomsSpecialHandling;
float nVehicleHardcodedDefaults::DucatiHandlingDefaults[138];
float nVehicleHardcodedDefaults::VRodHandlingDefaults[138];
float nVehicleHardcodedDefaults::NiceMopedHandlingDefaults[138];
float nVehicleHardcodedDefaults::BoatHandlingDefaults[184];
cVehicleProperties nVehicleHardcodedDefaults::DucatiHandling;
cVehicleProperties nVehicleHardcodedDefaults::VRodHandling;
cVehicleProperties nVehicleHardcodedDefaults::NiceMopedHandling;
cVehicleProperties nVehicleHardcodedDefaults::BoatHandling;
CFactory<IVehicleSpecificationInternal,EFactoryType_VehicleSpecification,ECageType_End> factory_vehicleSpecification;
static int nVehicleHardcodedDefaults::static_true = 1;
static uint32 nVehicleHardcodedDefaults::nerd = 4294967295;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IVehicleSpecificationInternal virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IVehicleSpecificationInternal::~IVehicleSpecificationInternal,
		/* .__delta2 = */ -29960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleSpecification::GetDriveType,
		/* .__delta2 = */ 17456
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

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

void FindAndFixAlternateCollisionShape(ePartSubType stype, SNewVehicleHierarchyHeader *pHeader, SNewVehicleHierarchyDamagingPart *pDParts, PHmodelList *pModelList) {
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyHeader *pHeader;
	MAm4 PTI;
	PHcollisionModel *pCol;
	int count;
	int i;
	PHprimitive *pPrim;
	MAm4 *pmatt;
	uint skip;
}

void CVehicleSpecification::Initialise(SOldVehicleHierarchyHeader *pHeader, CAutoPtr<IVehicleSpecificationManager,int> piMgr, uint nContainerID) {
	void *pVO3;
	CVehicleSpecification *pToCopy;
	CVehicleSpecification *from;
	CVehicleSpecification *p;
	CVehicleSpecification *p;
	uint vehicle_UID;
	CVehicleSpecification *this;
	SOldVehicleHierarchyHeader *pHdr;
	SOldVehicleHierarchyHeader *pHdr;
	uint32 i;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint32 i;
	MAm4 m4Hack;
	MAm4 m4HackI;
	PHcollisionModel *pCol;
	CNewVehicleHierarchyWalker walker;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	int count;
	MAv3 bounds;
	int32 i;
	PHprimitive *pPrim;
	MAm4 *pmatt;
	MAreal result;
	MAv3 dummy;
	uint32 i;
	PHcollisionModel *pCol;
	int32 count;
	int32 i;
	PHprimitive *pPrim;
	MAm4 *pmatt;
	SNewVehicleHierarchyHeader *pHeader;
	eWheelIndex windex;
	PHcollisionModel *pCol;
	PHprimitive *pCyl;
	ePartSubType pst;
	float cx;
	float xoff;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
	PHcollisionModel *pCol;
	PHprimitive *pCyl;
	CVehicleSpecification *this;
	SOldVehicleHierarchyHeader *pHdr;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	CVehicleSpecification *this;
	SOldVehicleHierarchyHeader *pHdr;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	sCosmeticInfo &nexh;
	SNewVehicleHierarchyPart *tppart;
	SNewVehicleHierarchyPart &ofpart;
	int tskip;
	SNewVehicleHierarchyPart *tpPart;
	SNewVehicleHierarchyPart *tppart;
	SNewVehicleHierarchyPart &ofpart;
	int tskip;
	SNewVehicleHierarchyPart *tpPart;
	uint skip;
	int32 i;
	cBulletDataReader reader;
	int panel;
	sPanelWindowInfo &curwindow;
	SBullet *pBullet;
	uint32 forpanel;
	uint32 forpanel;
	int nbullet;
	uint32 forpanel;
	SBullet *this;
	SOldVehicleHierarchyHeader *pHdr;
	cBulletDataReader reader;
	uint panel;
	PHcollisionModel *pModel;
	int i;
	uint128_t t1;
	uint128_t t2;
	PHprimitive *pPrim;
	MAv3 vec;
	MAm4 ICR;
	MAv4 BBCT;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	int i;
	PHcollisionModel *pCol;
	uint NP;
	MAreal MLsq;
	uint8 MI;
	MAv3 lvec;
	uint128_t t1;
	uint128_t t2;
	uint32 i;
	PHprimitive *pPrim;
	MAv3 vec;
	MAv3 dummy;
	MAreal result;
	int32 SA;
	MAreal result;
}

MAreal CVehicleSpecification::GetCameraIgnoreRadius() {
	MAm4 matTrans;
	MAv4 vecSizeTransformed;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal x;
}

bool CVehicleSpecification::GetModelFromPart(ePartType type, ePartSubType stype, int skip, PI_MODEL_HANDLE &ret, MAm4 &transret, PHcollisionModel *&pColRet) {
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyPart *pFirstPart;
	CVehicleSpecification *this;
	SOldVehicleHierarchyHeader *pHdr;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	PI_MATERIAL_HANDLE *this;
	uint skip;
}

float CVehicleSpecification::GetRestSuspensionCompression(bool recalculate) {
	MAreal requiredForce;
	MAreal requiredImpulsePerFrame;
	MAreal fsus;
	CVehicleSpecification *this;
}

int32 CVehicleSpecification::GetPartIndex(ePartType type, ePartSubType stype) {
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyPart *pFirstPart;
	uint skip;
}

void CVehicleSpecification::FillVisitList(ePartType type) {
	eVLID vlid;
	uint32 mark;
	CNewVehicleHierarchyWalker walker;
	ePartType type;
	SNewVehicleHierarchyPart *pFirstPart;
	bool bdontpush;
}

void CVehicleSpecification::InitLamps() {
	CNewVehicleHierarchyWalker walker;
	uint lindex;
	SNewVehicleHierarchyPart *pFirstPart;
	CVehicleSpecification *this;
	sCosmeticInfo &out;
	SNewVehicleHierarchyPart *tppart;
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyPart *pFirstPart;
	SNewVehicleHierarchyPart &ofpart;
	SNewVehicleHierarchyPart *tpPart;
	int tskip;
	uint skip;
}

MAreal CVehicleSpecification::GetRestHeight(bool recalculate) {
	int i;
	CVehicleSpecification *this;
	eWheelIndex i;
	MAreal f1;
	MAreal f2;
	CVehicleSpecification *this;
	eWheelIndex i;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
}

MAv4 CVehicleSpecification::GetSirenColour(ePartSubType stype) {
	uint32 colour1x;
	CVehicleSpecification *this;
	CVehicleSpecification *this;
	CVehicleSpecification *this;
	CVehicleSpecification *this;
	uint128_t t1;
	uint128_t t2;
	uint _x;
	uint _x;
	uint _x;
	uint _x;
	uint128_t t1;
	uint128_t t2;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint i;
	uint i;
	uint i;
	uint i;
	uint i;
	uint i;
	uint i;
	uint i;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

CVehicleSpecification* CVehicleSpecification::CVehicleSpecification() {
	IGetDriveType *this;
	IInterface *this;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
}

MAreal CVehicleSpecification::GetBoundingRadius() {}

bool CVehicleSpecification::IsWheelPresent(eWheelIndex i) {}

MAv4 CVehicleSpecification::GetWheelContactPosition(eWheelIndex i, cVehicleProperties *pMods) {
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
}

MAreal CVehicleSpecification::GetWheelRadius(eWheelIndex i) {}

MAreal CVehicleSpecification::GetWheelTyreWidth(eWheelIndex i) {}

MAv4 CVehicleSpecification::GetWheelCentrePosition(eWheelIndex i, cVehicleProperties *pMods) {
	MAv4 *this;
}

MAreal CVehicleSpecification::GetDamageWheelRadius() {}

MAv4 CVehicleSpecification::GetDamageWheelContactPosition(eWheelIndex i, cVehicleProperties *pMods) {
	CVehicleSpecification *this;
	eWheelIndex i;
	cVehicleProperties *pMods;
	MAv4 *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
}

MAv4 CVehicleSpecification::GetCameraPosition(EFXType i) {
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
}

MAv4& CVehicleSpecification::AccessCameraPostion(EFXType i) {}

MAv4 CVehicleSpecification::GetFocusPoint() {}

PI_MODEL_HANDLE CVehicleSpecification::GetLODmodelID() {}

PI_MODEL_HANDLE CVehicleSpecification::GetAllin1lightmodel() {}

uint CVehicleSpecification::GetContainerID() {}

uint32* CVehicleSpecification::GetBulletData() {}

uint32* CVehicleSpecification::GetTraversalToSequentialLUT() {}

bool CVehicleSpecification::VehicleEntryAllowed(ePartSubType pst) {}

void CVehicleSpecification::RegisterVehicleSounds(CAutoPtr<IVehicleSoundSpecification,int> piSoundSpec) {}

CAutoPtr<IVehicleSoundSpecification,int> CVehicleSpecification::GetVehicleSounds() {}

SNewVehicleHierarchyHeader* CVehicleSpecification::GetNewHierarchy() {}

SNewVehicleHierarchyPart* CVehicleSpecification::GetNewHierarchyParts() {}

uint32* CVehicleSpecification::GetMarkerPointLUT() {}

uint32* CVehicleSpecification::GetDamagingPartLUT() {}

uint32* CVehicleSpecification::GetMovingPartLUT() {}

uint32* CVehicleSpecification::GetInstancePartLUT() {}

sVisitNode* CVehicleSpecification::GetVisitList(ePartType type) {
	ePartType type;
}

MAreal CVehicleSpecification::GetBounds(uint i) {}

MAv4 CVehicleSpecification::GetBBox(uint i) {}

MAreal CVehicleSpecification::GetChassisBase() {}

int32 CVehicleSpecification::GetDamageWheel() {}

int32 CVehicleSpecification::GetGrillDPID() {}

int32 CVehicleSpecification::GetBonnetDPID() {}

int32 CVehicleSpecification::GetBootDPID() {}

sCosmeticInfo& CVehicleSpecification::GetHookPoint() {}

uint8 CVehicleSpecification::GetLongBoxIndex() {}

uint8 CVehicleSpecification::GetLongBoxZAxis() {}

MAreal CVehicleSpecification::GetSwingarmLength() {}

uint CVehicleSpecification::GetNumExhausts() {}

sCosmeticInfo& CVehicleSpecification::GetExhaust(uint index) {}

sCosmeticInfo& CVehicleSpecification::GetEngine() {}

sPanelWindowInfo& CVehicleSpecification::GetPanelWindow(int32 part) {}

cVehicleProperties* CVehicleSpecification::GetHandlingParams() {}

uint CVehicleSpecification::GetNumPanelOptions() {}

void CVehicleSpecification::SetTankBehaviourCreateAllowed(bool b) {}

bool CVehicleSpecification::GetTankBehaviourCreateAllowed() {}

void cBulletDataReader::FindBullets() {
	size_t pad;
	cBulletDataReader *this;
	cBulletDataReader *this;
}

tVehicleModelUID nVSpecTemporaryHacks::GetVehicleTypeUID(SOldVehicleHierarchyHeader *pHdr) {}

void CreateInPlace_CVehicleSpecification(void *pmemory) {
	void *place;
}

void CVehicleSpecification::~CVehicleSpecification(int __in_chrg) {
	IGetDriveType *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

tVehicleModelUID CVehicleSpecification::GetVehicleType() {
	SOldVehicleHierarchyHeader *pHdr;
}

eVehicleType CVehicleSpecification::GetVehicleClass() {}

Type CVehicleSpecification::GetDriveType() {}

void CVehicleSpecification::GetCosmeticInfo(ePartType type, ePartSubType subtype, sCosmeticInfo &out, int skip) {
	uint i;
	SNewVehicleHierarchyPart *pPart;
}

void CVehicleSpecification::GetCosmeticInfo(SNewVehicleHierarchyPart *pPart, sCosmeticInfo &out) {
	CNewVehicleHierarchyWalker walker;
	SNewVehicleHierarchyPart *tppart;
	SNewVehicleHierarchyPart *pFirstPart;
	SNewVehicleHierarchyPart &ofpart;
	int tskip;
	SNewVehicleHierarchyPart *tpPart;
}

void CVehicleSpecification::GetMarkerPosition(MAv4 &out, ePartType ptype, ePartSubType stype) {
	uint i;
	MAv4 *this;
}

void CVehicleSpecification::FixupContainerID(uint nContainerID) {}

PHcollisionModel* CVehicleSpecification::GetCollisionModel() {}

int CVehicleSpecification::GetTinyHackCollisionModel() {}

PHcollisionModel* CVehicleSpecification::GetPartCollisionModel(uint modelref) {}

void CVehicleSpecification::GetRestSuspensionCompression(float *afSuspensionCompression, bool recalculate) {
	MAreal fsus;
}

SOldVehicleHierarchyHeader* CVehicleSpecification::GetHierarchy() {}

int32 CVehicleSpecification::GetNumDamageSections() {}

PHmodelList* CVehicleSpecification::GetModelList() {}

SNewVehicleHierarchyMovingPart* CVehicleSpecification::GetMovingParts() {}

SNewVehicleHierarchyDamagingPart* CVehicleSpecification::GetDamagingParts() {}

SNewVehicleHierarchyMarkerPoint* CVehicleSpecification::GetMarkerPoints() {}

SNewVehicleHierarchyInstancePart* CVehicleSpecification::GetInstanceParts() {}

int32 CVehicleSpecification::GetMovingPartIndex(ePartType type, ePartSubType stype) {
	uint32 i;
}

int32 CVehicleSpecification::GetDamagingPartIndex(ePartType type, ePartSubType stype) {
	uint32 i;
}

void CVehicleSpecification::FillVisitLists() {
	uint32 i;
	uint32 j;
}

sLampInfo* CVehicleSpecification::GetLampInfo() {}

void CVehicleSpecification::GetHeadlights(int *HLLS) {}

bool CVehicleSpecification::HasSidelights() {}

EFactoryType CVehicleSpecification::GetObjectType() {}

EFactoryType CVehicleSpecification::GetHandlingType() {}

EFactoryType CVehicleSpecification::GetDefaultInputMapType() {}

EFactoryType CVehicleSpecification::GetVehicleBehaviourType() {}

MAv4 CVehicleSpecification::GetRideheightAdjust(eWheelIndex i, EFactoryType handling, cVehicleProperties *pProps) {
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAreal CVehicleSpecification::GetAdjustedSuspensionCompression(float compression, EFactoryType handling, cVehicleProperties *pProps, bool ignoredrawclamp) {
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal x;
	MAreal x;
}

bool CVehicleSpecification::VehicleAutobrakesButDoesNotSteer() {}

bool CVehicleSpecification::VehicleDoesNotCrumple() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleCannotDisintegrate() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleChassisDoesNotBreak() {}

bool CVehicleSpecification::VehicleSwapsMainColShapes() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleWheelTransformsParentAssumedIdentity() {}

bool CVehicleSpecification::VehicleIsACop() {}

bool CVehicleSpecification::VehicleHasSirenLights() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleHasSirenSounds() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleCannotBurnout() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleCanHave3DCollisionDebris() {}

bool CVehicleSpecification::VehicleWheelsCanDetachFromImpacts() {}

bool CVehicleSpecification::VehicleBreaksDownWhenWheelLost() {
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleCanGoCritical() {
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleHasWallcrawlingProblems() {}

float CVehicleSpecification::VehicleBulletproofness() {}

bool CVehicleSpecification::VehicleShouldAlwaysHaveFullCollision() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleNeverParks() {}

bool CVehicleSpecification::VehicleIsJitteryInsomniac() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

float CVehicleSpecification::VehicleBadlyDesignedForShootingBodgeRadius() {}

bool CVehicleSpecification::VehicleHasBizarreUndergroundWheelProblem() {}

bool CVehicleSpecification::VehicleOverloadsBurnoutControl() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleHasAPickupGateBoot() {}

bool CVehicleSpecification::VehicleLampsAreHighlyMorphSensitive() {}

bool CVehicleSpecification::VehicleBBoxMayBeFromTheWrongCollisionShape() {}

bool CVehicleSpecification::VehicleHas2in1SirenLights() {}

bool CVehicleSpecification::VehicleWheelsAreUndetachable() {}

bool CVehicleSpecification::VehicleIsUnhookableTrailer() {
	CVehicleSpecification *this;
	CVehicleSpecification *this;
}

bool CVehicleSpecification::VehicleIsARigTrailer() {}

bool CVehicleSpecification::VehicleRequiresForkliftExitHack() {}

bool CVehicleSpecification::VehicleDoesNotMorphUntilBlownUp() {}

cVehicleProperties* CVehicleSpecification::GetBaseHandlingCharacteristics(eVehicleType type) {}

cVehicleProperties* CVehicleSpecification::GetDefaultCarBaseHandlingCharacteristics() {}

cVehicleProperties* CVehicleSpecification::GetSuperCarHandling() {}

char* nCVehicleSpecification::GetVO3FileName(tVehicleModelUID muid, bool forwriting) {}

char* nCVehicleSpecification::GetVO3FileNameNoPath(tVehicleModelUID muid) {}

char* CVehicleSpecification::GetVO3FileName(tVehicleModelUID muid, bool forwriting) {
	char *pPathBuffer;
	static size_t pathlenR;
	static size_t pathlenW;
	size_t pathlen;
}

char* CVehicleSpecification::GetVO3FileNameNoPath(tVehicleModelUID muid) {}

creator_function_return_type hamster::CHamsterObjectCreator<IVehicleSpecificationInternal, IVehicleSpecification>::Create() {}

void IVehicleSpecificationInternal::~IVehicleSpecificationInternal(int __in_chrg) {}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleSpecification.cppdHaaaa() {}
