// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAI_AICOPCARAI_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAI_AICOPCARAI_H

struct AIVector3FloatClass {
private:
	float m_x;
	float m_y;
	float m_z;
	
public:
	AIVector3FloatClass();
	AIVector3FloatClass();
	AIVector3FloatClass();
	AIVector3FloatClass();
	AIVector3FloatClass();
	AIVector3FloatClass& operator=();
	float x();
	float y();
	float z();
	void setX();
	void setY();
	void setZ();
	AIVector3FloatClass operator+();
	AIVector3FloatClass& operator+=();
	AIVector3FloatClass operator-();
	AIVector3FloatClass& operator-=();
	AIVector3FloatClass operator-();
	AIVector3FloatClass operator*();
	AIVector3FloatClass& operator*=();
	bool operator==();
	bool operator!=();
	float dot();
	float norm();
	AIVector3FloatClass normalised();
	AIVector3FloatClass& normalise();
	AIVector3FloatClass operator^();
	AIVector3FloatClass& operator^=();
	void convertPointersFromOffsets();
	float length();
	float reciprocalLength();
};

struct AICopControlPacketClass {
	AIVector3FloatClass v3DesiredCopPosition;
	AIVector3FloatClass v3TargetPosition;
	MAreal rTargetHeading;
	MAreal rTargetSpeed;
	uint8 ui8TargetHeight;
	MAreal rFollowingDistance;
	MAreal rThrustOverride;
	MAreal rSteerOverride;
	bool m_bRamAtEnd;
	bool bNewtarget;
};

enum ECopStatus {
	COP_STATUS_GAINING_TARGET = 0,
	COP_STATUS_AT_TARGET = 1,
	COP_STATUS_LOST_TARGET = 2
};

struct fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<AIChaseAntiTargetClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<AIChaseAntiTargetClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<AIChaseAntiTargetClass,int>& front();
	CAutoPtr<AIChaseAntiTargetClass,int>& front();
	CAutoPtr<AIChaseAntiTargetClass,int>& back();
	CAutoPtr<AIChaseAntiTargetClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AICopCarAIClass {
private:
	CAutoPtr<AIChasePursuerClass,int> m_piPursuer;
	MAreal m_rReciprocalVehicleMass;
	MAreal m_rReciprocalDesiredSpeed;
	bool m_bIsActive;
	uint32 m_uiReachedTargetTimer;
	MAreal m_rClosestDistanceSquaredToTarget;
	ECopStatus m_eCurrentCopStatus;
	AISearchPathFinderStateClass m_theCurrentCopCellMapState;
	uint8 m_uiCopStateArrayIndexHint;
	bool m_bInPortal;
	bool m_bPursuerInPortal;
	uint8 m_ui8CurrentPortalIndex;
	uint32 m_ui32CurrentPortalStateIndex;
	uint32 m_uiAbsTimer;
	MAreal m_rOldSteer;
	uint8 m_uiHardSteerCounter;
	bool m_bBrakeToSkid;
	uint8 m_uiCopIsStuckTimer;
	MAreal m_rTotalThrustWhileStuck;
	MAreal m_rSpeedAtStartOfBeingStuck;
	uint32 m_uiStuckInFrontTimer;
	uint32 m_uiRecoverStuckInFrontTimer;
	uint32 m_uiStuckBehindTimer;
	uint32 m_uiRecoverStuckBehindTimer;
	uint8 m_ui8StuckOnSameWaypointCounter;
	bool reverseOnly;
	bool forwardOnly;
	bool m_bForwardToRam;
	bool m_bReverseToRam;
	bool m_bNewTargetSet;
	AICopControlPacketClass m_CurrentCopControlPacket;
	CAutoPtr<AIChaseTargetClass,int> m_ChaseTargetPtr;
	AICopCarCoordinatorClass *m_theCorrespondingCopCarCoordinatorPtr;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> m_ChaseCarAntiTargetList;
	AISearchRouteFinderClass m_theRouteFinder;
	AISearchMacroPathFinderClass m_theMacroPathFinder;
	AISearchMicroPathFinderClass m_theMicroPathFinder;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> m_theCurrentRoute;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> m_theCurrentMacroWaypointPath;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> m_theCurrentMicroPath;
	AISearchRouteFinderRoadMapClass *m_pAISearchRouteFinderRoadMap;
	AISearchPathFinderCellMapClass *m_pAISearchMacroPathFinderCellMap;
	AISearchPathFinderCellMapClass *m_pAISearchMicroPathFinderCellMap;
	AISearchPathFinderCellMapPortalListClass *m_thePortalListPointer;
	AIVector2FloatClass m_v2PixiePosition;
	AIVector2FloatClass m_v2PixieVelocity;
	MAreal m_rPixieSpeed;
	MAreal m_rCurrentPixieHeading;
	AIVector2FloatClass m_v2PixieHeadingVector;
	MAreal m_rPredominantPixieHeadingDirection;
	MAreal m_ShortPathSpeedLimiter;
	bool m_bPixieLost;
	uint8 m_uiPixieHasLostCopTimer;
	bool m_bPixieIsAtTarget;
	MAreal m_rSlideValue;
	MAreal m_rPrevDeviation;
	MAreal m_rPrevPixieWallBlockageDistance;
	
public:
	AICopCarAIClass& operator=();
	AICopCarAIClass();
	AICopCarAIClass();
	AICopCarAIClass(AICopCarAIClass*, int, void);
	void Initialise(CAutoPtr<AIChasePursuerClass,int> piPursuer, AISearchRouteFinderRoadMapClass &theAISearchRouteFinderRoadMapIn, AISearchPathFinderCellMapClass &theAISearchMacroPathFinderCellMapIn, AISearchPathFinderCellMapClass &theAISearchMicroPathFinderCellMapIn, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> &RouteFinderMem, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &PathFinderMem);
	void Step();
	void StartCop();
	void StopCop();
	CAutoPtr<AIChasePursuerClass,int> GetChasePursuerPtr();
	void SetChaseTargetPtr(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr);
	CAutoPtr<AIChaseTargetClass,int> GetChaseTargetPtr();
	bool AddAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inAntiTargetPtr);
	void RemoveAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inAntiTargetPtr);
	uint8 GetNumAntiTargets();
	CAutoPtr<AIChaseAntiTargetClass,int> GetAntiTargetPtr(uint8 inAntiTargetIndex);
	void SetCorrespondingCopCarCoordinatorPtr();
	AICopCarCoordinatorClass* GetCorrespondingCopCarCoordinatorPtr();
	void CopControl(bool bSafeToDevirt, bool bUpdateMacro, bool bUpdateMicro, bool bUpdateDrive);
	ECopStatus GetStatus();
	void SetCopTargetPacket(AICopControlPacketClass &inCopControlPacket);
	MAv3 GetPosition();
	MAreal GetSpeed();
	MAreal GetHeading();
	void Reset();
	void ResetPathFinding();
	void ResetRouteFinding();
	void CreateJourneyFromCurrentRoute(Class &destinationJourney);
	Class* GetRouteCurrentRoad();
private:
	void ResetPixieToPursuer();
	void UpdatePixie(AIVector2FloatClass &v2CopPosition, MAreal rCopSpeed, MAreal rCopHeading, AIVector3FloatClass &v3TargetPosition, MAreal rTargetHeading, MAreal rTargetSpeed, MAreal rCopToTargetDistanceSquared, MAreal rPursuerToTargetInOneSecondDistanceSquared);
	MAreal UpdateVehicleManipulationPacket(AIVector3FloatClass &v3PursuerPosition, MAreal rPursuerHeading, MAreal rPursuerSpeed, MAreal rPursuerVelocityHeading, MAreal rPursuerToTargetDistanceSquared, MAreal rPursuerHeadingRelativeHeadingToTarget, MAreal rPursuerToTargetInOneSecondDistanceSquared);
	bool UpdatePursuerCellMapState(AIVector3FloatClass &v3CopsNewPosition, MAreal rCopsNewHeading);
	void ApplyHandOfGod(MAreal deviationRatio);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<AIChaseAntiTargetClass,int>& operator*();
	CAutoPtr<AIChaseAntiTargetClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<AIChaseAntiTargetClass,int>& operator*();
	CAutoPtr<AIChaseAntiTargetClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern uint32 HARDSTEERCOUNTERLIMIT;
extern MAreal CAR_SLIDEVALUEMULTIPLIER;
extern MAreal CAR_PIXIECHASEDISTANCEMULTIPLIER;
extern MAreal CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
extern MAreal CAR_PIXIESTOPANDWAITDISTANCEMULTIPLIERFORWARD;
extern MAreal CAR_PIXIESTOPANDWAITDISTANCEMULTIPLIERBACKWARD;
extern MAreal PIXIEDASHAHEADROUNDCORNERFRACTIONOFPI;
extern MAreal ENDOFPATHHEADINGDEVIATIONBRAKETOSKIDFRACTIONOFPI;
extern MAreal HEADINGTOPIXIEHEADINGDEVIATIONBRAKETOSKIDFRACTIONOFPI;
extern MAreal PIXIESLIDEMAGNITUDETODISABLEBRAKINGMULTIPLIER;
extern MAreal HEADINGTOPIXIETODISABLEBRAKINGFRACTIONFPI;
extern MAreal COPDESIREDSPEEDMULTIPLIER;
extern MAreal HEADINGSTEPSIZE;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CFactory<AICopCarAIClass,EFactoryType_Behaviour_CopCarAI,ECageType_CopCarAI> factoryCopCarAI;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AICopCarAIClass::~AICopCarAIClass(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void AISearchMicroPathFinderClass::~AISearchMicroPathFinderClass(int __in_chrg);
fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val);
creator_function_return_type hamster::CCagedObjectCreator<AICopCarAIClass, AICopCarAIClass, 13>::Create();
void fuz::fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIChaseAntiTargetClass,int> &val);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAI_AICopCarAI.cpp8yaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAI_AICOPCARAI_H
