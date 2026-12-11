// STATUS: NOT STARTED

#include "LightingEnvironment.h"

struct SAttractorStreetLight {
	Base m_base;
	Direction m_direction;
	RegionId m_region_id;
	InstanceIndex m_instance_index;
	Colour m_light_colour;
	uint16_t m_projected_mesh_index;
	
	SAttractorStreetLight& operator=();
	SAttractorStreetLight();
	SAttractorStreetLight();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	MAv4 GetDirection();
	RegionId GetRegionId();
	uint32_t GetInstanceIndex();
	MAv4 GetLightColour();
	uint32_t GetProjectedMeshIndex();
	void SetProjectedMeshIndex();
};

typedef uint8_t SampleIndex;

struct LightSourceFinderPred {
	LightSourceFinderPred& operator=();
	LightSourceFinderPred();
	LightSourceFinderPred();
	bool operator()();
	bool operator()();
	bool operator()();
	bool operator()();
};

struct LightSourceFinder : ICollector {
	TLightSources &m_source;
	TLightVolumes &m_volumes;
	LightSourceFinderPred m_pred;
	MAv4 m_search_centre;
	unsigned int m_crc;
	bool m_is_night_time;
	bool m_sources_is_sorted;
	bool m_volumes_is_sorted;
	
	/* vtable[1] */ virtual LightSourceFinder(TLightSources &source, TLightVolumes &volumes, MAv4 search_centre, bool is_night_time);
	LightSourceFinder();
	LightSourceFinder();
	LightSourceFinder& operator=();
	/* vtable[2] */ virtual void AddResult(Base &attractor, MAreal distSq_2d);
	MAreal FindDistanceSq(MAm4ref orientation, MAv4ref radius, MAv4ref to_centre);
	LightSource GetLightSource(SAttractorStreetLight &streetlight, MAreal distSq_2d);
	LightVolume GetLightVolume(MAm4ref orientation, MAv4ref radius, MAv4ref position, MAv4ref colour, float distSq_3d);
};

struct SHamsterObject_OnHeap<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment> {
	SHamsterObject_OnHeap<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment>,hamster::SHamsterObject_InCage<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment,ECageType_End> > : SHamsterObject_OnHeap<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment> {
};

struct CHamsterObject<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment>,hamster::SHamsterObject_InCage<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment,ECageType_End> > {
};

struct CSingleton<LightingEnvironment,ESingletonType_LightingEnvironment,ECageType_End> : CHamsterObject<LightingEnvironment,hamster::ESingletonType,ESingletonType_LightingEnvironment,LightingEnvironment,ECageType_End> {
};

struct IgnoreSmashed<SAttractorStreetLight> {
	Region *m_region;
	
	IgnoreSmashed<SAttractorStreetLight>& operator=();
	IgnoreSmashed();
	IgnoreSmashed();
	bool operator()();
};

struct AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> > : AccessorObjectBase {
	ICollector &m_collector;
	IgnoreSmashed<SAttractorStreetLight> m_pred;
	
	AccessorObject();
	AccessorObject();
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> >& operator=();
	/* vtable[1] */ virtual void AddResult();
};

float lighting_env::g_light_radius = 15.f;
float lighting_env::g_light_power = 15.f;
float lighting_env::g_light_fadeout_time;

CrcTable _Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui.0$s_table = {
	/* .m_table = */ {
		/* [0] = */ 0,
		/* [1] = */ 0,
		/* [2] = */ 0,
		/* [3] = */ 0,
		/* [4] = */ 0,
		/* [5] = */ 0,
		/* [6] = */ 0,
		/* [7] = */ 0,
		/* [8] = */ 0,
		/* [9] = */ 0,
		/* [10] = */ 0,
		/* [11] = */ 0,
		/* [12] = */ 0,
		/* [13] = */ 0,
		/* [14] = */ 0,
		/* [15] = */ 0,
		/* [16] = */ 0,
		/* [17] = */ 0,
		/* [18] = */ 0,
		/* [19] = */ 0,
		/* [20] = */ 0,
		/* [21] = */ 0,
		/* [22] = */ 0,
		/* [23] = */ 0,
		/* [24] = */ 0,
		/* [25] = */ 0,
		/* [26] = */ 0,
		/* [27] = */ 0,
		/* [28] = */ 0,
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
		/* [255] = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> > virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> >::AddResult,
		/* .__delta2 = */ -20912
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type LightingEnvironment virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LightingEnvironment::~LightingEnvironment,
		/* .__delta2 = */ 17000
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LightingEnvironment::OnDataEvent,
		/* .__delta2 = */ 28264
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type lighting_env::LightSourceFinder virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &lighting_env::LightSourceFinder::~LightSourceFinder,
		/* .__delta2 = */ -20320
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &lighting_env::LightSourceFinder::AddResult,
		/* .__delta2 = */ 25368
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IDataObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IDataObserver::~IDataObserver,
		/* .__delta2 = */ 9600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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

CSingleton<LightingEnvironment,ESingletonType_LightingEnvironment,ECageType_End> singleton_LightingEnvironment;
Handle lighting_env::InvalidHandle;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

LightingEnvironment* LightingEnvironment::LightingEnvironment() {
	IDataObserver *this;
	uint128_t t1;
	uint128_t t2;
	Sample *s;
	link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &what;
}

void LightingEnvironment::~LightingEnvironment(int __in_chrg) {
	LightingEnvironment *pToCopy;
	LightingEnvironment *from;
	LightingEnvironment *p;
	IDataObserver *from;
	Sample *this;
	link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> *this;
	Sample *this;
	link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> *this;
	size_t size;
	size_t size;
	IDataObserver *this;
	int __in_chrg;
}

WSGridLocation& LightingEnvironment::GetGridCentre(WSGridLocation &ws_grid_location) {
	LightingEnvironment *this;
	WSGridLocation &ws_grid_location;
	MAreal result;
	MAreal result;
	MAreal result;
}

bool LightingEnvironment::FindLightSources(WSGridLocation &grid_centre) {
	LightSourceFinder finder;
	LightingEnvironment *this;
	WSGridLocation location;
	uint128_t t1;
	uint128_t t2;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	size_t size;
	Search search;
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> > accessor;
	Search search;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
}

void LightingEnvironment::Step() {
	WSGridLocation new_grid_centre;
	WSGridLocation diff;
	LightingEnvironment *this;
	WSGridLocation &grid_centre;
	Sample *s_end;
	Sample *s;
	LightSource *l;
	LightSource *light;
	uint32_t issue;
}

void LightingEnvironment::ReCentreGrid(WSGridLocation &grid_centre) {
	Sample *s;
	Sample *s_end;
	WSGridLocation ws_location;
	LightingEnvironment *this;
	WSGridLocation location;
	WSGridLocation &grid_centre;
	WSGridLocation diff;
	WSGridLocation &rhs;
	LightingEnvironment *this;
	WSGridLocation location;
	GridIndex index;
	WSGridLocation diff;
	WSGridLocation &rhs;
}

Illumination& LightingEnvironment::Illuminate(MAv4ref where, Illumination &illumination) {
	WSGridLocation ws_grid_where;
	LightingEnvironment *this;
	MAreal result;
	MAreal result;
	MAreal result;
	LightingEnvironment *this;
	WSGridLocation location;
	WSGridLocation diff;
	Sample sample;
	uint128_t t1;
	uint128_t t2;
}

void LightingEnvironment::UpdateLight(Handle handle, DynamicLightSettings &new_settings) {
	LightingEnvironment *this;
	Handle handle;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	LightSource *this;
	MAreal radius;
	LightSource *this;
	MAreal decay_time;
}

Sample& LightingEnvironment::BlendedSample(MAv4ref where, Sample &sample) {
	StackSample result;
	MAreal blend_out;
	MAreal dx;
	MAreal dy;
	MAreal dz;
	MAreal x;
	MAreal y;
	MAreal z;
	int grid_x;
	int grid_y;
	int grid_z;
	MAreal weight_x;
	MAreal weight_y;
	MAreal weight_z;
	StackSample s000;
	StackSample s001;
	StackSample s010;
	StackSample s011;
	StackSample s100;
	StackSample s101;
	StackSample s110;
	StackSample s111;
	StackSample zero_sample;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	Sample *this;
	link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal x;
	MAreal x;
	MAreal x;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	LightingEnvironment *this;
	MAreal t;
	LightingEnvironment *this;
	MAreal t;
	LightingEnvironment *this;
	MAreal t;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
}

Sample& LightingEnvironment::GetSample(int x, int y, int z) {
	WSGridLocation location;
	GridIndex index;
	LightingEnvironment *this;
	WSGridLocation location;
	WSGridLocation diff;
	LightingEnvironment *this;
	WSGridLocation location;
	SampleIndex sample_index;
	StackSample sam;
	WSGridLocation sample_location;
	LightingEnvironment *this;
	WSGridLocation location;
	GridIndex index;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	LightingEnvironment *this;
	WSGridLocation location;
	uint128_t t1;
	uint128_t t2;
}

bool LightingEnvironment::TakeSample(MAv4ref where, StackSample &sample, LightSource *first, LightSource *last) {
	bool was_lit;
	WSGridLocation ws_grid_where;
	MAv4 *this;
	MAreal light_count;
	MAreal total_intensity;
	LightSource *l;
	MAv4 light_direction;
	MAreal result;
	MAreal dist;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal s;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	LightingEnvironment *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 *this;
}

void LightingEnvironment::ApplyLightVolumes(Illumination &illumination, MAv4ref where) {
	float contrib;
	MAv4 *this;
	LightVolume *v;
	size_t index;
	MAv4 to_volume_scaled;
	float scaled_dist;
	float t;
	int i;
	MAv4 *this;
	MAint i;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAreal s;
	MAv4 *this;
	MAreal dummy;
}

void lighting_env::LightSourceFinder::AddResult(Base &attractor, MAreal distSq_2d) {
	Base &rhs;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	LightSource *__first;
	int __n;
	int __k;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	MAm4 orientation;
	MAreal distSq_3d;
	Base &rhs;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	LightVolume *__first;
	int __n;
	int __k;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	Base *this;
}

MAreal lighting_env::LightSourceFinder::FindDistanceSq(MAm4ref orientation, MAv4ref radius, MAv4ref to_centre) {
	float dist[3];
	float distSq;
	MAm4 *this;
	MAreal result;
	MAm4 *this;
	MAreal result;
	MAm4 *this;
	MAreal result;
	int i;
	float d;
	MAint i;
	MAreal result;
}

LightSource lighting_env::LightSourceFinder::GetLightSource(SAttractorStreetLight &streetlight, MAreal distSq_2d) {
	LightSource source;
	SAttractorStreetLight *this;
	SAttractorStreetLight *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal radius;
}

LightVolume lighting_env::LightSourceFinder::GetLightVolume(MAm4ref orientation, MAv4ref radius, MAv4ref position, MAv4ref colour, float distSq_3d) {
	MAm4 unitcell_to_volume;
	LightVolume volume;
	MAm4 *this;
	MAreal result;
	MAreal dummy;
	MAm4 *this;
	MAreal result;
	MAreal dummy;
	MAm4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

unsigned int unsigned int ri_detail::crc2<void>(void *data, unsigned int data_size, unsigned int initial_value) {
	unsigned int *table_end;
	unsigned int *table;
	unsigned int i;
	unsigned int value;
	int j;
}

SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val) {
	ptrdiff_t __trip_count;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
}

void void __adjust_heap<lighting_env::LightSource *, int, lighting_env::LightSource, lighting_env::LightSourceFinderPred>(LightSource *__first, int __holeIndex, int __len, LightSource __value, LightSourceFinderPred __comp) {
	int __topIndex;
	int __secondChild;
	LightSource &lhs;
	LightSource &rhs;
	LightSource *__first;
	int __holeIndex;
	int __topIndex;
	LightSource __value;
	int __parent;
	LightSource &lhs;
}

void void __partial_sort<lighting_env::LightSource *, lighting_env::LightSource, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__middle, LightSource *__last, LightSourceFinderPred __comp) {
	LightSource *__last;
	LightSource *__last;
	ptrdiff_t __parent;
	LightSource *__i;
	LightSource &lhs;
	LightSource &rhs;
	LightSource *__first;
	LightSource *__last;
	LightSource *__result;
	LightSource __value;
	LightSource *__last;
	LightSource __value;
	LightSource *__first;
}

void void __introsort_loop<lighting_env::LightSource *, lighting_env::LightSource, int, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__last, int __depth_limit, LightSourceFinderPred __comp) {
	LightSource *__middle;
	LightSource *__last;
	LightSource &__a;
	LightSource &__b;
	LightSource &__c;
	LightSource &rhs;
	LightSource &lhs;
	LightSource &rhs;
	LightSource &lhs;
	LightSource &rhs;
	LightSource &lhs;
	LightSource &rhs;
	LightSource &lhs;
	LightSource &rhs;
	LightSource &lhs;
	LightSource *__first;
	LightSource *__last;
	LightSource __pivot;
	LightSource &lhs;
	LightSource &rhs;
	LightSource *__b;
	LightSource *__b;
	LightSource __tmp;
}

void void __linear_insert<lighting_env::LightSource *, lighting_env::LightSource, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__last, LightSourceFinderPred __comp) {
	LightSource __val;
	LightSource &rhs;
	LightSource *__first;
	LightSource *__last;
	LightSource *__result;
	LightSource *__result;
	LightSource *__last;
	LightSource *__first;
	LightSource *__first;
	ptrdiff_t __n;
	LightSource *__last;
	LightSource __val;
	LightSource *__next;
	LightSource &rhs;
}

void void __final_insertion_sort<lighting_env::LightSource *, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__last, LightSourceFinderPred __comp) {
	LightSource *__last;
	LightSource *__i;
	LightSource *__last;
	LightSource *__last;
	LightSource *__i;
	LightSource *__last;
	LightSource __val;
	LightSource *__next;
	LightSource &rhs;
	LightSource *__last;
	LightSource *__i;
}

void void __adjust_heap<lighting_env::LightVolume *, int, lighting_env::LightVolume, lighting_env::LightSourceFinderPred>(LightVolume *__first, int __holeIndex, int __len, LightVolume __value, LightSourceFinderPred __comp) {
	int __topIndex;
	int __secondChild;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume *__first;
	int __holeIndex;
	int __topIndex;
	LightVolume __value;
	int __parent;
	LightVolume &lhs;
}

void void __partial_sort<lighting_env::LightVolume *, lighting_env::LightVolume, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__middle, LightVolume *__last, LightSourceFinderPred __comp) {
	LightVolume *__last;
	LightVolume *__last;
	ptrdiff_t __parent;
	LightVolume *__i;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume *__first;
	LightVolume *__last;
	LightVolume *__result;
	LightVolume __value;
	LightVolume *__last;
	LightVolume *__first;
	LightVolume __value;
	LightVolume *__last;
}

void void __introsort_loop<lighting_env::LightVolume *, lighting_env::LightVolume, int, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__last, int __depth_limit, LightSourceFinderPred __comp) {
	LightVolume *__middle;
	LightVolume *__last;
	LightVolume &__a;
	LightVolume &__b;
	LightVolume &__c;
	LightVolume &rhs;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume &lhs;
	LightVolume *__first;
	LightVolume *__last;
	LightVolume __pivot;
	LightVolume &lhs;
	LightVolume &rhs;
	LightVolume *__b;
	LightVolume *__b;
	LightVolume __tmp;
}

void void __linear_insert<lighting_env::LightVolume *, lighting_env::LightVolume, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__last, LightSourceFinderPred __comp) {
	LightVolume __val;
	LightVolume &rhs;
	LightVolume *__first;
	LightVolume *__last;
	LightVolume *__last;
	LightVolume *__first;
	LightVolume *__first;
	LightVolume *__last;
	LightVolume *__result;
	ptrdiff_t __n;
	LightVolume *__last;
	LightVolume __val;
	LightVolume *__next;
	LightVolume &rhs;
}

void void __final_insertion_sort<lighting_env::LightVolume *, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__last, LightSourceFinderPred __comp) {
	LightVolume *__last;
	LightVolume *__i;
	LightVolume *__last;
	LightVolume *__last;
	LightVolume *__i;
	LightVolume *__last;
	LightVolume __val;
	LightVolume *__next;
	LightVolume &rhs;
	LightVolume *__last;
	LightVolume *__i;
}

void attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> >::AddResult(Base &attractor, float distSq) {
	IgnoreSmashed<SAttractorStreetLight> *this;
	Base &a;
	Base *this;
	Base &rhs;
	Region *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void MAm4::invertHomogenous(MAm4 &rhs) {
	float m[16];
	MAv4 v;
	float det;
	float oodet;
	MAm4 *this;
	MAv4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAm4 *this;
	MAreal w;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAm4 *this;
}

void IDataObserver::~IDataObserver(int __in_chrg) {}

SColour32 ri::operator*(SColour32 &lhs, MAreal s) {
	SColour32 c;
}

void lighting_env::LightSourceFinder::~LightSourceFinder(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

LightSourceFinder* lighting_env::LightSourceFinder::LightSourceFinder(TLightSources &source, TLightVolumes &volumes, MAv4 search_centre, bool is_night_time) {
	ICollector *this;
	IInterface *this;
}

Sample& lighting_env::Sample::operator=(StackSample &sam) {
	MAv4 clamped_colour;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

MAv4ref LightingEnvironment::GetMoodAmbient() {}

void LightingEnvironment::UpdateLightPosition(Handle handle, MAv4ref position) {}

void LightingEnvironment::UpdateLightColour(Handle handle, MAv4ref colour) {
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void LightingEnvironment::UpdateLightPower(Handle handle, MAreal power) {}

void LightingEnvironment::UpdateLightRadius(Handle handle, MAreal radius) {
	LightSource *this;
	MAreal radius;
}

void LightingEnvironment::UpdateLightDecay(Handle handle, MAreal decay_time) {
	LightSource *this;
	MAreal decay_time;
}

MAreal LightingEnvironment::Fade(MAreal t) {}

GridIndex LightingEnvironment::GetGridIndex(WSGridLocation location) {}

WSGridLocation& LightingEnvironment::GetWSGridLocation(MAv4ref where, WSGridLocation &ws_grid_location) {
	MAreal result;
	MAreal result;
	MAreal result;
}

bool LightingEnvironment::IsWithinGrid(WSGridLocation location, WSGridLocation &grid_centre) {
	WSGridLocation diff;
	WSGridLocation &rhs;
}

WSGridLocation& LightingEnvironment::GetWSGridLocationModulus(WSGridLocation &location, WSGridLocation &ws_grid_location) {}

MAv4 LightingEnvironment::GetWSPosition(WSGridLocation location) {
	uint128_t t2;
	uint128_t t1;
}

bool LightingEnvironment::IsValidHandle(Handle handle) {}

void DataObservee<33>::UnregisterObserver(CAutoPtr<IDataObserver,int> observer) {
	SObserverData obs;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	SObserverData *from;
	size_t size;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
}

void LightingEnvironment::Initialise() {
	WSGridLocation grid_centre;
	LightingEnvironment *pToCopy;
	LightingEnvironment *from;
	LightingEnvironment *p;
	IDataObserver *from;
	LightSource *l;
	LightSource *l_end;
}

void LightingEnvironment::ResetGrid(WSGridLocation &grid_centre) {
	Sample *s;
	Sample *s_end;
}

void LightingEnvironment::SetEnvironmentConstants(MAv4 ambient, bool is_night_time) {
	LightingEnvironment *this;
	WSGridLocation &grid_centre;
	Sample *s_end;
	Sample *s;
}

void LightingEnvironment::Illuminate(MAv4ref where, SLitStaticInstance &instance) {
	Illumination illumination;
}

Handle LightingEnvironment::CreateLight(DynamicLightSettings &create) {
	LightSource *light;
	LightSource *lowest_power;
	LightSource *l;
	LightSource *l_end;
	LightSource *this;
	LightSource *light;
	uint32_t issue;
	LightSource *light;
	uint32_t issue;
	Handle *this;
	LightSource *light;
	uint32_t issue;
}

void LightingEnvironment::DeleteLight(Handle handle) {
	Handle handle;
}

void LightingEnvironment::OnDataEvent(void *event_data, void *user_data) {
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	LightingEnvironment *this;
	WSGridLocation &grid_centre;
	Sample *s_end;
	Sample *s;
}

void LightingEnvironment::AddInfluenceFromDynamicLights(MAv4ref where, StackSample &sample) {
	StackSample dyn_sample;
}

StackSample& LightingEnvironment::Lerp(StackSample &result, MAreal t, StackSample &lhs, StackSample &rhs) {
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
	MAreal s;
	MAreal s;
	MAv4 *this;
}

LightSource* fuz::fixed_vector<lighting_env::LightSource, 20, ri::fuz_container_failure_policy>::insert(LightSource *at, LightSource &val) {
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	LightSource &val;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	LightSource &from;
	size_t num_to_move;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	LightSource *to_iterator;
	LightSource *from_iterator;
}

LightVolume* fuz::fixed_vector<lighting_env::LightVolume, 5, ri::fuz_container_failure_policy>::insert(LightVolume *at, LightVolume &val) {
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	LightVolume &val;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	LightVolume &from;
	size_t num_to_move;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> *this;
	size_t size;
	LightVolume *to_iterator;
	LightVolume *from_iterator;
}

void void ri::chain::unlink<lighting_env::Sample, ri::chain::impl::DefaultGroupId>(link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::insert<lighting_env::Sample, ri::chain::impl::DefaultGroupId>(link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &where, link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &what) {}

LightSource* lighting_env::LightSource * __lower_bound<lighting_env::LightSource *, float, lighting_env::LightSourceFinderPred, int>(LightSource *__first, LightSource *__last, float &__val, LightSourceFinderPred __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	float rhs;
}

LightVolume* lighting_env::LightVolume * __lower_bound<lighting_env::LightVolume *, float, lighting_env::LightSourceFinderPred, int>(LightVolume *__first, LightVolume *__last, float &__val, LightSourceFinderPred __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	float rhs;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<LightingEnvironment, LightingEnvironment>::Create() {}

void DataObservee<33>::RegisterObserver(CAutoPtr<IDataObserver,int> observer) {
	DataObservee<33> *this;
	SObserverData obs;
	SObserverData observer;
	DataObservee<33> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_LightingEnvironment_LightingEnvironment.cpp1Caaaa() {}
