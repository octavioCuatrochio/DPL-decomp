// STATUS: NOT STARTED

#include "ParticleEffectSearchManager.h"

typedef ParticleEffectReference *TEffectListIterator;

struct SHamsterObject_OnHeap<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager> {
	SHamsterObject_OnHeap<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager>,hamster::SHamsterObject_InCage<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager,ECageType_End> > : SHamsterObject_OnHeap<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager> {
};

struct CHamsterObject<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager>,hamster::SHamsterObject_InCage<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager,ECageType_End> > {
};

struct CSingleton<CParticleEffectSearchManager,ESingletonType_ParticleEffectSearchManager,ECageType_End> : CHamsterObject<CParticleEffectSearchManager,hamster::ESingletonType,ESingletonType_ParticleEffectSearchManager,CParticleEffectSearchManager,ECageType_End> {
};

struct InserterNearestPred<SAttractorParticleEffect> {
	MAv4 m_search_centre;
	
	InserterNearestPred<SAttractorParticleEffect>& operator=();
	InserterNearestPred();
	InserterNearestPred();
	bool operator()(SAttractorParticleEffect *&lhs, SAttractorParticleEffect *&rhs);
	bool operator()();
};

struct ArrayInserterNearest<SAttractorParticleEffect> : ICollector {
	InserterNearestPred<SAttractorParticleEffect> m_pred;
	bool m_is_sorted;
	SAttractorParticleEffect **m_array;
	uint m_num_elements;
	uint m_max_elements;
	
	ArrayInserterNearest<SAttractorParticleEffect>& operator=();
	ArrayInserterNearest();
	/* vtable[1] */ virtual ArrayInserterNearest(ArrayInserterNearest<SAttractorParticleEffect>*, int, void);
	ArrayInserterNearest();
	/* vtable[2] */ virtual void AddResult(Base &attractor, float distSq_2d);
};

struct IgnoreSmashed<SAttractorParticleEffect> {
	Region *m_region;
	
	IgnoreSmashed<SAttractorParticleEffect>& operator=();
	IgnoreSmashed();
	IgnoreSmashed();
	bool operator()(Base &a);
};

struct AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> > : AccessorObjectBase {
	ICollector &m_collector;
	IgnoreSmashed<SAttractorParticleEffect> m_pred;
	
	AccessorObject();
	AccessorObject();
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> >& operator=();
	/* vtable[1] */ virtual void AddResult();
};

float PARTICLE_ATTRACTOR_SEARCH_DIST = 75.f;
float PARTICLE_ATTRACTOR_SEARCH_UPDATE_DIST = 1.5f;
unsigned int MIN_NUM_DYNAMIC_ATTRACTOR_PARTICLE_EFFECTS;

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

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> > virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> >::AddResult,
		/* .__delta2 = */ 4888
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::ArrayInserterNearest<SAttractorParticleEffect> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserterNearest<SAttractorParticleEffect>::~ArrayInserterNearest,
		/* .__delta2 = */ 4840
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserterNearest<SAttractorParticleEffect>::AddResult,
		/* .__delta2 = */ 4392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CParticleEffectSearchManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CParticleEffectSearchManager::~CParticleEffectSearchManager,
		/* .__delta2 = */ -31320
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CParticleEffectSearchManager::OnDataEvent,
		/* .__delta2 = */ -29648
	},
	/* [3] = */ {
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

CSingleton<CParticleEffectSearchManager,ESingletonType_ParticleEffectSearchManager,ECageType_End> singleton_particlesearchmanager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CParticleEffectSearchManager* CParticleEffectSearchManager::CParticleEffectSearchManager() {
	IDataObserver *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	uint128_t t1;
	uint128_t t2;
	CParticleEffectSearchManager *pToCopy;
	CParticleEffectSearchManager *from;
	CParticleEffectSearchManager *p;
	IDataObserver *from;
	DataObservee<33> *this;
	DataObservee<33> *this;
	SObserverData obs;
	DataObservee<33> *this;
	SObserverData observer;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
}

void CParticleEffectSearchManager::~CParticleEffectSearchManager(int __in_chrg) {
	CParticleEffectSearchManager *pToCopy;
	CParticleEffectSearchManager *from;
	CParticleEffectSearchManager *p;
	IDataObserver *from;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	size_t size;
	IDataObserver *this;
	int __in_chrg;
}

void CParticleEffectSearchManager::SearchForParticleEffects() {
	float fAttractorSearchDist;
	Search ParticleEffectSearch;
	uint uiMaxNumAttractors;
	SAttractorParticleEffect *pAttractors[40];
	ArrayInserterNearest<SAttractorParticleEffect> AttractorNearestInserter;
	TEffectListIterator CurItor;
	TEffectListIterator PrevItor;
	float radius;
	uint max_elements;
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> > accessor;
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> > *this;
	AccessorObjectBase *this;
	uint uiAttractor;
	ParticleEffectReference EffectRef;
	SAttractorParticleEffect *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	bool bFound;
	size_t index;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	bool bFound;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<ParticleEffectReference,45,ri::fuz_container_failure_policy> *this;
	PARTICLE_EFFECT_HANDLE *this;
	uint32_t uiEffectUID;
	size_t size;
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

bool attractor::pred::IgnoreSmashed<SAttractorParticleEffect>::operator()(Base &a) {
	Base *this;
	Base &rhs;
	Region *this;
}

bool attractor::InserterNearestPred<SAttractorParticleEffect>::operator()(SAttractorParticleEffect *&lhs, SAttractorParticleEffect *&rhs) {
	MAv4 diff1;
	MAv4 diff2;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
	MAreal result;
}

void void __make_heap<SAttractorParticleEffect **, attractor::InserterNearestPred<SAttractorParticleEffect>, SAttractorParticleEffect *, int>(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp) {
	ptrdiff_t __parent;
	SAttractorParticleEffect **__first;
	int __holeIndex;
	SAttractorParticleEffect *__value;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	int __secondChild;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect *__value;
	int __holeIndex;
	SAttractorParticleEffect **__first;
	int __parent;
}

void void __pop_heap_aux<SAttractorParticleEffect **, SAttractorParticleEffect *, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp) {
	SAttractorParticleEffect *__value;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect *__value;
	int __holeIndex;
	int __secondChild;
	int __holeIndex;
	SAttractorParticleEffect *__value;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	int __parent;
}

void void __partial_sort<SAttractorParticleEffect **, SAttractorParticleEffect *, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__middle, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp) {
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__i;
	SAttractorParticleEffect **__first;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__result;
	SAttractorParticleEffect *__value;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect *__value;
	int __holeIndex;
	SAttractorParticleEffect **__first;
	int __secondChild;
	SAttractorParticleEffect **__first;
	int __holeIndex;
	SAttractorParticleEffect *__value;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	int __parent;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__last;
}

void void __introsort_loop<SAttractorParticleEffect **, SAttractorParticleEffect *, int, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, int __depth_limit, InserterNearestPred<SAttractorParticleEffect> __comp) {
	SAttractorParticleEffect **__middle;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *&__a;
	SAttractorParticleEffect *&__b;
	SAttractorParticleEffect *&__c;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__first;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *__pivot;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__b;
	SAttractorParticleEffect **__b;
	SAttractorParticleEffect *__tmp;
}

void void __final_insertion_sort<SAttractorParticleEffect **, attractor::InserterNearestPred<SAttractorParticleEffect> >(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, InserterNearestPred<SAttractorParticleEffect> __comp) {
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__i;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *__val;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__result;
	SAttractorParticleEffect **__result;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *__val;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__next;
	SAttractorParticleEffect **__last;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__i;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *__val;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__next;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__i;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *__val;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__result;
	SAttractorParticleEffect **__result;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect **__last;
	SAttractorParticleEffect *__val;
	InserterNearestPred<SAttractorParticleEffect> __comp;
	SAttractorParticleEffect **__next;
}

SAttractorParticleEffect** SAttractorParticleEffect ** __lower_bound<SAttractorParticleEffect **, float, attractor::InserterNearestPred<SAttractorParticleEffect>, int>(SAttractorParticleEffect **__first, SAttractorParticleEffect **__last, float &__val, InserterNearestPred<SAttractorParticleEffect> __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	float rhs;
	MAv4 diff1;
	MAreal result;
}

void attractor::ArrayInserterNearest<SAttractorParticleEffect>::AddResult(Base &attractor, float distSq_2d) {
	Base &rhs;
	SAttractorParticleEffect **__first;
	SAttractorParticleEffect **__last;
	int __n;
	int __k;
	SAttractorParticleEffect *&lhs;
	float rhs;
	MAv4 diff1;
	MAreal result;
	SAttractorParticleEffect **where;
	SAttractorParticleEffect **i;
	Base &rhs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IDataObserver::~IDataObserver(int __in_chrg) {}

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

void CParticleEffectSearchManager::Step() {
	MAreal result;
}

void CParticleEffectSearchManager::Draw() {}

void attractor::ArrayInserterNearest<SAttractorParticleEffect>::~ArrayInserterNearest(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

void CParticleEffectSearchManager::OnDataEvent(void *event_data, void *user_data) {
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
}

void attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> >::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectSearchManager, CParticleEffectSearchManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectSearchManager.cpp9Iaaaa() {}
