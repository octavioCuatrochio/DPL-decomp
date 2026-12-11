// STATUS: NOT STARTED

#include "COverheadMap.h"

struct SHamsterObject_OnHeap<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap> {
	SHamsterObject_OnHeap<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap>,hamster::SHamsterObject_InCage<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap,ECageType_End> > : SHamsterObject_OnHeap<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap> {
};

struct CHamsterObject<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap>,hamster::SHamsterObject_InCage<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap,ECageType_End> > {
};

struct CFactory<COverheadMap,EFactoryType_OverheadMap,ECageType_End> : CHamsterObject<COverheadMap,hamster::EFactoryType,EFactoryType_OverheadMap,COverheadMap,ECageType_End> {
};

signed char COverheadMap::m_mapLookup78[121] = {
	/* [0] = */ -1,
	/* [1] = */ -1,
	/* [2] = */ -1,
	/* [3] = */ -1,
	/* [4] = */ -1,
	/* [5] = */ -1,
	/* [6] = */ -1,
	/* [7] = */ -1,
	/* [8] = */ -1,
	/* [9] = */ -1,
	/* [10] = */ -1,
	/* [11] = */ -1,
	/* [12] = */ -1,
	/* [13] = */ -1,
	/* [14] = */ -1,
	/* [15] = */ -1,
	/* [16] = */ -1,
	/* [17] = */ -1,
	/* [18] = */ -1,
	/* [19] = */ -1,
	/* [20] = */ -1,
	/* [21] = */ -1,
	/* [22] = */ -1,
	/* [23] = */ -1,
	/* [24] = */ -1,
	/* [25] = */ 17,
	/* [26] = */ 18,
	/* [27] = */ 19,
	/* [28] = */ -1,
	/* [29] = */ -1,
	/* [30] = */ -1,
	/* [31] = */ -1,
	/* [32] = */ -1,
	/* [33] = */ -1,
	/* [34] = */ -1,
	/* [35] = */ -1,
	/* [36] = */ 20,
	/* [37] = */ 21,
	/* [38] = */ 22,
	/* [39] = */ 23,
	/* [40] = */ 24,
	/* [41] = */ -1,
	/* [42] = */ -1,
	/* [43] = */ -1,
	/* [44] = */ -1,
	/* [45] = */ -1,
	/* [46] = */ -1,
	/* [47] = */ 25,
	/* [48] = */ 26,
	/* [49] = */ 27,
	/* [50] = */ 28,
	/* [51] = */ 29,
	/* [52] = */ -1,
	/* [53] = */ -1,
	/* [54] = */ -1,
	/* [55] = */ -1,
	/* [56] = */ -1,
	/* [57] = */ -1,
	/* [58] = */ 30,
	/* [59] = */ 31,
	/* [60] = */ 32,
	/* [61] = */ 33,
	/* [62] = */ 34,
	/* [63] = */ 35,
	/* [64] = */ -1,
	/* [65] = */ -1,
	/* [66] = */ -1,
	/* [67] = */ -1,
	/* [68] = */ 36,
	/* [69] = */ 37,
	/* [70] = */ 38,
	/* [71] = */ 39,
	/* [72] = */ 40,
	/* [73] = */ 41,
	/* [74] = */ 42,
	/* [75] = */ -1,
	/* [76] = */ -1,
	/* [77] = */ -1,
	/* [78] = */ -1,
	/* [79] = */ -1,
	/* [80] = */ 43,
	/* [81] = */ 44,
	/* [82] = */ 45,
	/* [83] = */ 46,
	/* [84] = */ 47,
	/* [85] = */ 48,
	/* [86] = */ -1,
	/* [87] = */ -1,
	/* [88] = */ -1,
	/* [89] = */ -1,
	/* [90] = */ -1,
	/* [91] = */ -1,
	/* [92] = */ 49,
	/* [93] = */ 50,
	/* [94] = */ 51,
	/* [95] = */ 52,
	/* [96] = */ -1,
	/* [97] = */ -1,
	/* [98] = */ -1,
	/* [99] = */ -1,
	/* [100] = */ -1,
	/* [101] = */ -1,
	/* [102] = */ -1,
	/* [103] = */ 16,
	/* [104] = */ -1,
	/* [105] = */ -1,
	/* [106] = */ -1,
	/* [107] = */ -1,
	/* [108] = */ -1,
	/* [109] = */ -1,
	/* [110] = */ -1,
	/* [111] = */ -1,
	/* [112] = */ -1,
	/* [113] = */ -1,
	/* [114] = */ -1,
	/* [115] = */ -1,
	/* [116] = */ -1,
	/* [117] = */ -1,
	/* [118] = */ -1,
	/* [119] = */ -1,
	/* [120] = */ -1
};

signed char COverheadMap::m_mapLookup06[121] = {
	/* [0] = */ -1,
	/* [1] = */ -1,
	/* [2] = */ -1,
	/* [3] = */ -1,
	/* [4] = */ -1,
	/* [5] = */ -1,
	/* [6] = */ -1,
	/* [7] = */ -1,
	/* [8] = */ -1,
	/* [9] = */ -1,
	/* [10] = */ -1,
	/* [11] = */ -1,
	/* [12] = */ -1,
	/* [13] = */ -1,
	/* [14] = */ -1,
	/* [15] = */ -1,
	/* [16] = */ -1,
	/* [17] = */ -1,
	/* [18] = */ -1,
	/* [19] = */ -1,
	/* [20] = */ -1,
	/* [21] = */ -1,
	/* [22] = */ -1,
	/* [23] = */ -1,
	/* [24] = */ -1,
	/* [25] = */ 17,
	/* [26] = */ 18,
	/* [27] = */ 19,
	/* [28] = */ -1,
	/* [29] = */ -1,
	/* [30] = */ -1,
	/* [31] = */ -1,
	/* [32] = */ -1,
	/* [33] = */ -1,
	/* [34] = */ -1,
	/* [35] = */ -1,
	/* [36] = */ 20,
	/* [37] = */ 21,
	/* [38] = */ 22,
	/* [39] = */ 23,
	/* [40] = */ 24,
	/* [41] = */ -1,
	/* [42] = */ -1,
	/* [43] = */ -1,
	/* [44] = */ -1,
	/* [45] = */ -1,
	/* [46] = */ -1,
	/* [47] = */ 25,
	/* [48] = */ 26,
	/* [49] = */ 27,
	/* [50] = */ 28,
	/* [51] = */ 29,
	/* [52] = */ -1,
	/* [53] = */ -1,
	/* [54] = */ -1,
	/* [55] = */ -1,
	/* [56] = */ -1,
	/* [57] = */ -1,
	/* [58] = */ 30,
	/* [59] = */ 31,
	/* [60] = */ 32,
	/* [61] = */ 33,
	/* [62] = */ 34,
	/* [63] = */ 35,
	/* [64] = */ -1,
	/* [65] = */ -1,
	/* [66] = */ -1,
	/* [67] = */ -1,
	/* [68] = */ 36,
	/* [69] = */ 37,
	/* [70] = */ 38,
	/* [71] = */ 39,
	/* [72] = */ 40,
	/* [73] = */ 41,
	/* [74] = */ 42,
	/* [75] = */ -1,
	/* [76] = */ -1,
	/* [77] = */ -1,
	/* [78] = */ -1,
	/* [79] = */ -1,
	/* [80] = */ 43,
	/* [81] = */ 44,
	/* [82] = */ 45,
	/* [83] = */ 46,
	/* [84] = */ 47,
	/* [85] = */ 48,
	/* [86] = */ -1,
	/* [87] = */ -1,
	/* [88] = */ -1,
	/* [89] = */ -1,
	/* [90] = */ -1,
	/* [91] = */ -1,
	/* [92] = */ 49,
	/* [93] = */ 50,
	/* [94] = */ 51,
	/* [95] = */ 52,
	/* [96] = */ -1,
	/* [97] = */ -1,
	/* [98] = */ -1,
	/* [99] = */ -1,
	/* [100] = */ -1,
	/* [101] = */ -1,
	/* [102] = */ -1,
	/* [103] = */ 16,
	/* [104] = */ -1,
	/* [105] = */ -1,
	/* [106] = */ -1,
	/* [107] = */ -1,
	/* [108] = */ -1,
	/* [109] = */ -1,
	/* [110] = */ -1,
	/* [111] = */ -1,
	/* [112] = */ -1,
	/* [113] = */ -1,
	/* [114] = */ -1,
	/* [115] = */ -1,
	/* [116] = */ -1,
	/* [117] = */ -1,
	/* [118] = */ -1,
	/* [119] = */ -1,
	/* [120] = */ -1
};

__vtbl_ptr_type COverheadMap::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &COverheadMap::~COverheadMap,
		/* .__delta2 = */ -13264
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &COverheadMap::ProcessCommand,
		/* .__delta2 = */ 17104
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type COverheadMap virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COverheadMap::~COverheadMap,
		/* .__delta2 = */ -13264
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COverheadMap::Draw,
		/* .__delta2 = */ 13112
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<COverheadMap,EFactoryType_OverheadMap,ECageType_End> factory_OverheadMap;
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

COverheadMap* COverheadMap::COverheadMap() {
	IDrawToViewport *this;
	IInterface *this;
	CMapMarkers *this;
}

bool COverheadMap::Initialise(COverlays *pOverlays) {
	SGameOverlaySpec *pSpec;
	int overheadMapID;
	int northIconID;
	SDirLight dirLight;
	MAv4 colour;
	float x;
	float y;
	float w;
	float h;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	COverheadMap *pToCopy;
	COverheadMap *from;
	COverheadMap *p;
	IDrawToViewport *from;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	COverheadMap *pToCopy;
	COverheadMap *from;
	COverheadMap *p;
}

void COverheadMap::Release() {
	COverheadMap *pToCopy;
	COverheadMap *from;
	COverheadMap *p;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IViewport,int> *this;
}

void COverheadMap::Step() {
	int counter;
	static int ptab[16] = {
		/* [0] = */ 255,
		/* [1] = */ 240,
		/* [2] = */ 170,
		/* [3] = */ 120,
		/* [4] = */ 80,
		/* [5] = */ 55,
		/* [6] = */ 38,
		/* [7] = */ 23,
		/* [8] = */ 13,
		/* [9] = */ 10,
		/* [10] = */ 0,
		/* [11] = */ 0,
		/* [12] = */ 0,
		/* [13] = */ 0,
		/* [14] = */ 0,
		/* [15] = */ 0
	};
	uint128_t t1;
	uint128_t t2;
	static int ptab[12] = {
		/* [0] = */ 255,
		/* [1] = */ 255,
		/* [2] = */ 240,
		/* [3] = */ 170,
		/* [4] = */ 120,
		/* [5] = */ 80,
		/* [6] = */ 55,
		/* [7] = */ 38,
		/* [8] = */ 23,
		/* [9] = */ 13,
		/* [10] = */ 10,
		/* [11] = */ 0
	};
	int index;
	float intensity;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void COverheadMap::Reset() {
	float x;
	float y;
	float w;
	float h;
	uint128_t t1;
	uint128_t t2;
}

void COverheadMap::SetZoomed(bool zoomed) {
	float x;
	float y;
	float w;
	float h;
}

void COverheadMap::AddItem(SMapItem &item) {}

void COverheadMap::Draw(CAutoPtr<IViewport,int> piViewport) {
	SSpriteInstance si;
	Sprite spr;
	SLitStaticInstance instance;
	MAm4 matrix;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
	MAreal result;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	int y;
	int x;
	uint128_t t1;
	uint128_t t2;
	int px1;
	int px2;
	int py2;
	MAreal result;
	MAreal result;
	int y;
	int x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void COverheadMap::CheckCameraPosition() {}

void COverheadMap::AddTargetArrow(SMapItem &item) {
	MAm4 mat;
	MAv4 p1;
	MAv4 p2;
	MAv4 p3;
	MAv4 pos;
	MAv2 tripos[5];
	float dist;
	float length;
	SStripVertexPNTC *pVerts;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	MAreal result;
	MAreal result;
	MAreal y;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAreal rhs;
	MAv2 result;
	MAreal rhs;
}

void COverheadMap::DrawTargetDirections(CAutoPtr<IViewport,int> piViewport) {
	float dist;
	int i;
	SLitStaticInstance instance;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t2;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void MAm4::setZRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void COverheadMap::~COverheadMap(int __in_chrg) {
	IDrawToViewport *this;
	IInterface *this;
}

bool COverheadMap::IsEnabled() {}

bool COverheadMap::IsZoomed() {}

float COverheadMap::GetZoomLevel() {}

float COverheadMap::GetDefaultZoomLevel() {}

void COverheadMap::SetMapMarker(MAv4 _position) {}

void COverheadMap::Enable(bool on) {}

void COverheadMap::SetZoomLevel(float zoom) {}

void COverheadMap::ResetItems() {}

bool COverheadMap::GetItem(SMapItem &item) {}

bool COverheadMap::GetItem(int index, SMapItem &item) {}

int COverheadMap::GetNumItems() {}

void COverheadMap::SetSelectedItem(int index) {}

void COverheadMap::SetCopsAware(bool bAware) {}

float COverheadMap::CalcOrientation(float lastOrientation, float currOrientation) {
	float fraction;
}

void COverheadMap::DrawTargetArrows(CAutoPtr<IViewport,int> piViewport) {
	MAm4 tm;
	int i;
}

void COverheadMap::ProcessCommand(char *szCommand, char *szParams) {}

creator_function_return_type hamster::CHamsterObjectCreator<COverheadMap, COverheadMap>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Overlays_COverheadMap.cppcQaaaa() {}
