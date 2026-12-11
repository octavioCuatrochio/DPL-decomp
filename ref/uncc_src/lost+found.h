typedef MAm3 &MAm3ref;
typedef char *caddr_t;

struct tm {
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	int tm_year;
	int tm_wday;
	int tm_yday;
	int tm_isdst;
};

struct _glue {
	_glue *_next;
	int _niobs;
	__sFILE *_iobs;
};

// warning: multiple differing types with the same name (type name not equal)
struct _Bigint {
	_Bigint *_next;
	int _k;
	int _maxwds;
	int _sign;
	int _wds;
	unsigned int _x[1];
};

struct _atexit {
	_atexit *_next;
	int _ind;
	void (*_fns[32])(/* parameters unknown */);
};

typedef long long int int128_t;
typedef MAm3 PHm3;

typedef struct {
	int dummy[16];
} PHsleepStats;

typedef CAutoPtr<IInput,int> TValueType;

struct fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	wipe_pair value;
};

struct fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[16];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static wipe_pair& get_node_value(/* parameters unknown */);
	static wipe_pair& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct CVehicleHierarchyWalker {
protected:
	SOldVehicleHierarchyPart *m_pBasePart;
	SOldVehicleHierarchyPart *m_pFirstPart;
	SOldVehicleHierarchyPart *m_pCurrentPart;
	
public:
	CVehicleHierarchyWalker();
	CVehicleHierarchyWalker();
	CVehicleHierarchyWalker();
	void Reset();
	SOldVehicleHierarchyPart& GetCurrentPart();
	SOldVehicleHierarchyPart& GetFirstPart();
	SOldVehicleHierarchyPart& GetBasePart();
	int GetCurrentPartIndex();
private:
	bool AdvanceToIndex();
public:
	bool AdvanceToChild();
	bool AdvanceToSibling();
	bool AdvanceToParent();
	bool AdvanceDepthFirst();
protected:
	CVehicleHierarchyWalker operator=();
};

struct PackedQuad {
	float m_position[3];
	signed char m_normal[3];
	uint8 m_size;
};

typedef AIVirtualVehicleClass *AIVirtualVehicleAutoPtrClass;

// warning: multiple differing types with the same name (size not equal)
struct Class : Class {
private:
	short unsigned int m_connectorIndex;
	short unsigned int m_junctionExitIndex;
	unsigned char m_connectorArraySizeAndCulDeSac;
	unsigned char m_junctionExitArraySize;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	unsigned char connectorArraySize(/* a1 5 */ AIExtremityEnum extremity);
	ConnectorClass* connectorArray(/* a1 5 */ AIExtremityEnum extremity);
	ConnectorClass& connector(/* a1 5 */ AIExtremityEnum extremity, /* a2 6 */ unsigned char index);
	unsigned char junctionExitArraySize();
	Class* junctionExitArray();
	Class& junctionExit(/* a1 5 */ unsigned char index);
	bool culDeSac();
};

struct fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SegmentTypeEnum value;
};

struct fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SegmentClass *value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers> *data;
};

struct IDelete<const IVehicle> : IInterface {
	IDelete<const IVehicle>& operator=();
	IDelete();
	IDelete();
	/* vtable[1] */ virtual IDelete(IDelete<const IVehicle>*, int, void);
private:
	/* vtable[2] */ virtual void DeleteObject();
};

typedef AICivilianCarClass *AICivilianCarConstAutoPtrClass;

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	short unsigned int m_roadIndexArraySize;
	short unsigned int m_roadIndexIndex;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	short unsigned int roadIndexArraySize();
	unsigned int numberOfRoads();
	short unsigned int roadIndexIndex();
	Class* roadPtr();
	Class& road(/* a1 5 */ unsigned int index);
	RoadIteratorClass beginRoadIterator();
	RoadIteratorClass endRoadIterator();
};

struct fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AICivilianRoadMapBlockageClass value;
};

struct fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[128];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AICivilianRoadMapBlockageClass& get_node_value(/* parameters unknown */);
	static AICivilianRoadMapBlockageClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	float m_length;
	short unsigned int m_connectorIndexArray[2];
	short unsigned int m_junctionExitIndexArray[2];
	short unsigned int m_normalLaneIndexArray[2];
	short unsigned int m_splineIndex;
	short unsigned int m_pavementLaneIndex;
	short unsigned int m_parkingLaneIndex;
	unsigned char m_connectorArraySizeArray[2];
	unsigned char m_junctionExitArraySizeArray[2];
	unsigned char m_normalLaneArraySizeArray[2];
	unsigned char m_roadTrafficLightIndexArray[2];
	unsigned char m_pedestrianTrafficLightIndexArray[2];
	unsigned char m_trafficLightJunctionIndexArray[2];
	unsigned char m_splineArraySizeAndSeperatedLanesAndCopPing;
	unsigned char m_startExtremityCulDeSacAndEndExtremityCulDeSacAndSpeedLimitAndHelicopterRouteFindAndVehicleRouteFindAndMatchesTerrainAndDuplicateAndLitter;
	unsigned char m_pavementLaneArraySize;
	unsigned char m_parkingLaneArraySize;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	unsigned char splineArraySize();
	Class* splineArray();
	Class& spline(/* f12 50 */ float parameter, /* a1 5 */ Class *&returnSplinePtr, /* s0 16 */ float &returnSplineParameter);
	float length();
	float reciprocalLength();
	unsigned char connectorArraySize();
	ConnectorClass* connectorArray();
	ConnectorClass& connector();
	unsigned char junctionExitArraySize();
	Class* junctionExitArray();
	Class& junctionExit();
	bool culDeSac();
	Enum speedLimit();
	unsigned char normalLaneArraySize();
	Class* normalLaneArray(/* a1 5 */ AIDirectionEnum direction);
	Class& normalLane(/* a1 5 */ AIDirectionEnum direction, /* a2 6 */ unsigned char index);
	unsigned char pavementLaneArraySize();
	Class* pavementLaneArray();
	Class& pavementLane(/* a1 5 */ unsigned char index);
	unsigned char parkingLaneArraySize();
	Class* parkingLaneArray();
	Class& parkingLane(/* a1 5 */ unsigned char index);
	void spline();
private:
	MAv4 someVector(/* -0x20(caller sp) */ struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} splineVectorFunctionPtr, /* a2 6 */ MAv4 &defaultVector, /* a3 7 */ AIExtremityEnum extremity);
	MAv4 someVector();
public:
	MAv4 position();
	MAv4 position();
	MAv4 tangentDirectionUnit();
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 binormalDirectionUnit();
	MAv4 binormalDirectionUnit();
	void coordinateFrame();
	void coordinateFrame();
	float closestParameter();
	Class* closestNormalLanePtr(/* -0x88(caller sp) */ MAv4 &position, /* fp 30 */ AIDirectionEnum &returnDirection, /* s6 22 */ float &returnClosestParameter, /* s3 19 */ float &returnDistanceSquared, /* s4 20 */ MAv4 &returnClosestPosition);
	Class* closestNormalLanePtr();
	Class* closestPavementLanePtr(/* a1 5 */ MAv4 &position, /* v0 2 */ float &returnClosestParameter, /* t2 10 */ float &returnDistanceSquared, /* t1 9 */ MAv4 &returnClosestPosition);
	Class* closestParkingLanePtr(/* t3 11 */ MAv4 &position, /* t2 10 */ float &returnClosestParameter, /* v1 3 */ float &returnDistanceSquared, /* t1 9 */ MAv4 &returnClosestPosition);
	Class* closestLanePtr(/* s6 22 */ MAv4 &position, /* -0xf8(caller sp) */ AIDirectionEnum &returnDirection, /* -0xf4(caller sp) */ float &returnClosestParameter, /* fp 30 */ float &returnDistanceSquared, /* -0xf0(caller sp) */ MAv4 &returnClosestPosition, /* -0xec(caller sp) */ Class *&returnNormalLanePtr, /* -0xe8(caller sp) */ Class *&returnPavementLanePtr, /* 0x0(caller sp) */ Class *&returnParkingLanePtr);
	unsigned int intersectHorizontalCircle(/* v1 3 */ MAv2 &position, /* f13 51 */ float radiusSquared, /* t3 11 */ float *intersectionParameterArray, /* t1 9 */ MAv4 *intersectionPositionArray, /* t2 10 */ unsigned int intersectionArraySize);
	Enum splineCurvature();
	unsigned char normalLaneIndex(/* a1 5 */ Class &normalLane, /* a2 6 */ AIDirectionEnum direction);
	unsigned char normalLaneDirectionAndIndex(/* a1 5 */ Class &normalLane, /* a2 6 */ AIDirectionEnum &returnDirection);
	Class* roadTrafficLightPtr(/* a1 5 */ AIExtremityEnum extremity);
	Class* pedestrianTrafficLightPtr(/* a1 5 */ AIExtremityEnum extremity);
	Class* trafficLightJunctionPtr(/* a1 5 */ AIExtremityEnum extremity);
	bool helicopterRouteFind();
	bool vehicleRouteFind();
	bool matchesTerrain();
	bool duplicate();
	bool litter();
	bool seperatedLanes();
	bool copPing();
};

struct ThreadParam {
	int status;
	void (*entry)(/* parameters unknown */);
	void *stack;
	int stackSize;
	void *gpReg;
	int initPriority;
	int currentPriority;
	u_int attr;
	u_int option;
	int waitType;
	int waitId;
	int wakeupCount;
};

typedef __malloc_alloc_template<0> malloc_alloc;

struct __malloc_alloc_template<0> {
private:
	static void (*__malloc_alloc_oom_handler)(/* parameters unknown */);
	
public:
	__malloc_alloc_template<0>& operator=();
	__malloc_alloc_template();
	__malloc_alloc_template();
private:
	static void* _S_oom_malloc(/* parameters unknown */);
	static void* _S_oom_realloc(/* parameters unknown */);
public:
	static void* allocate(/* parameters unknown */);
	static void deallocate(/* parameters unknown */);
	static void* reallocate(/* parameters unknown */);
	static void (*)(/* parameters unknown */) __set_malloc_handler(/* parameters unknown */);
};

typedef __default_alloc_template<false,0> alloc;

struct __default_alloc_template<false,0> {
private:
	static _Obj *_S_free_list[16];
	static char *_S_start_free;
	static char *_S_end_free;
	static size_t _S_heap_size;
	
public:
	__default_alloc_template<false,0>& operator=();
	__default_alloc_template();
	__default_alloc_template();
private:
	static size_t _S_round_up(/* parameters unknown */);
	static size_t _S_freelist_index(/* parameters unknown */);
	static void* _S_refill(/* parameters unknown */);
	static char* _S_chunk_alloc(/* parameters unknown */);
public:
	static void* allocate(/* parameters unknown */);
	static void deallocate(/* parameters unknown */);
	static void* reallocate(/* parameters unknown */);
};

typedef basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> > string;

struct a2 {
};

struct basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> > {
	static size_t npos;
private:
	static Rep nilRep;
	char *dat;
	
	Rep* rep();
	void repup();
public:
	char* data();
	size_t length();
	size_t size();
	size_t capacity();
	size_t max_size();
	bool empty();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& operator=();
	basic_string();
	basic_string();
	basic_string();
	basic_string();
	basic_string();
	basic_string();
	basic_string(basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >*, int, void);
	void swap();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& append();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& append();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& append();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& append();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& assign();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& assign();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& assign();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& assign();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& operator=();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& operator=();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& operator+=();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& operator+=();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& operator+=();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& insert();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& insert();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& insert();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& insert();
	char* insert();
	char* insert();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& erase();
	char* erase();
	char* erase();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> >& replace();
private:
	static char eos(/* parameters unknown */);
	void unique();
	void selfish();
public:
	char operator[]();
	char& operator[]();
	char& at();
	char& at();
private:
	void terminate();
public:
	char* c_str();
	void resize();
	void resize();
	void reserve();
	size_t copy();
	size_t find();
	size_t find();
	size_t find();
	size_t find();
	size_t rfind();
	size_t rfind();
	size_t rfind();
	size_t rfind();
	size_t find_first_of();
	size_t find_first_of();
	size_t find_first_of();
	size_t find_first_of();
	size_t find_last_of();
	size_t find_last_of();
	size_t find_last_of();
	size_t find_last_of();
	size_t find_first_not_of();
	size_t find_first_not_of();
	size_t find_first_not_of();
	size_t find_first_not_of();
	size_t find_last_not_of();
	size_t find_last_not_of();
	size_t find_last_not_of();
	size_t find_last_not_of();
	basic_string<char,string_char_traits<char>,__default_alloc_template<false,0> > substr();
	int compare();
	int compare();
	int compare();
	char* begin();
	char* end();
private:
	char* ibegin();
	char* iend();
public:
	char* begin();
	char* end();
	reverse_iterator<char *> rbegin();
	reverse_iterator<const char *> rbegin();
	reverse_iterator<char *> rend();
	reverse_iterator<const char *> rend();
private:
	void alloc();
	static size_t _find(/* parameters unknown */);
	bool check_realloc();
};

struct fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AICivilianCarClass value;
};

struct fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	MovingObjectManagerElementClass value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Enum m_state;
	
public:
	Class& operator=();
	Class();
	Class();
	Enum state();
	void setState();
};

struct fixed_node<int,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	int value;
};

typedef IChunkDataReceiverTemplate<IChunkDataModule> IChunkDataReceiver;

struct PHmodelReference {
private:
	PHushort data;
	
public:
	PHmodelReference& operator=();
	PHmodelReference();
	PHmodelReference();
	void SetReference();
	PHushort GetModelRef();
	PHushort GetModelList();
};

// warning: multiple differing types with the same name (size not equal)
struct Class : Class {
private:
	short unsigned int m_connectorIndexArray[2];
	short unsigned int m_continiousJunctionExitIndexArray[2];
	short unsigned int m_crossingJunctionExitIndexArray[2];
	unsigned char m_connectorArraySizeArray[2];
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	unsigned char connectorArraySize();
	ConnectorClass* connectorArray();
	ConnectorClass& connector();
	Class* continiousJunctionExitPtr(/* a1 5 */ AIExtremityEnum extremity);
	Class* crossingJunctionExitPtr(/* a1 5 */ AIExtremityEnum extremity);
};

struct iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > {
	link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	SParticleGroupHeader* operator->();
	SParticleGroupHeader& operator*();
	iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<SParticleGroupHeader,const SParticleGroupHeader,const ri::chain::link<SParticleGroupHeader,ri::chain::impl::DefaultGroupId> > operator--();
};

typedef AIVirtualCharacterClass *AIVirtualCharacterAutoPtrClass;

struct fixed_node<hamster::CAutoPtr<GenericPavementWrapper,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<GenericPavementWrapper,int> value;
};

struct fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<GenericPavementWrapper,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<GenericPavementWrapper,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<GenericPavementWrapper,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<GenericPavementWrapper,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	PedestrianAction value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<GenericPavementWrapper,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *data;
};

struct fixed_node<CitySpoolBuffer,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CitySpoolBuffer value;
};

struct fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AIVehicleClass value;
};

struct fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[992];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AIVehicleClass& get_node_value(/* parameters unknown */);
	static AIVehicleClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[248];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AIVehicleClass& get_node_value(/* parameters unknown */);
	static AIVehicleClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<ResidentAreaChangedEventInterface *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	ResidentAreaChangedEventAutoPtrClass value;
};

struct fixed_node<ResidentAreaDependantDataClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	ResidentAreaDependantDataClass value;
};

struct fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[2048];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static ResidentAreaDependantDataClass& get_node_value(/* parameters unknown */);
	static ResidentAreaDependantDataClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<ResidentAreaDependantDataClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<ResidentAreaDependantDataClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[30];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct binary_function<short unsigned int,short unsigned int,bool> {
};

struct PI_COMPRESSEDINSTANCE {
	unsigned int dummy[4];
};

typedef struct {
	_G_ssize_t (*read)(/* parameters unknown */);
	_G_ssize_t (*write)(/* parameters unknown */);
	_G_fpos_t (*seek)(/* parameters unknown */);
	int (*close)(/* parameters unknown */);
} _IO_cookie_io_functions_t;

struct _IO_cookie_file {
	_IO_FILE file;
	void *vtable;
	void *cookie;
	_IO_cookie_io_functions_t io_functions;
};

typedef struct {
	char szName[64];
	MAv4 v4Position;
} LevelStartPoints;

struct IViewportPrivate {
	__vtbl_ptr_type *$vf9186;
	
	IViewportPrivate& operator=();
	IViewportPrivate();
	IViewportPrivate();
	/* vtable[1] */ virtual void SetActualViewport();
	/* vtable[2] */ virtual void SetDrawToViewportWrapper();
	/* vtable[3] */ virtual PS2Viewport* GetActualViewport();
};

typedef AIManagerCharacterClass *AIManagerCharacterAutoPtrClass;

// warning: multiple differing types with the same name (type name not equal)
struct BPOverlapNode {
private:
	BPRegion *m_Region;
	PHint m_Index;
	
public:
	BPOverlapNode& operator=();
	BPOverlapNode();
	BPOverlapNode();
	BPOverlapNode();
	BPRegion* Region();
	PHint Index();
};

// warning: multiple differing types with the same name (type name not equal)
typedef struct {
private:
	PHint m_HighestActiveLevel;
	int m_LowestParentAtThisLevel[16];
	BPOverlapNode m_NodeArray[192];
	int m_FirstFreeNodeAtLevel[16];
	BPPairList m_OverlapArray;
	int m_FirstFreeOverlapAtLevel[16];
	SafeArea SafeAreaAtLevel[17];
	PHint m_LastResetRegisterCounter;
	
public:
	BPStaticOverlaps& operator=();
	BPStaticOverlaps();
	BPStaticOverlaps();
	BPStaticOverlaps(BPStaticOverlaps*, int, void);
	void Reset();
	void ResetLevel(BPStaticOverlaps*, int, void);
	PHint HighestActiveLevel();
	BPRegion* RegionForNode();
	PHint NodeIndexForNode();
	void AddSafeArea();
	void AddNode();
	void SetParentLevel();
	void AddPair();
	PHint FirstNodeAtLevel();
	bool ChangeAtLevel();
	PHint GetOverlapLimit();
	BPObjectPair GetOverlapPair();
	PHint PreviousActiveLevel();
	PHint LowestLevelThatContributedTo();
	bool GetPair();
	PHint GetResetCounter();
	bool IsUpToDate();
} BPStaticOverlaps;

typedef struct {
	int32 time;
	uint8 flags;
	uint8 prio;
} SNDSample;

enum ELifeActivityStatus {
	ELAS_Created = 0,
	ELAS_DataLoaded = 1,
	ELAS_Active = 2,
	ELAS_Deactivated = 3
};

struct SChunkEvent {
	ELifeActivityStatus m_eStatus;
	EMS_MissionID m_lifeEventID;
	CAutoPtr<CLifeEventData,int> m_chunkData;
};

struct fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CLifeActor_Train *value;
};

struct IVehicleBehaviourManager : IInterface {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *data;
};

struct alignment_of_hack<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *> {
	char c;
	Node *t;
};

struct fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AICopCarCoordinatorBehaviourStepClass value;
};

struct alignment_of_hack<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *> {
	char c;
	Node *t;
};

struct fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<AIChaseAntiTargetClass,int> value;
};

struct fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AISearchRouteFinderStateClass value;
};

struct fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1800];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AISearchRouteFinderStateClass& get_node_value(/* parameters unknown */);
	static AISearchRouteFinderStateClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AISearchRouteFinderStateClass,fuz::fixed_list_node_pointers> *data;
};

struct fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<AICopCarAIClass,int> value;
};

struct fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	targetLocomotiveDataPacket value;
};

struct fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> > value;
};

struct fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[20];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& get_node_value(/* parameters unknown */);
	static pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct binary_function<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AIChasePursuerClass,int>,bool> {
};

struct fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> > value;
};

struct fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[24];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& get_node_value(/* parameters unknown */);
	static pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct binary_function<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AIChaseTargetClass,int>,bool> {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *data;
};

struct fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Grenade value;
};

struct fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Rocket value;
};

struct fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Physical value;
};

struct fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	NonPhysical value;
};

struct fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Flash value;
};

struct ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> {
	static EInputAction begin;
	static EInputAction end;
private:
	static unsigned int size;
	Input inputs[4];
	
public:
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& operator=();
	ContiguousActionArray();
	ContiguousActionArray();
	void Step();
	Input& operator[]();
	void Reconnect();
};

struct fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<IChunkDataModule,int> value;
};

struct fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[3];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<IChunkDataModule,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<IChunkDataModule,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > value;
};

struct fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& get_node_value(/* parameters unknown */);
	static pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers> *data;
};

struct binary_function<tVehicleModelUID,tVehicleModelUID,bool> {
};

struct SMapCopOrGoon {
	uint32 status;
};

struct SMapVehicle {
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
	bool bUseColour;
	bool bShowArrow;
};

struct SMapCharacter {
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
	bool bUseColour;
	bool bShowArrow;
};

struct SMapTarget {
	EMapIcon eMapIcon;
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
	bool bUseColour;
	bool bShowArrow;
};

struct SMapMission {
	EMapIcon eMapIcon;
	int32 missionID;
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
	bool bUseColour;
};

struct SMapNetPlayer {
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
	bool bShowArrow;
};

struct SMapPosMarker {
	EMapIcon eMapIcon;
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
	bool bUseColour;
};

// warning: multiple differing types with the same name (size not equal)
struct Node {
	Node *m_pParent;
	Node *m_pChild;
	MAreal m_G;
	MAreal m_H;
	MAreal m_F;
	AISearchRouteFinderStateClass m_StateRep;
};

// warning: multiple differing types with the same name (size not equal)
struct FSA_ELEMENT {
	Node UserType;
	FSA_ELEMENT *pPrev;
	FSA_ELEMENT *pNext;
};

// warning: multiple differing types with the same name (type name not equal)
struct BPSubList {
private:
	PHushort m_listbase_and_length;
	
public:
	BPSubList& operator=();
	BPSubList();
	BPSubList();
	PHint Length();
	PHint Base();
	void Set();
};

enum ChaseCarPosEnum {
	E_CHASECARPOS_FIRST = 0,
	E_CHASECARPOS_SECOND = 1,
	E_CHASECARPOS_THIRD = 2,
	E_CHASECARPOS_NUMOF = 3,
	E_CHASECARPOS_NONE = 4
};

struct fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AICopCarCoordinatorBehaviourClass value;
};

struct _Bit_reference {
	unsigned int *_M_p;
	unsigned int _M_mask;
	
	_Bit_reference();
	_Bit_reference();
	_Bit_reference();
	bool operator bool();
	_Bit_reference& operator=();
	_Bit_reference& operator=();
	bool operator==();
	bool operator<();
	void flip();
};

struct IPhysics_HamsterBypass : IInterface {
	IPhysics_HamsterBypass& operator=();
	IPhysics_HamsterBypass();
	IPhysics_HamsterBypass();
	/* vtable[1] */ virtual IPhysics_HamsterBypass(IPhysics_HamsterBypass*, int, void);
	/* vtable[2] */ virtual PHengine* GetPhysicsEngine();
};

struct fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<IVirtualVehicle,int> value;
};

struct fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<AIHelicopterClass,int> value;
};

struct fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	ECharacterType value;
};

struct fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	tVehicleModelUID value;
};

struct fixed_node<EWeapons,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	EWeapons value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<int,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<EWeapons,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers> *data;
};

struct fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Class *value;
};

struct fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Class value;
};

struct fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Class value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers> *data;
};

struct sSimpleYesNoQuestion<eMsgAreYouATrailer,false> : sVehicleMessage {
	bool ret;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *data;
};

struct IPlayer_Initialise : IPlayer {
	IPlayer_Initialise& operator=();
	IPlayer_Initialise();
	IPlayer_Initialise();
	/* vtable[1] */ virtual IPlayer_Initialise(IPlayer_Initialise*, int, void);
	/* vtable[22] */ virtual CAutoPtr<IPlayer,int> Initialise();
	/* vtable[23] */ virtual CAutoPtr<IPlayer,int> Initialise();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19408;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CAutoPtr<ICreateVehicle,int> {
	ICreateVehicle *m_pPointer;
	
	CAutoPtr<ICreateVehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICreateVehicle,int>& operator=();
	ICreateVehicle* operator->();
	ICreateVehicle* operator ICreateVehicle *();
	bool operator<();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,1280> {
	type x[320];
};

struct MemoryBlocks<16,80,4> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,1280> memory_;
	
public:
	MemoryBlocks<16,80,4>& operator=();
	MemoryBlocks();
	MemoryBlocks();
	void* operator[]();
	void* operator[]();
	unsigned int& allocation_index();
	unsigned int allocation_index();
	bool belongs();
	unsigned int block_index();
	char&[80][16] memory();
	char&[80][16] memory();
private:
	unsigned int memory_begin();
};

enum ECollisionQuality {
	eCheapCollision = 0,
	eExpensiveCollision = 1
};

struct fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Class value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *data;
};

struct aimBound {
	char *m_name;
	MAint m_nDoorBounds;
	MAv2 *m_vDoorBounds[2];
};

typedef AIHelicopterClass *AIHelicopterClassAutoPtr;

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9992;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

typedef Flags<4096> TInstanceFlags;

struct Flags<4096> {
private:
	unsigned int m_bits[129];
	
public:
	Flags<4096>& operator=();
	Flags();
	Flags();
	unsigned int Size();
	void Set();
	void Clear();
	bool Check();
	bool Check32();
	void ClearAll();
};

enum EReticuleState {
	eAttack = 0,
	eSustain = 1,
	eRelease = 2,
	eIdle = 3,
	eLeftOption = 4,
	eRightOption = 5
};

struct fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	ePedestrianReaction value;
};

struct fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[105];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static ePedestrianReaction& get_node_value(/* parameters unknown */);
	static ePedestrianReaction& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct ISwitchAction : IInterface {
	ISwitchAction& operator=();
	ISwitchAction();
	ISwitchAction();
	/* vtable[1] */ virtual ISwitchAction(ISwitchAction*, int, void);
	/* vtable[2] */ virtual void DoAction();
	/* vtable[3] */ virtual float ActionState();
};

struct sSwitchAction {
	float delay;
	int chain[4];
	ISwitchAction *pAction;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb14751;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct pair<const d4::assets::character::type,float> {
	ECharacterType first;
	MAreal second;
};

struct fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const d4::assets::character::type,float> value;
};

struct fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const d4::assets::character::type,float>& get_node_value(/* parameters unknown */);
	static pair<const d4::assets::character::type,float>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct binary_function<d4::assets::character::type,d4::assets::character::type,bool> {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers> *data;
};

struct SCharPlayerMelee {
	int16 iBank;
	int8 iSample;
	int8 iVolume;
};

struct fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Element value;
};

struct fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[9000];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Element& get_node_value(/* parameters unknown */);
	static Element& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Element value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers> *data;
};

struct fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[144];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static REQUEST& get_node_value(/* parameters unknown */);
	static REQUEST& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	REQUEST& front();
	REQUEST& front();
	REQUEST& back();
	REQUEST& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct CCDPlayer {
	CCDPlayer& operator=();
	CCDPlayer();
	CCDPlayer();
	uint32 GetAlbumCount();
	bool GetAlbumName();
	uint32 GetSongCount();
	bool GetSongName();
	int32 GetCurrentAlbum();
	uint32 GetCurrentSong();
	bool Play();
	void Stop();
	void Pause();
	void UnPause();
	bool IsPlaying();
};

enum EProbability {
	EProbability_Never = 0,
	EProbability_Low = 1,
	EProbability_Normal = 2,
	EProbability_High = 4,
	EProbability_Invalid = -1
};

struct SCharacterCategoryPair {
	ECharacterType m_eCharacter;
	uint32 m_uiCategories;
	EProbability m_eProbability;
};

struct SCloudPositionAngles {
	float m_fZAngle;
	float m_fXAngle;
};

typedef fixed_vector<litter_manager::litter_model_type,9,ri::fuz_container_failure_policy> litter_model_container;

enum ESpoolEvent {
	ESpoolEvent_Registered = 0,
	ESpoolEvent_Unregistered = 1
};

struct CAutoPtr<const IChunkDataModule,int> {
	IChunkDataModule *m_pPointer;
	
	CAutoPtr<const IChunkDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IChunkDataModule,int>& operator=();
	IChunkDataModule* operator->();
	IChunkDataModule* operator IChunkDataModule *();
	bool operator<();
};

// warning: multiple differing types with the same name (size not equal)
struct SpoolEvent {
	ESpoolEvent m_event_type;
	CAutoPtr<const IChunkDataModule,int> m_module;
};

typedef char BSPIndex;
typedef short int CellUnit;

// warning: multiple differing types with the same name (size not equal)
struct SpoolEvent : SpoolEvent {
	EFactoryType m_module_type;
};

typedef struct {
	uint32 offset;
	uint32 length;
	uint16 frequency;
	uint8 flags;
	uint8 priority;
	int32 loopPoint;
} SNDSampleEntry;

struct SGenericSpooledBankHeader {
	uint32 headerID;
	int16 bankID;
	signed char unused[2];
	uint32 offsetSBK;
	uint32 sizeSBK;
	uint32 offsetSUB;
	uint32 sizeSUB;
	signed char unused2[8];
};

struct SSubtitleEntry {
	uint32 offsetSBN;
	uint32 sizeSBN;
	uint32 offsetTXT;
	uint32 sizeTXT;
};

struct fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[768];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct alignment_of_hack<SpoolableResourceManager::ReleaseInfo> {
	char c;
	ReleaseInfo t;
};

struct SGadgetEntry {
	uint16_t m_nGadgetID;
	uint16_t m_nModelReference;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9594;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct no_type {
	char padding[8];
};

struct sce_stat {
	unsigned int st_mode;
	unsigned int st_attr;
	unsigned int st_size;
	unsigned char st_ctime[8];
	unsigned char st_atime[8];
	unsigned char st_mtime[8];
	unsigned int st_hisize;
	unsigned int st_private[6];
};

struct sce_dirent {
	sce_stat d_stat;
	char d_name[256];
	void *d_private;
};

struct _sif_rpc_data {
	void *paddr;
	unsigned int pid;
	int tid;
	unsigned int mode;
};

typedef void (*sceSifEndFunc)(/* parameters unknown */);
typedef void* (*sceSifRpcFunc)(/* parameters unknown */);

struct IGetDamage : IInterface {
	IGetDamage& operator=();
	IGetDamage();
	IGetDamage();
	/* vtable[1] */ virtual IGetDamage(IGetDamage*, int, void);
	/* vtable[2] */ virtual float GetDamage();
};

struct IVehicleStats : IInterface {
	IVehicleStats& operator=();
	IVehicleStats();
	IVehicleStats();
	/* vtable[1] */ virtual IVehicleStats(IVehicleStats*, int, void);
	/* vtable[2] */ virtual bool IsImmobilised();
	/* vtable[3] */ virtual bool GetStealable();
	/* vtable[4] */ virtual void SetStealable();
	/* vtable[5] */ virtual void SendVehicleMessage();
	/* vtable[6] */ virtual void Explode();
	/* vtable[7] */ virtual void SetISoftness();
	/* vtable[8] */ virtual void SetESoftness();
	/* vtable[9] */ virtual void SetBulletSoftness();
	/* vtable[10] */ virtual void SetIFragility();
	/* vtable[11] */ virtual void SetTintValue(IVehicleStats*, int, void);
	/* vtable[12] */ virtual void SetInvincibleTyres();
	/* vtable[13] */ virtual void CreateDamaged();
};

struct ILightable : IInterface {
	ILightable& operator=();
	ILightable();
	ILightable();
	/* vtable[1] */ virtual ILightable(ILightable*, int, void);
	/* vtable[2] */ virtual void SetLights();
};

struct IGetPhysicsObject : IInterface {
	IGetPhysicsObject& operator=();
	IGetPhysicsObject();
	IGetPhysicsObject();
	/* vtable[1] */ virtual IGetPhysicsObject(IGetPhysicsObject*, int, void);
	/* vtable[2] */ virtual PHbaseObj* GetPhysicsObject();
};

struct ISetMatrix : IInterface {
	ISetMatrix& operator=();
	ISetMatrix();
	ISetMatrix();
	/* vtable[1] */ virtual ISetMatrix(ISetMatrix*, int, void);
	/* vtable[2] */ virtual void SetMatrix();
};

struct IGetUID : IInterface {
	IGetUID& operator=();
	IGetUID();
	IGetUID();
	/* vtable[1] */ virtual IGetUID(IGetUID*, int, void);
	/* vtable[2] */ virtual uint64 GetUID();
	/* vtable[3] */ virtual void SetUID();
};

struct IFelonyRegisteredObject : IInterface {
	IFelonyRegisteredObject& operator=();
	IFelonyRegisteredObject();
	IFelonyRegisteredObject();
	/* vtable[1] */ virtual IFelonyRegisteredObject(IFelonyRegisteredObject*, int, void);
	/* vtable[2] */ virtual float GetFelony();
	/* vtable[3] */ virtual void SetFelony();
	/* vtable[4] */ virtual bool HasATail();
	/* vtable[5] */ virtual void AdjustFelony();
	/* vtable[6] */ virtual void AddToFelonyManager();
	/* vtable[7] */ virtual void RemoveFromFelonyManager();
	/* vtable[8] */ virtual void SetImmune();
};

struct fixed_node<mission_dependencies::SObject,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SObject value;
};

struct Helper {
	SLifeEventDebugging &r;
};

struct IGameMenuLink : IInterface {
	IGameMenuLink& operator=();
	IGameMenuLink();
	IGameMenuLink();
	/* vtable[1] */ virtual IGameMenuLink(IGameMenuLink*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual SMenuTextPair* GetMenuText();
	/* vtable[4] */ virtual EMenuState GetMenuState();
	/* vtable[5] */ virtual int32* GetMenuValues();
	/* vtable[6] */ virtual EMenuState GetState();
	/* vtable[7] */ virtual MAreal* GetMenuFloatValues();
};

struct SMenuUserInteractionExpData {
	char nType;
	int32 nIndex;
};

struct SMenuRotateExpData {
	uint8 nFlags;
};

struct CAutoPtr<CMenuElement_Base,int> {
	CMenuElement_Base *m_pPointer;
	
	CAutoPtr<CMenuElement_Base,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CMenuElement_Base,int>& operator=();
	CMenuElement_Base* operator->();
	CMenuElement_Base* operator CMenuElement_Base *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> {
private:
	a4 m_array[8];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CMenuElement_Base,int>& at();
	CAutoPtr<CMenuElement_Base,int>& at();
	CAutoPtr<CMenuElement_Base,int>& operator[]();
	CAutoPtr<CMenuElement_Base,int>& operator[]();
	CAutoPtr<CMenuElement_Base,int>* begin();
	CAutoPtr<CMenuElement_Base,int>* begin();
	CAutoPtr<CMenuElement_Base,int>* end();
	CAutoPtr<CMenuElement_Base,int>* end();
	reverse_iterator<hamster::CAutoPtr<CMenuElement_Base,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CMenuElement_Base,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CMenuElement_Base,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CMenuElement_Base,int> *> rend();
	CAutoPtr<CMenuElement_Base,int>& front();
	CAutoPtr<CMenuElement_Base,int>& front();
	CAutoPtr<CMenuElement_Base,int>& back();
	CAutoPtr<CMenuElement_Base,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CMenuElement_Base,int>* erase();
	CAutoPtr<CMenuElement_Base,int>* erase();
	void clear();
	CAutoPtr<CMenuElement_Base,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CMenuElement_Base,int>* typed_array();
	CAutoPtr<CMenuElement_Base,int>* typed_array();
	CAutoPtr<CMenuElement_Base,int>* indexed_pointer();
	CAutoPtr<CMenuElement_Base,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

enum EScrollState {
	eScrollState_Idle = 0,
	eScrollState_Left = 1,
	eScrollState_Right = 2,
	eScrollState_Prefixing = 3
};

// warning: multiple differing types with the same name (size not equal)
struct type {
	char a;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,256> {
	type x[16];
};

struct MemoryBlocks<64,4,16> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,256> memory_;
	
public:
	MemoryBlocks<64,4,16>& operator=();
	MemoryBlocks();
	MemoryBlocks();
	void* operator[]();
	void* operator[]();
	unsigned int& allocation_index();
	unsigned int allocation_index();
	bool belongs();
	unsigned int block_index();
	char&[4][64] memory();
	char&[4][64] memory();
private:
	unsigned int memory_begin();
};

struct fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	EStateType value;
};

struct fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[36];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static EStateType& get_node_value(/* parameters unknown */);
	static EStateType& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers> *data;
};

struct buffer_container<__wchar_t,ri_detail::temp_string::default_string_context> {
	static __wchar_t buffer[256];
};

// warning: multiple differing types with the same name (type name not equal)
struct BPSubList {
private:
	PHushort m_listbase_and_length;
	
public:
	BPSubList& operator=();
	BPSubList();
	BPSubList();
	MAint Length();
	MAint Base();
	void Set();
};

// warning: multiple differing types with the same name (type name not equal)
typedef struct {
private:
	union {
	private:
		BPNode *m_pStaticsQuadTree;
		MAint m_iStaticsQuadTreeOffset;
	};
	MAint m_iNumNodes;
	union {
	private:
		PHstaticObject *m_pStaticInstance;
		MAint m_iStaticInstanceOffset;
	};
	MAint m_iNumStatics;
	MAreal m_RegionSize;
	MAreal m_MinX;
	MAreal m_MinZ;
	MAint m_IndexX;
	MAint m_IndexZ;
	MAint m_WorldEdgeLength;
	
public:
	BPstatics& operator=();
	BPstatics();
	BPstatics();
	void Resolve();
	PHuint GetNumNodes();
	MAreal GetRegionSize();
	MAreal GetOriginX();
	MAreal GetOriginZ();
	MAint MaxIndexAtLevel();
	float CellSizeAtLevel();
	MAv4 GetOrigin();
	MAv3 GetRelativePosition();
	MAv4 GetRelativePosition();
	MAint WorldEdgeLength();
	RegionId GetRegionId();
	PHuint IndexX();
	PHuint IndexZ();
	MAint IsRegion();
	MAint PointIsInRegion();
	PHuint GetNumInstances();
	PHstaticObject* GetStaticInstance();
	PHstaticObject* GetStaticInstance();
	BPNode* GetQuadTree();
	void SetChildOrder();
	void SetChildOrder();
	bool ThisIntersects();
	bool ThisIntersects();
	bool ThisIntersects();
} BPstatics;

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> value;
};

struct fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> value;
};

struct sReturnJoinedVehicle : sVehicleMessage {
	CAutoPtr<IVehicle,int> ret;
};

struct sReturnJoinedVehicleWithoutCrashingCamera : sReturnJoinedVehicle {
};

typedef struct {
	uint32 AttackTime;
	uint32 FadeTime;
	float AttackLevel;
	float FadeLevel;
} FORCE_ENVELOPE;

struct fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<IWeapon,int> value;
};

struct fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[36];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<IWeapon,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<IWeapon,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<IWatchPhysicsObject,int> value;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers> *data;
};

typedef fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> TOpponents;
typedef fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> TCheckpoints;

struct CAutoPtr<const QueryGameInterface<IGetPosition>,int> {
	QueryGameInterface<IGetPosition> *m_pPointer;
	
	CAutoPtr<const QueryGameInterface<IGetPosition>,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const QueryGameInterface<IGetPosition>,int>& operator=();
	QueryGameInterface<IGetPosition>* operator->();
	QueryGameInterface<IGetPosition>* operator QueryGameInterface<IGetPosition> *();
	bool operator<();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10658;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

enum EDataType {
	EDT_NONE = 0,
	EDT_STRING = 1,
	EDT_UINT = 2,
	EDT_FLOAT = 3,
	EDT_MAV4 = 4,
	EDT_BOOL = 5
};

struct SDataRequest {
	char *nameTag;
	EDataType dataType;
	void *dataAddress;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9580;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SMissionFingerprint {
	short unsigned int uiEntryID;
	unsigned char pStructureFingerprint[16];
	unsigned char pNodePropertiesFingerprint[16];
	unsigned char pActorPropertiesFingerprint[16];
};

struct ENTRY {
	kAction action;
	CAutoPtr<ILifeNode,int> node;
};

struct STarget {
	CAutoPtr<ITarget,int> pTarget;
	bool bShowArrow;
	EMapItem eItemType;
};

struct fixed_node<SCollectableObject,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SCollectableObject value;
};

struct fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	TPursuerPointer value;
};

struct fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static TPursuerPointer& get_node_value(/* parameters unknown */);
	static TPursuerPointer& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<CLife_AIPursuer,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	TTargetPointer value;
};

struct fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[18];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static TTargetPointer& get_node_value(/* parameters unknown */);
	static TTargetPointer& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<CLife_AITarget,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	TAntiTargetPointer value;
};

struct fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static TAntiTargetPointer& get_node_value(/* parameters unknown */);
	static TAntiTargetPointer& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<CLife_AIAntiTarget,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<SCollectableObject,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10087;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct iterator {
	uint8_t *m_iter;
	size_t m_size;
	EAttractorType m_type;
	
	iterator& operator=();
	iterator();
	iterator();
	iterator();
	Base& operator[]();
	Base* operator->();
	Base& operator*();
	const_iterator operator attractor::const_iterator();
};

struct CAutoPtr<const QueryGameInterface<IMovingObject>,int> {
	QueryGameInterface<IMovingObject> *m_pPointer;
	
	CAutoPtr<const QueryGameInterface<IMovingObject>,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const QueryGameInterface<IMovingObject>,int>& operator=();
	QueryGameInterface<IMovingObject>* operator->();
	QueryGameInterface<IMovingObject>* operator QueryGameInterface<IMovingObject> *();
	bool operator<();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10124;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<static_inst::Region,fuz::fixed_list_node_pointers> *data;
};

struct raw_data<CStringCollection::StringCollectionHeader,unsigned int,ri::fuz_container_failure_policy> {
private:
	header_and_data_type *m_buffer;
	size_t m_capacity;
	
public:
	raw_data<CStringCollection::StringCollectionHeader,unsigned int,ri::fuz_container_failure_policy>& operator=();
	raw_data();
	raw_data();
	raw_data();
	StringCollectionHeader& header();
	StringCollectionHeader& header();
	StringCollectionHeader& operator*();
	StringCollectionHeader& operator*();
	StringCollectionHeader* operator->();
	StringCollectionHeader* operator->();
	void* buffer();
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	unsigned int size_in_bytes();
	uint32& at();
	uint32& at();
	uint32& operator[]();
	uint32& operator[]();
	uint32* begin();
	uint32* begin();
	uint32* end();
	uint32* end();
	reverse_iterator<unsigned int *> rbegin();
	reverse_iterator<const unsigned int *> rbegin();
	reverse_iterator<unsigned int *> rend();
	reverse_iterator<const unsigned int *> rend();
	uint32& front();
	uint32& front();
	uint32& back();
	uint32& back();
	void push_back();
	void pop_back();
	uint32* erase();
	uint32* erase();
	void clear();
	uint32* insert();
	void resize();
	void resize();
	void reserve();
	void swap();
private:
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	static void validate_container_length(/* parameters unknown */);
	void set_size();
};

struct SModuleAndManager {
	IChunkDataModule *piModule;
	IChunkDataManager *piManager;
};

struct CAutoPtr<QueryGameInterface<IMovingObject>,int> {
	QueryGameInterface<IMovingObject> *m_pPointer;
	
	CAutoPtr<QueryGameInterface<IMovingObject>,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<QueryGameInterface<IMovingObject>,int>& operator=();
	QueryGameInterface<IMovingObject>* operator->();
	QueryGameInterface<IMovingObject>* operator QueryGameInterface<IMovingObject> *();
	bool operator<();
};

struct sOpenCarDoorInstruction : sVehicleMessage {
	sOpenTheDoor data;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10170;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9970;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9861;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10207;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10601;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11035;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct sFlagOnOff {
	ePartSubType panelid;
	bool onoff;
};

struct sPanelFlagInstruction<eMsgPanelNoLoose> : sVehicleMessage {
	sFlagOnOff data;
};

struct sPanelFlagInstruction<eMsgPanelNoDetach> : sVehicleMessage {
	sFlagOnOff data;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10757;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct IMemoryUnit : IInterface {
	IMemoryUnit& operator=();
	IMemoryUnit();
	IMemoryUnit();
	/* vtable[1] */ virtual IMemoryUnit(IMemoryUnit*, int, void);
	/* vtable[2] */ virtual bool Initialise();
	/* vtable[3] */ virtual void Release();
	/* vtable[4] */ virtual void Update();
	/* vtable[5] */ virtual bool SetDirectory();
	/* vtable[6] */ virtual void SetCopyProtection();
	/* vtable[7] */ virtual bool IsBusy();
	/* vtable[8] */ virtual bool IsPresent();
	/* vtable[9] */ virtual bool IsFormatted();
	/* vtable[10] */ virtual bool HasChanged();
	/* vtable[11] */ virtual void ClearChanged();
	/* vtable[12] */ virtual float GetUsage();
	/* vtable[13] */ virtual uint32 GetBlockSize();
	/* vtable[14] */ virtual uint32 GetBlocksFree();
	/* vtable[15] */ virtual bool GetResult();
	/* vtable[16] */ virtual MU_ERROR GetLastError();
	/* vtable[17] */ virtual uint32 CalcFileSize();
	/* vtable[18] */ virtual RI_HMUFILE FindFirstFile();
	/* vtable[19] */ virtual bool FindNextFile();
	/* vtable[20] */ virtual void FindNextFileClose();
	/* vtable[21] */ virtual RI_HMUFILE FindFirstDirectory();
	/* vtable[22] */ virtual bool FindNextDirectory();
	/* vtable[23] */ virtual void FindNextDirectoryClose();
	/* vtable[24] */ virtual bool ReadFile();
	/* vtable[25] */ virtual bool WriteFile();
	/* vtable[26] */ virtual bool RenameFile();
	/* vtable[27] */ virtual bool DeleteFile();
	/* vtable[28] */ virtual bool Format();
	/* vtable[29] */ virtual bool HasIOCompleted();
};

typedef int _iconVu0IVECTOR[4];
typedef float _iconVu0FVECTOR[4];

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	eState_Idle = 0,
	eState_Allocating = 1,
	eState_Seeking = 2,
	eState_Reading = 3,
	eState_Upload = 4,
	eState_Uploading = 5,
	eState_SPUTransfer = 6,
	eState_CheckSPUTransfer = 7,
	eState_AllocatingFromMemory = 8,
	eState_DMAing = 9,
	eState_SetSPUAddress = 10,
	eState_UploadToAddress = 11
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10215;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10266;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (size not equal)
struct sOut {
	float ftemp;
	bool bnitro;
};

struct sQueryNitroState : sVehicleMessage {
	sOut data;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,128> {
	type x[8];
};

struct iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > {
	link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	CParticleEffectInstance* operator->();
	CParticleEffectInstance& operator*();
	iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<CParticleEffectInstance,const CParticleEffectInstance,const ri::chain::link<CParticleEffectInstance,ri::chain::impl::DefaultGroupId> > operator--();
};

struct SCreatedCharacters {
	uint32 deadTimer;
	ECreationReason creationReason;
	ICharacter *pCharacter;
	
	SCreatedCharacters& operator=();
	SCreatedCharacters();
	SCreatedCharacters();
	bool operator==();
	bool operator!=();
};

struct fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> > value;
};

struct binary_function<const EVehicleDoor,const EVehicleDoor,bool> {
};

struct binary_function<const hamster::CAutoPtr<IVehicle,int>,const hamster::CAutoPtr<IVehicle,int>,bool> {
};

struct fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SCreatedCharacters value;
};

struct fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[240];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SCreatedCharacters& get_node_value(/* parameters unknown */);
	static SCreatedCharacters& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *data;
};

typedef int8_t GridCoord;

struct sSimpleInstruction<eMsgDriverEnterVehicle> : sVehicleMessage {
};

enum EDetails_GettingOut {
	EDetails_GettingOut_Teleport = -1,
	EDetails_GettingOut_Standard = 0,
	EDetails_GettingOut_BailingOut = 1,
	EDetails_GettingOut_BeingPulledOut = 2
};

struct sSimpleInstruction<eMsgDriverExitVehicle> : sVehicleMessage {
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,3088> {
	type x[772];
};

struct fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[36];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<IChunkDataModule,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<IChunkDataModule,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<IChunkDataModule,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct pair<const tVehicleModelUID,void *> {
	tVehicleModelUID first;
	void *second;
};

struct fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const tVehicleModelUID,void *> value;
};

struct fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const tVehicleModelUID,void *>& get_node_value(/* parameters unknown */);
	static pair<const tVehicleModelUID,void *>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<IChunkDataModule,int>& operator*();
	CAutoPtr<IChunkDataModule,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const tVehicleModelUID,void *>,fuz::fixed_list_node_pointers> *data;
};

struct SCatchUp<NDriver3Utilities::CAngle> {
	CAngle m_value;
	CAngle m_target;
	float m_fFactor;
	
	SCatchUp<NDriver3Utilities::CAngle>& operator=();
	SCatchUp();
	SCatchUp();
	void Step();
	void Step();
	CAngle& Get();
	CAngle& GetTarget();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,20> {
	type x[5];
};

struct SCatchUp<MAv4> {
	MAv4 m_value;
	MAv4 m_target;
	float m_fFactor;
	
	SCatchUp<MAv4>& operator=();
	SCatchUp();
	SCatchUp();
	void Step();
	void Step();
	MAv4& Get();
	MAv4& GetTarget();
};

struct CCatchUp<MAv4> : SCatchUp<MAv4> {
	CCatchUp<MAv4>& operator=();
	CCatchUp();
	CCatchUp();
	void SetTarget();
	void Snap();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,48> {
	type x[3];
};

struct IChaseCameraSettings : IGetPosition {
	IChaseCameraSettings& operator=();
	IChaseCameraSettings();
	IChaseCameraSettings();
	/* vtable[1] */ virtual IChaseCameraSettings(IChaseCameraSettings*, int, void);
	/* vtable[4] */ virtual void Initialise();
	/* vtable[5] */ virtual void RegisterObserver();
	/* vtable[6] */ virtual void UnregisterObserver();
	/* vtable[7] */ virtual void Step();
	/* vtable[8] */ virtual SChaseCameraSettings& GetSettings();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,1024> {
	type x[256];
};

struct MemoryBlocks<32,32,4> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,1024> memory_;
	
public:
	MemoryBlocks<32,32,4>& operator=();
	MemoryBlocks();
	MemoryBlocks();
	void* operator[]();
	void* operator[]();
	unsigned int& allocation_index();
	unsigned int allocation_index();
	bool belongs();
	unsigned int block_index();
	char&[32][32] memory();
	char&[32][32] memory();
private:
	unsigned int memory_begin();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,4096> {
	type x[1024];
};

struct MemoryBlocks<64,64,4> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,4096> memory_;
	
public:
	MemoryBlocks<64,64,4>& operator=();
	MemoryBlocks();
	MemoryBlocks();
	void* operator[]();
	void* operator[]();
	unsigned int& allocation_index();
	unsigned int allocation_index();
	bool belongs();
	unsigned int block_index();
	char&[64][64] memory();
	char&[64][64] memory();
private:
	unsigned int memory_begin();
};

typedef struct {
	unsigned int data;
	unsigned int addr;
	unsigned int size;
	unsigned int mode;
} sceSifDmaData;

struct memory_block_header {
	memory_block_header *pPreviousBlockHeader;
	memory_block_header *pNextBlockHeader;
	int iBlockSize;
	short int sAlignement;
	short int sFlags;
};

typedef memory_block_header MEMORY_BLOCK_HEADER;

struct CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> {
private:
	RemappedInput m_minus;
	RemappedInput m_plus;
	float m_fValue;
	
public:
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput>& operator=();
	CInputModifier_TwoButtonsToStick();
	CInputModifier_TwoButtonsToStick();
	float GetValue();
	void Step();
};

struct helper<NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > > *> {
	helper<NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > > *>& operator=();
	helper();
	helper();
	static CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > >* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct sCameraSpaceInstanceState {
	static float ZBIAS;
	MAm4 mtx;
	
	sCameraSpaceInstanceState& operator=();
	sCameraSpaceInstanceState();
	sCameraSpaceInstanceState();
	void Set();
};

struct helper<NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> > *> {
	helper<NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> > *>& operator=();
	helper();
	helper();
	static CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> >* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

typedef struct {
	int real;
	int imag;
} complex int;

enum cmp_type {
	CMP_SI = 0,
	CMP_DI = 1,
	CMP_SF = 2,
	CMP_DF = 3,
	CMP_MAX = 4
};

enum delay_type {
	DELAY_NONE = 0,
	DELAY_LOAD = 1,
	DELAY_HILO = 2,
	DELAY_HILO1 = 3,
	DELAY_FCMP = 4
};

enum processor_type {
	PROCESSOR_DEFAULT = 0,
	PROCESSOR_R3000 = 1,
	PROCESSOR_R3900 = 2,
	PROCESSOR_R6000 = 3,
	PROCESSOR_R4000 = 4,
	PROCESSOR_R4100 = 5,
	PROCESSOR_R4300 = 6,
	PROCESSOR_R4600 = 7,
	PROCESSOR_R4650 = 8,
	PROCESSOR_R5000 = 9,
	PROCESSOR_R5400 = 10,
	PROCESSOR_R5900 = 11,
	PROCESSOR_R8000 = 12
};

enum mips_abicalls_type {
	MIPS_ABICALLS_NO = 0,
	MIPS_ABICALLS_YES = 1
};

enum block_move_type {
	BLOCK_MOVE_NORMAL = 0,
	BLOCK_MOVE_NOT_LAST = 1,
	BLOCK_MOVE_LAST = 2
};

enum reg_class {
	NO_REGS = 0,
	M16_NA_REGS = 1,
	M16_REGS = 2,
	T_REG = 3,
	M16_T_REGS = 4,
	GR_REGS = 5,
	FP_REGS = 6,
	HI_REG = 7,
	LO_REG = 8,
	HILO_REG = 9,
	MD_REGS = 10,
	HI_AND_GR_REGS = 11,
	LO_AND_GR_REGS = 12,
	HILO_AND_GR_REGS = 13,
	HI1_REG = 14,
	LO1_REG = 15,
	HILO1_REG = 16,
	MD1_REGS = 17,
	HI1_AND_GR_REGS = 18,
	LO1_AND_GR_REGS = 19,
	HILO1_AND_GR_REGS = 20,
	HI01_REG = 21,
	LO01_REG = 22,
	HILO01_REG = 23,
	MD01_REGS = 24,
	HI01_AND_GR_REGS = 25,
	LO01_AND_GR_REGS = 26,
	HILO01_AND_GR_REGS = 27,
	ST_REGS = 28,
	ALL_REGS = 29,
	LIM_REG_CLASSES = 30
};

struct mips_frame_info {
	long int total_size;
	long int var_size;
	long int args_size;
	long int extra_size;
	int gp_reg_size;
	int fp_reg_size;
	long int mask;
	long int fmask;
	long int gp_save_offset;
	long int fp_save_offset;
	long int gp_sp_offset;
	long int fp_sp_offset;
	int initialized;
	int num_gp;
	int num_fp;
	long int insns_len;
};

struct mips_args {
	int gp_reg_found;
	int arg_number;
	int arg_words;
	int fp_arg_words;
	int last_arg_fp;
	int fp_code;
	int num_adjusts;
	rtx_def *adjust[8];
};

typedef mips_args CUMULATIVE_ARGS;

enum machine_mode {
	VOIDmode = 0,
	PQImode = 1,
	QImode = 2,
	PHImode = 3,
	HImode = 4,
	PSImode = 5,
	SImode = 6,
	PDImode = 7,
	DImode = 8,
	TImode = 9,
	OImode = 10,
	QFmode = 11,
	HFmode = 12,
	TQFmode = 13,
	SFmode = 14,
	DFmode = 15,
	XFmode = 16,
	TFmode = 17,
	QCmode = 18,
	HCmode = 19,
	SCmode = 20,
	DCmode = 21,
	XCmode = 22,
	TCmode = 23,
	CQImode = 24,
	CHImode = 25,
	CSImode = 26,
	CDImode = 27,
	CTImode = 28,
	COImode = 29,
	BLKmode = 30,
	CCmode = 31,
	MAX_MACHINE_MODE = 32
};

enum mode_class {
	MODE_RANDOM = 0,
	MODE_INT = 1,
	MODE_FLOAT = 2,
	MODE_PARTIAL_INT = 3,
	MODE_CC = 4,
	MODE_COMPLEX_INT = 5,
	MODE_COMPLEX_FLOAT = 6,
	MAX_MODE_CLASS = 7
};

typedef int wchar_t;
typedef unsigned int wint_t;
typedef unsigned char UQItype;
typedef long int word_type;

struct DIstruct {
	SItype low;
	SItype high;
};

typedef union {
	DIstruct s;
	DItype ll;
} DIunion;

typedef short int HItype;
typedef int __gthread_mutex_t;

typedef struct {
	void *start_region;
	void *end_region;
	void *exception_handler;
} old_exception_table;

typedef void* (*__eh_matcher)(/* parameters unknown */);

enum exception_source_language {
	EH_LANG_C89 = 1,
	EH_LANG_C = 2,
	EH_LANG_Ada83 = 3,
	EH_LANG_C_plus_plus = 4,
	EH_LANG_Cobol74 = 5,
	EH_LANG_Cobol85 = 6,
	EH_LANG_Fortran77 = 7,
	EH_LANG_Fortran90 = 8,
	EH_LANG_Pascal83 = 9,
	EH_LANG_Modula2 = 10,
	EH_LANG_Java = 11,
	EH_LANG_Mips_Assembler = 32769
};

// warning: multiple differing types with the same name (size not equal)
typedef struct {
	long int __delta;
	long int __index;
	void *__pfn;
	long int __delta2;
} __vtbl_ptr_type;

typedef struct {
	MAm4 worldToCamera;
	MAm4 worldToScreen;
	MAv4 clipPlanes[5];
	float lightDirection0[3];
	uint32 roadSubdivisionFlag;
	float lightDirection1[3];
	float hyperlowClipTranslateZ;
	float lightDirection2[3];
	float hyperlowClipScaleZ;
	MAv4 lightColours[3];
	float ambientColour[3];
	float effectiveNear;
	MAv4 shadowDirection;
	MAv4 cameraScale;
	struct {
		uint128 tag;
		A_D scissor;
		A_D test;
		A_D alpha;
		A_D dimx;
		A_D clamp;
		A_D xyoffset;
	} gifPacket;
} VUViewportData;

typedef struct {
	VUViewportData viewport[2];
	struct {
		uint128 tag;
	} dummyGifPacket;
	uint128 fbGeomTag;
	struct {
		uint128 tag;
		A_D frame;
		A_D dthe;
	} texturePassGifPacket;
	uint128 lbGeomTag;
	struct {
		uint128 tag;
		A_D frame;
		A_D dthe;
	} lightingPassGifPacket;
	uint128 e1GeomTag;
	struct {
		uint128 tag;
		A_D frame;
		A_D dthe;
		A_D tex0;
		A_D tex1;
		A_D test;
		A_D alpha;
	} envmapPass1GifPacket;
	uint128 e2GeomTag;
	struct {
		uint128 tag;
		A_D frame;
		A_D dthe;
		A_D tex0;
		A_D tex1;
		A_D test;
		A_D alpha;
	} envmapPass2GifPacket;
	struct {
		uint128 tag;
		A_D tex0;
		A_D tex1;
		A_D miptbp1;
		A_D prim;
		A_D extra1;
		A_D extra2;
		A_D extra3;
	} substanceGifPacket;
	uint128 packedGifTag;
	uint128 spriteGifTag;
	uint128 alphaSpriteGifTag;
} VUFrameData;

typedef struct {
	MAv4 ambientColour;
	MAv4 lightDirection[3];
	MAv4 lightColour[3];
} BinInformation;

typedef struct {
	PS2Viewport *viewport;
	unsigned char binInformationIndex[91];
} ViewportData;

struct ChainData {
	DmaEntry *flusha;
	unsigned int freeVramAddress;
	unsigned int remainingVram;
};

struct _sceGifPackFog {
	unsigned int pad[3];
	u_int F;
};

typedef struct {
	A_D uv;
	A_D xyz;
} TexturedSpriteVertexRegs;

typedef struct {
	A_D xyz;
} SpriteVertexRegs;

typedef struct {
	uint32 unpack;
	float direction[3][3];
	uint32 stmask;
	uint32 mask;
} BinDirectioner;

typedef struct {
	uint64 uv;
	uint64 xyz;
} PackedTexturedSpriteVertexRegs;

typedef long unsigned int clock_t;
typedef long int time_t;
typedef __uint32_t ULong;

// warning: multiple differing types with the same name (type name not equal)
struct _Bigint {
	_Bigint *_next;
	int _k;
	int _maxwds;
	int _sign;
	int _wds;
	ULong _x[1];
};

typedef union {
	double value;
	struct {
		__uint32_t lsw;
		__uint32_t msw;
	} parts;
} ieee_double_shape_type;

typedef union {
	float value;
	__uint32_t word;
} ieee_float_shape_type;

typedef signed char _G_int8_t;
typedef unsigned char _G_uint8_t;
typedef short int _G_int16_t;
typedef short unsigned int _G_uint16_t;
typedef int _G_int32_t;
typedef long int _G_int64_t;
typedef long unsigned int _G_uint64_t;
typedef long long int _G_llong;
typedef long long unsigned int _G_ullong;
typedef long unsigned int _G_clock_t;
typedef short int _G_dev_t;
typedef short unsigned int _G_gid_t;
typedef short unsigned int _G_ino_t;
typedef int _G_mode_t;
typedef short unsigned int _G_nlink_t;
typedef int _G_pid_t;
typedef int _G_ptrdiff_t;
typedef long unsigned int _G_sigset_t;
typedef long int _G_time_t;
typedef short unsigned int _G_uid_t;
typedef int _G_wchar_t;
typedef unsigned int _G_wint_t;

// warning: multiple differing types with the same name (enum constant not equal)
enum open_mode {
	input = 1,
	output = 2,
	atend = 4,
	append = 8
};

enum io_state {
	goodbit = 0,
	eofbit = 1,
	failbit = 2,
	badbit = 4
};

// warning: multiple differing types with the same name (enum constant not equal)
enum open_mode {
	in = 1,
	out = 2,
	ate = 4,
	app = 8,
	trunc = 16,
	nocreate = 32,
	noreplace = 64,
	bin = 128,
	binary = 128
};

typedef _fpos_t fpos_t;

typedef struct {
	int quot;
	int rem;
} div_t;

typedef struct {
	long int quot;
	long int rem;
} ldiv_t;

typedef long int daddr_t;
typedef short unsigned int ino_t;
typedef short int dev_t;
typedef long int off_t;
typedef short unsigned int uid_t;
typedef short unsigned int gid_t;
typedef int pid_t;
typedef long int key_t;
typedef long int ssize_t;
typedef unsigned int mode_t;
typedef short unsigned int nlink_t;

struct stat {
	dev_t st_dev;
	ino_t st_ino;
	mode_t st_mode;
	nlink_t st_nlink;
	uid_t st_uid;
	gid_t st_gid;
	dev_t st_rdev;
	off_t st_size;
	time_t st_atime;
	long int st_spare1;
	time_t st_mtime;
	long int st_spare2;
	time_t st_ctime;
	long int st_spare3;
	long int st_blksize;
	long int st_blocks;
	long int st_spare4[2];
};

struct flock {
	short int l_type;
	short int l_whence;
	long int l_start;
	long int l_len;
	short int l_pid;
	short int l_xxx;
};

typedef void (*new_handler)(/* parameters unknown */);
struct OBobject;
struct reverse_iterator<hamster::CAutoPtr<CPropLocator,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CPropLocator,int> *>;
struct OBmulti;
struct MMmodelList;
struct reverse_iterator<hamster::CAutoPtr<IInput,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<IInput,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct PHbaseObj;
struct BPRegion;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct t_MatrixPalette;
struct reverse_iterator<CHUNKHEADER *>;
struct reverse_iterator<const CHUNKHEADER *>;
struct reverse_iterator<void **>;
struct reverse_iterator<void *const *>;
struct reverse_iterator<char *>;
struct reverse_iterator<const char *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *>;
struct reverse_iterator<const fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<short unsigned int *>;
struct reverse_iterator<const short unsigned int *>;
struct reverse_iterator<AI::Manager::vehicleSpecificationWithWeight *>;
struct reverse_iterator<const AI::Manager::vehicleSpecificationWithWeight *>;
struct reverse_iterator<hamster::CAutoPtr<AttractorRegionDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<AttractorRegionDataModule,int> *>;
struct COverlayAnimationState;
struct reverse_iterator<hamster::CAutoPtr<SubAnimation,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<SubAnimation,int> *>;
struct reverse_iterator<float *>;
struct reverse_iterator<const float *>;
struct reverse_iterator<hamster::CAutoPtr<ICharacter,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<ICharacter,int> *>;
struct reverse_iterator<ParticleEffectData::SParticleFrame **>;
struct reverse_iterator<ParticleEffectData::SParticleFrame *const *>;
struct reverse_iterator<CEmitterData *>;
struct reverse_iterator<const CEmitterData *>;
struct reverse_iterator<CParticleEffectData *>;
struct reverse_iterator<const CParticleEffectData *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<CitySpoolBuffer **>;
struct reverse_iterator<CitySpoolBuffer *const *>;
struct reverse_iterator<SpoolableEntity **>;
struct reverse_iterator<SpoolableEntity *const *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct value_compare;
struct reverse_iterator<LevelStartPoints *>;
struct reverse_iterator<const LevelStartPoints *>;
struct VolumeTable;
struct reverse_iterator<ParticleEffectData::EffectRef *>;
struct reverse_iterator<const ParticleEffectData::EffectRef *>;
struct reverse_iterator<CLifeEventDataManager::SChunkEvent *>;
struct reverse_iterator<const CLifeEventDataManager::SChunkEvent *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
enum TargetTypeEnum};
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
enum AntiTargetTypeEnum};
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **>;
struct reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **>;
struct reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *>;
struct reverse_iterator<AISearchPathFinderCellMapClass::sTemporaryBlockage *>;
struct reverse_iterator<const AISearchPathFinderCellMapClass::sTemporaryBlockage *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *>;
struct reverse_iterator<const ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<IChunkBuffer,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<IChunkBuffer,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<int *>;
struct reverse_iterator<const int *>;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<VVPointerAndDistanceSquaredStruct *>;
struct reverse_iterator<const VVPointerAndDistanceSquaredStruct *>;
struct reverse_iterator<AI::Manager::VehicleSpecificationCountClass *>;
struct reverse_iterator<const AI::Manager::VehicleSpecificationCountClass *>;
struct reverse_iterator<SObserverData *>;
struct reverse_iterator<const SObserverData *>;
struct reverse_iterator<MAv4 *>;
struct reverse_iterator<const MAv4 *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Road::Class *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AISearchRouteFinderStateClass *,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct PHengine;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<PedestrianClass,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<PedestrianClass,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<AI::Collider::Class *>;
struct reverse_iterator<const AI::Collider::Class *>;
struct reverse_iterator<const AI::Cop::Character::Class **>;
struct reverse_iterator<const AI::Cop::Character::Class *const *>;
struct reverse_iterator<CharacterSoundManager::Category::Cop::Enum *>;
struct reverse_iterator<const CharacterSoundManager::Category::Cop::Enum *>;
struct reverse_iterator<AI::Cop::Felon::Suspect::Satellite::Class *>;
struct reverse_iterator<const AI::Cop::Felon::Suspect::Satellite::Class *>;
struct reverse_iterator<hamster::CAutoPtr<PropDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<PropDataModule,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<AnimatedObjectDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<AnimatedObjectDataModule,int> *>;
struct reverse_iterator<hamster::CAutoPtr<AttractorSuperRegionDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<AttractorSuperRegionDataModule,int> *>;
struct reverse_iterator<hamster::CAutoPtr<CSkeleton,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CSkeleton,int> *>;
struct CSkeletonMacro;
struct REQUEST;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<CCharacterCategoryManager::SCharacterCategoryPair *>;
struct reverse_iterator<const CCharacterCategoryManager::SCharacterCategoryPair *>;
struct reverse_iterator<CloudQuad *>;
struct reverse_iterator<const CloudQuad *>;
struct reverse_iterator<CloudQuadInstance *>;
struct reverse_iterator<const CloudQuadInstance *>;
struct reverse_iterator<SCloudPositionAngles *>;
struct reverse_iterator<const SCloudPositionAngles *>;
struct reverse_iterator<litter_manager::litter_model_type *>;
struct reverse_iterator<const litter_manager::litter_model_type *>;
struct reverse_iterator<litter_manager::static_litter_type *>;
struct reverse_iterator<const litter_manager::static_litter_type *>;
struct reverse_iterator<litter_manager::moving_litter_type *>;
struct reverse_iterator<const litter_manager::moving_litter_type *>;
struct reverse_iterator<CChunkFile *>;
struct reverse_iterator<const CChunkFile *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CDataManager::SLifeEventData,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<IChunkDataManager,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<IChunkDataManager,int> *>;
struct reverse_iterator<hamster::CAutoPtr<RegionPhysicsDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<RegionPhysicsDataModule,int> *>;
struct reverse_iterator<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<SuperRegionPhysicsDataModule,int> *>;
struct reverse_iterator<hamster::CAutoPtr<InstanceDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<InstanceDataModule,int> *>;
struct reverse_iterator<hamster::CAutoPtr<TerrainDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<TerrainDataModule,int> *>;
struct reverse_iterator<hamster::CAutoPtr<SceneDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<SceneDataModule,int> *>;
struct reverse_iterator<CSpooledVehicleSoundModule **>;
struct reverse_iterator<CSpooledVehicleSoundModule *const *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct ReleaseInfo;
struct reverse_iterator<SpoolableResourceManager::ReleaseInfo *>;
struct reverse_iterator<const SpoolableResourceManager::ReleaseInfo *>;
struct reverse_iterator<hamster::CAutoPtr<ProjectedMeshDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<ProjectedMeshDataModule,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<mission_dependencies::SObject,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<CMenuElement_Base,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CMenuElement_Base,int> *>;
struct reverse_iterator<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> *>;
struct reverse_iterator<const fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> *>;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct const_iterator<ITimeFrame,ri::chain::impl::DefaultGroupId>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<SBasicRacer *>;
struct reverse_iterator<const SBasicRacer *>;
struct reverse_iterator<hamster::CAutoPtr<ILifeActor,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<ILifeActor,int> *>;
struct reverse_iterator<CActiveNodeCollectionManager::ENTRY *>;
struct reverse_iterator<const CActiveNodeCollectionManager::ENTRY *>;
struct reverse_iterator<hamster::CAutoPtr<ILifeEntity,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<ILifeEntity,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<CLifeEventList,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CLifeEventList,int> *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<CLifeInstance_Character,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CLifeInstance_Character,int> *>;
struct reverse_iterator<hamster::CAutoPtr<CLifeInstance_Vehicle,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CLifeInstance_Vehicle,int> *>;
struct reverse_iterator<hamster::CAutoPtr<ILifeActor_Prop,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<ILifeActor_Prop,int> *>;
struct reverse_iterator<hamster::CAutoPtr<CLifeActor_Helicopter,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CLifeActor_Helicopter,int> *>;
struct reverse_iterator<CTargetManager::STarget *>;
struct reverse_iterator<const CTargetManager::STarget *>;
struct reverse_iterator<CTargetManager::SObjectiveIcon *>;
struct reverse_iterator<const CTargetManager::SObjectiveIcon *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIPursuer,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AITarget,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<CLife_AIAntiTarget,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct CLifeActor_AIChaseTarget;
struct IPathParameter;
struct CRecording;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<unsigned int *>;
struct reverse_iterator<const unsigned int *>;
struct reverse_iterator<CLifeSceneData::SModuleAndManager *>;
struct reverse_iterator<const CLifeSceneData::SModuleAndManager *>;
struct reverse_iterator<hamster::CAutoObject<Input_impl> *>;
struct reverse_iterator<const hamster::CAutoObject<Input_impl> *>;
struct reverse_iterator<CLifeActorFactory::ActorEntry *>;
struct reverse_iterator<const CLifeActorFactory::ActorEntry *>;
struct reverse_iterator<CLifeNodeCollection<1024>::NodeRef *>;
struct reverse_iterator<const CLifeNodeCollection<1024>::NodeRef *>;
struct reverse_iterator<CLifeNodeFactory::NodeEntry *>;
struct reverse_iterator<const CLifeNodeFactory::NodeEntry *>;
struct reverse_iterator<InternalScriptCounter *>;
struct reverse_iterator<const InternalScriptCounter *>;
struct reverse_iterator<const char *const *>;
struct reverse_iterator<const WireInternals::WireCollectionHeader *>;
struct reverse_iterator<const actorSets::CollectionHeader *>;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<life_vehicle_acquisition::SVehicle,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
enum eHaltReason};
struct reverse_iterator<hamster::CAutoPtr<CMenuScreen,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<CMenuScreen,int> *>;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<unsigned int,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<ParticleEffectReference *>;
struct reverse_iterator<const ParticleEffectReference *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<lighting_env::LightSource *>;
struct reverse_iterator<const lighting_env::LightSource *>;
struct reverse_iterator<lighting_env::LightVolume *>;
struct reverse_iterator<const lighting_env::LightVolume *>;
struct const_iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId>;
struct iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId>;
struct reverse_iterator<const SVehicleSoundSpec **>;
struct reverse_iterator<const SVehicleSoundSpec *const *>;
struct operator_brackets_proxy<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > >;
struct reverse_iterator<static_inst::DrawOrder *>;
struct reverse_iterator<const static_inst::DrawOrder *>;
struct reverse_iterator<Explodee *>;
struct reverse_iterator<const Explodee *>;
struct reverse_iterator<hamster::CAutoPtr<const IVehicle,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<const IVehicle,int> *>;
struct reverse_iterator<litter_manager::source_quad_type *>;
struct reverse_iterator<const litter_manager::source_quad_type *>;
struct reverse_iterator<SpoolableResourceManager::ReleaseInfo **>;
struct reverse_iterator<SpoolableResourceManager::ReleaseInfo *const *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<IDrawToViewport,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<IDrawToViewport,int> *>;
struct reverse_iterator<hamster::cage_detail::cage_object_registration_refcount *>;
struct reverse_iterator<const hamster::cage_detail::cage_object_registration_refcount *>;
struct reverse_iterator<void * (**)(void *)>;
struct reverse_iterator<void * (*const *)(void *)>;
struct reverse_iterator<hamster::registration_pair *>;
struct reverse_iterator<const hamster::registration_pair *>;
struct reverse_iterator<CAnimClipsModule::CClipArrayElement *>;
struct reverse_iterator<const CAnimClipsModule::CClipArrayElement *>;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<hamster::CAutoPtr<IChunkDataModule,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<IChunkDataModule,int> *>;
struct reverse_iterator<chunk_buffer::registration *>;
struct reverse_iterator<const chunk_buffer::registration *>;
struct DIRLISTING;
struct LINEINFO;
struct reverse_iterator<CGameFont::LINEINFO *>;
struct reverse_iterator<const CGameFont::LINEINFO *>;
struct FONTCHAR;
struct reverse_iterator<CGameFont::FONTCHAR *>;
struct reverse_iterator<const CGameFont::FONTCHAR *>;
struct CHARDATA;
struct FONTWINDOW;
struct reverse_iterator<IUserCommand **>;
struct reverse_iterator<IUserCommand *const *>;
struct STask;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct SubModelPrivateData;
enum EContainerType};
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool>;
struct reverse_iterator<CVehicleManager::SVehicleData *>;
struct reverse_iterator<const CVehicleManager::SVehicleData *>;
struct reverse_iterator<const CVehicleManager::sVultureData *>;
struct reverse_iterator<hamster::CAutoPtr<IVehicle,int> *>;
struct reverse_iterator<const hamster::CAutoPtr<IVehicle,int> *>;
struct operator_brackets_proxy<boost::reverse_iterator<CVehicleManager::sVultureData *> >;
struct reverse_iterator<{anonymous}::SVehicleAndDistance *>;
struct reverse_iterator<const {anonymous}::SVehicleAndDistance *>;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct rtx_def;
struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >;
struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
struct reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass,7,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >;
enum ECompressionType};
enum ESubstanceType};
enum ESubstanceEffect};
enum ESubstanceFlags};
enum EEnvMapType};
enum EMaterialType};
struct IMGHDR;
struct FONTHEADER;
