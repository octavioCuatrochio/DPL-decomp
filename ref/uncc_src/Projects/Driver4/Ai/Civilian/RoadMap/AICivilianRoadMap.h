// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_CIVILIAN_ROADMAP_AICIVILIANROADMAP_H
#define PROJECTS_DRIVER4_AI_CIVILIAN_ROADMAP_AICIVILIANROADMAP_H

typedef AICivilianRoadMapClass *AICivilianRoadMapAutoPtrClass;

struct ResidentAreaChangedEventInterface : IInterface {
	ResidentAreaChangedEventInterface& operator=();
	ResidentAreaChangedEventInterface();
	ResidentAreaChangedEventInterface();
	/* vtable[1] */ virtual ResidentAreaChangedEventInterface(ResidentAreaChangedEventInterface*, int, void);
	/* vtable[2] */ virtual void residentAreaChangedEvent();
};

struct AICivilianRoadMapBlockageClass {
private:
	Class *m_roadNormalLanePtr;
	unsigned int m_numberOfReferences;
	
public:
	AICivilianRoadMapBlockageClass& operator=();
	AICivilianRoadMapBlockageClass();
	AICivilianRoadMapBlockageClass();
	Class* roadNormalLanePtr();
	unsigned int numberOfReferences();
	void incrementNumberOfReferences();
	void decrementNumberOfReferences();
};

typedef fixed_list<AICivilianRoadMapBlockageClass,32,ri::fuz_container_failure_policy> AICivilianRoadMapBlockageListClass;

struct fixed_list<AICivilianRoadMapBlockageClass,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICivilianRoadMapBlockageClass,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AICivilianRoadMapBlockageClass& front();
	AICivilianRoadMapBlockageClass& front();
	AICivilianRoadMapBlockageClass& back();
	AICivilianRoadMapBlockageClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICivilianRoadMapBlockageClass,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianRoadMapBlockageClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AICivilianRoadMapClass : ResidentAreaChangedEventInterface {
private:
	float m_maximumRadiusArray[2];
	float m_reciprocalMaximumRadiusArray[2];
	Class *m_atlasPtr;
	AIPingRoadDoughnutIntersectionClass m_pingRoadDoughnutIntersectionArrayArray[2][64];
	unsigned int m_numberOfPingRoadDoughnutIntersectionsArray[2];
	AIPingRoadDiscIntersectionRangeClass m_pingRoadDiscIntersectionRangeArrayArray[2][64];
	unsigned int m_numberOfPingRoadDiscIntersectionRangesArray[2];
	float m_rTotalLengthOfPingRanges[2];
	AICivilianRoadMapBlockageListClass m_blockageList;
	bool m_bPreviousSpoolDataIsValid;
	
public:
	AICivilianRoadMapClass& operator=();
	AICivilianRoadMapClass();
	/* vtable[1] */ virtual AICivilianRoadMapClass(AICivilianRoadMapClass*, int, void);
	AICivilianRoadMapClass();
	void initialise(float civilianCarMaximumRadius, float pedestrianMaximumRadius, Class &atlas);
	unsigned int numberOfPingRoadDoughnutIntersections(AICivilianRoadMapAIPingTypeEnum pingType);
	unsigned int numberOfPingRoadDiscIntersectionRanges(AICivilianRoadMapAIPingTypeEnum pingType);
	MAreal totalLengthOfPingRanges(AICivilianRoadMapAIPingTypeEnum pingType);
	Class* pingRoadDoughnutIntersectionRoadPtr(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex);
	float pingRoadDoughnutIntersectionParameter(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex);
	MAv2 pingRoadDoughnutIntersectionPingSpacePosition(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex);
	MAv2 pingRoadDoughnutIntersectionPingSpaceDirectionUnit(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int pingRoadDoughnutIntersectionIndex);
	Class* pingRoadDiscIntersectionRangeRoadPtr(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int AIPingAIRoadDiscIntersectionRangeIndex);
	float pingRoadDiscIntersectionRangeMinimumParameter(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int AIPingAIRoadDiscIntersectionRangeIndex);
	float pingRoadDiscIntersectionRangeParameterRange(AICivilianRoadMapAIPingTypeEnum pingType, unsigned int AIPingAIRoadDiscIntersectionRangeIndex);
	void setMaximumRadius(AICivilianRoadMapAIPingTypeEnum pingType, float maximumRadius);
	/* vtable[2] */ virtual void residentAreaChangedEvent();
	void GenerateSpecialCasePingRanges(MAreal maximumRadiusOverride);
	bool generateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum pingType, AICivilianRoadMapLaneEnum lane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
	bool generateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum pingType, AICivilianRoadMapLaneEnum lane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
	bool addBlockagePossible();
	void addBlockage(Class &roadNormalLane);
	void removeBlockage(Class &roadNormalLane);
	bool blocked(Class &roadNormalLane);
	uint8 GetBlockageLaneCount();
	uint8 GetBlockageLaneReferenceCount();
	bool GetPreviousSpoolDataIsValid();
	void SetPreviousSpoolDataIsValid(bool inPreviousSpoolDataIsValid);
};

enum AICivilianRoadMapAIPingTypeEnum {
	AICivilianRoadMapAIPingTypeCivilianCar = 0,
	AICivilianRoadMapAIPingTypePedestrian = 1,
	AICivilianRoadMapAIPingTypeNumberOf = 2
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICivilianRoadMapBlockageClass,fuz::fixed_list_node_pointers> *data;
};

extern __vtbl_ptr_type AICivilianRoadMapClass virtual table[4];
extern MAv2 previousSpoolCentrePosition;
extern CSingleton<AICivilianRoadMapClass,ESingletonType_AICivilianRoadMap,ECageType_End> AICivilianRoadMapSingleton;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void AICivilianRoadMapClass::~AICivilianRoadMapClass(int __in_chrg);
AICivilianRoadMapAutoPtrClass AICivilianRoadMapGetSingleton();
AICivilianRoadMapAutoPtrClass AICivilianRoadMapNew(float civilianCarMaximumRadius, float pedestrianMaximumRadius, Class &atlas);
void AICivilianRoadMapDelete(AICivilianRoadMapAutoPtrClass &autoPtr);
creator_function_return_type hamster::CHamsterObjectCreator<AICivilianRoadMapClass, AICivilianRoadMapClass>::Create();
void void hamster::DeleteSingletonObjectVar<AICivilianRoadMapClass>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_RoadMap_AICivilianRoadMap.cpp7Iaaaa();

#endif // PROJECTS_DRIVER4_AI_CIVILIAN_ROADMAP_AICIVILIANROADMAP_H
