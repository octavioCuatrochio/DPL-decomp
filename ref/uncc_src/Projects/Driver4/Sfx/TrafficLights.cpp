// STATUS: NOT STARTED

#include "TrafficLights.h"

struct SAttractorTrafficLight {
	Base m_base;
	Direction m_direction;
	RegionId m_region_id;
	InstanceIndex m_instance_index;
	uint16_t m_traffic_light_index_hi;
	uint16_t m_traffic_light_index_lo;
	
	SAttractorTrafficLight& operator=();
	SAttractorTrafficLight();
	SAttractorTrafficLight();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	MAv4 GetDirection();
	RegionId GetRegionId();
	uint32_t GetInstanceIndex();
	uint32_t GetTrafficLightIndex();
	void SetTrafficLightIndex();
};

struct SHamsterObject_OnHeap<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager> {
	SHamsterObject_OnHeap<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager>,hamster::SHamsterObject_InCage<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager,ECageType_End> > : SHamsterObject_OnHeap<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager> {
};

struct CHamsterObject<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager>,hamster::SHamsterObject_InCage<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager,ECageType_End> > {
};

struct CSingleton<CTrafficLightManager,ESingletonType_TrafficLightManager,ECageType_End> : CHamsterObject<CTrafficLightManager,hamster::ESingletonType,ESingletonType_TrafficLightManager,CTrafficLightManager,ECageType_End> {
};

struct ArrayInserter<SAttractorTrafficLight> : ICollector {
	SAttractorTrafficLight **m_array;
	uint m_num_elements;
	uint m_max_elements;
	
	ArrayInserter<SAttractorTrafficLight>& operator=();
	ArrayInserter();
	/* vtable[1] */ virtual ArrayInserter(ArrayInserter<SAttractorTrafficLight>*, int, void);
	ArrayInserter();
	/* vtable[2] */ virtual void AddResult(Base &attractor);
};

struct IgnoreSmashed<SAttractorTrafficLight> {
	Region *m_region;
	
	IgnoreSmashed<SAttractorTrafficLight>& operator=();
	IgnoreSmashed();
	IgnoreSmashed();
	bool operator()();
};

struct AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> > : AccessorObjectBase {
	ICollector &m_collector;
	IgnoreSmashed<SAttractorTrafficLight> m_pred;
	
	AccessorObject();
	AccessorObject();
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> >& operator=();
	/* vtable[1] */ virtual void AddResult();
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> > virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> >::AddResult,
		/* .__delta2 = */ 400
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::ArrayInserter<SAttractorTrafficLight> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorTrafficLight>::~ArrayInserter,
		/* .__delta2 = */ 632
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorTrafficLight>::AddResult,
		/* .__delta2 = */ 680
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTrafficLightManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrafficLightManager::~CTrafficLightManager,
		/* .__delta2 = */ 19160
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrafficLightManager::OnDataEvent,
		/* .__delta2 = */ 19736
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

CSingleton<CTrafficLightManager,ESingletonType_TrafficLightManager,ECageType_End> singleton_trafficlightManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

CTrafficLightManager* CTrafficLightManager::CTrafficLightManager() {
	IDataObserver *this;
	CTrafficLightManager *pToCopy;
	CTrafficLightManager *from;
	CTrafficLightManager *p;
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

void CTrafficLightManager::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	sRTLitInstanceLighting QuadLighting;
	MAm4 m4Transform;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void CTrafficLightManager::SearchForTrafficLights() {
	Search TrafficLightSearch;
	SAttractorTrafficLight *pAttractors[20];
	ArrayInserter<SAttractorTrafficLight> AttractorInserter;
	uint32_t uiVertNum;
	Region *pRegion;
	AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> > accessor;
	uint uiAttractor;
	SAttractorTrafficLight *pCurTrafficLight;
	MAm4 m4Transform;
	Enum eState;
	MAv4 v4Colour;
	MAv4 v4TopLeft;
	MAv4 v4BottomLeft;
	MAv4 v4TopRight;
	MAv4 v4BottomRight;
	SAttractorTrafficLight *this;
	Region *this;
	SAttractorTrafficLight *this;
	SAttractorTrafficLight *this;
	Region *this;
	SAttractorTrafficLight *this;
	SAttractorTrafficLight *this;
	uint128_t t1;
	uint128_t t2;
	SAttractorTrafficLight *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	MAv4 *this;
	uint128_t t1;
	MAv4 *this;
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

void attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> >::AddResult(Base &attractor, float distSq) {
	IgnoreSmashed<SAttractorTrafficLight> *this;
	Base &a;
	Base *this;
	Base &rhs;
	Region *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CTrafficLightManager::~CTrafficLightManager(int __in_chrg) {
	CTrafficLightManager *pToCopy;
	CTrafficLightManager *from;
	CTrafficLightManager *p;
	IDataObserver *from;
	CAutoPtr<IRuntimeModelModule,int> *this;
	IDataObserver *this;
	int __in_chrg;
}

void CTrafficLightManager::Initialise() {}

void CTrafficLightManager::Step() {}

void attractor::ArrayInserter<SAttractorTrafficLight>::~ArrayInserter(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

void CTrafficLightManager::CreateTrafficLightVert(uint32_t uiVertexNum, MAm4ref m4Transform, float fXOffset, float fYOffset, float fZOffset, float fU, float fV, float fR, float fG, float fB) {
	MAv4 v4TransformPos;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
}

void CTrafficLightManager::OnDataEvent(void *event_data, void *user_data) {
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
}

void attractor::ArrayInserter<SAttractorTrafficLight>::AddResult(Base &attractor) {
	Base &rhs;
}

creator_function_return_type hamster::CHamsterObjectCreator<CTrafficLightManager, CTrafficLightManager>::Create() {}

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

void _GLOBAL_$I$z__Projects_Driver4_Sfx_TrafficLights.cppuJaaaa() {}
