// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIAN_H
#define PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIAN_H

enum EndOfPavementEnum {
	EndOfPavementNone = 0,
	EndOfPavementFound = 1,
	EndOfPavementFound_BothDirections = 2,
	EndOfPavementTurnToSame = 3,
	EndOfPavementTurnToNext = 4,
	EndOfPavementTurnToNext_Crossing = 5,
	EndOfPavementWaitExtremity = 6,
	EndOfPavementExtremityFound = 7,
	EndOfPavementNumberOf = 8
};

struct CAutoPtr<const PavementPiece,int> {
	PavementPiece *m_pPointer;
	
	CAutoPtr<const PavementPiece,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const PavementPiece,int>& operator=();
	PavementPiece* operator->();
	PavementPiece* operator PavementPiece *();
	bool operator<();
};

enum ePedestrianPersonality {
	ePEDESTRIAN_PERSONALITY_UNINITIALISED = 0,
	ePEDESTRIAN_PERSONALITY_NONE = 1,
	ePEDESTRIAN_PERSONALITY_AGRESSIVE = 2,
	ePEDESTRIAN_PERSONALITY_COPPA = 4,
	ePEDESTRIAN_PERSONALITY_NUMBER_OF = 4
};

enum ePedestrianAction {
	ePEDESTRIAN_ACTION_NONE = 0,
	ePEDESTRIAN_ACTION_IDLE = 1,
	ePEDESTRIAN_ACTION_WALK = 2,
	ePEDESTRIAN_ACTION_RUN = 3,
	ePEDESTRIAN_ACTION_FLEE = 4,
	ePEDESTRIAN_ACTION_COWER = 5,
	ePEDESTRIAN_ACTION_TURN_AWAY_FROM_MALARKY = 6,
	ePEDESTRIAN_ACTION_TURN_180 = 7,
	ePEDESTRIAN_ACTION_SWAP_DIRECTION_WITH = 8,
	ePEDESTRIAN_ACTION_SWAP_PAVEMENT_SIDE = 9,
	ePEDESTRIAN_ACTION_SWAP_SIDE_OF_ROAD_BLOCKED = 10,
	ePEDESTRIAN_ACTION_SWAP_SIDE_OF_ROAD_ESCAPE_TARGET = 11,
	ePEDESTRIAN_ACTION_GOTO_NEAREST_ROAD_POINT = 12,
	ePEDESTRIAN_ACTION_GOTO_NEAREST_ROAD_POINT_LEFT_CAR = 13,
	ePEDESTRIAN_ACTION_WATCH_GREEN_MAN = 14,
	ePEDESTRIAN_ACTION_DRAW_GUN = 15,
	ePEDESTRIAN_ACTION_SHOOT_GUN = 16,
	ePEDESTRIAN_ACTION_TURN_TO_FACE = 17,
	ePEDESTRIAN_ACTION_TURN_TO_FACE_MALARKEY = 18,
	ePEDESTRIAN_ACTION_MELEE_ATTACK = 19,
	ePEDESTRIAN_ACTION_CHAT = 20,
	ePEDESTRIAN_ACTION_GET_OUT_OF_WAY = 21,
	ePEDESTRIAN_ACTION_LOOK_AT = 22,
	ePEDESTRIAN_ACTION_ESCAPE_BIDI_BLOCK_1 = 23,
	ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST = 24
};

enum PedestrianWalkLOD {
	WalkLOD_Undefined = 0,
	WalkLOD_AI = 1,
	WalkLOD_Full = 2,
	WalkLOD_High = 3,
	WalkLOD_Low = 4,
	WalkLOD_NumberOf = 5
};

struct fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static PedestrianAction& get_node_value(/* parameters unknown */);
	static PedestrianAction& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	PedestrianAction& front();
	PedestrianAction& front();
	PedestrianAction& back();
	PedestrianAction& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CAutoPtr<const AI::TrafficLight::Class,int> {
	Class *m_pPointer;
	
	CAutoPtr<const AI::TrafficLight::Class,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const AI::TrafficLight::Class,int>& operator=();
	Class* operator->();
	Class* operator AI::TrafficLight::Class *();
	bool operator<();
};

struct PedestrianClass : ResidentAreaDependantInterface {
	CWeapon m_Weapon;
private:
	PedestrianRouteClass m_CPedestrianRoute;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> m_sPedestrianAction;
	CAutoPtr<CCharacter,int> m_pCCharacter;
	MAreal m_rHeading;
	MAreal m_rLaneParameter;
	MAreal m_rTrackOffset;
	MAreal m_rActionExitTime;
	EndOfPavementEnum m_eEndOfPavement;
	Enum m_eWalkRate;
	ePedestrianAction m_eCurrentAction;
public:
	ePedestrianPersonality m_ePersonality;
	PedestrianWalkLOD m_eWalkLOD;
private:
	uint16 m_ui16StateOfMind;
	bool m_bIsDead;
	bool m_bActionCrouch;
public:
	bool shootIfWeaponDrawn;
	bool weaponDrawn;
	uint8 m_childOf;
	uint8 m_ui8CollisionCounter;
	MAreal m_rGossipTime;
	MAreal m_rHeadingChange;
	MAreal m_rHeightChange;
	MAv4 m_v4PreviousCollisionNormal;
	bool m_bPreviousCollision;
	bool m_bPreviousMatchesTerrain;
	uint8 m_ui8CarScareCount;
	CAutoPtr<const AI::TrafficLight::Class,int> m_pRoadCrossingTrafficLight;
	
	PedestrianClass& operator=();
	PedestrianClass();
	/* vtable[1] */ virtual PedestrianClass(PedestrianClass*, int, void);
	PedestrianClass();
	void initialise(CAutoPtr<CCharacter,int> pInCharacter, CAutoPtr<const PavementPiece,int> pPavementSegment, Class *pInAIRoadPavemetLane, MAreal rInLaneParameter, bool bInDirectionWith, MAreal rInTrackOffset, uint8 childOf, ePedestrianPersonality ePersonality, ePedestrianAction eAction);
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
	void Gate(Enum run, EActionLifetime eLifetime);
	void Crouch(bool crouch, EActionLifetime eLifetime);
	void TurnToFromMalarky(EActionLifetime eLifetime, bool bTurnTo);
	void TurnToFromPosition(MAv4 v4CurrentPosition, MAv4 v4MalarkyPosition, EActionLifetime eLifetime, bool bTurnTo);
	void GotoNearestPointOfNearestRoad(EActionLifetime eLifetime);
	void SwapSideOfRoad(EActionLifetime eLifetime, bool bRunFromTarget);
	void ShootAtMalarkyCharacter(EActionLifetime eLifetime);
	void GetWeaponOut(EActionLifetime eLifetime);
	void StopForAChat(EActionLifetime eLifetime);
	void TurnToFaceNearest(EActionLifetime eLifetime);
	void TurnToFaceMalarkey(EActionLifetime eLifetime);
	void MeleeAttack(EActionLifetime eLifetime);
	void Turn180(EActionLifetime eLifetime);
	void SwapPavementSide(EActionLifetime eLifetime);
	void SwapDirectionWith(EActionLifetime eLifetime);
	void RecoverPavementBiDiBlock(EActionLifetime eLifetime);
	void GetOutOfWay(EActionLifetime eLifetime);
	void LookAt(EActionLifetime eLifetime);
	CAutoPtr<const AI::TrafficLight::Class,int> GetCurrentRoadCrossingTrafficlightPointer();
	void step();
	void ReviewStatus();
	void GoLifeActionEvent(EActionLifetime eLifetime);
	ePedestrianAction ActionReaction(ePedestrianReaction eReaction, uint16 ui16AlternativeStateOfMind);
	void release();
	void SetCurrentJourneySegmentParameter(MAreal rParamater);
	MAreal GetCurrentJourneySegmentParameter();
	void progressToNextRouteSegment();
	void DealWithLocalMovingObject(CAutoPtr<const IMovingObject,int> pMovingObject);
	void DealWithScaryVehicle(CAutoPtr<const IVehicle,int> piVehicle);
	MAv4 GetTargetablePosition();
	MAreal GetHealth();
	float GetScale();
	bool IsAggressiveToPlayer();
	void NotifyTargeted(CAutoPtr<const CCharacter,int> pCCharacter);
	CAutoPtr<CCharacter,int> GetCCharacter();
	MAv4 GetPosition();
	void SetPosition(MAv4 v4Position);
	MAreal GetHeading();
	void SetHeading(MAreal rHeading);
	MAreal GetLaneParameter();
	MAreal GetTrackOffset();
	void SetTrackOffset(MAreal rOffset);
	EndOfPavementEnum GetEndOfPavement();
	void SetEndOfPavement(EndOfPavementEnum eEnd);
	MAreal GetDefaultWalkSpeed();
	MAreal GetWalkSpeed();
	void SetWalkRate(Enum eWalkRate);
	Enum GetWalkRate();
	bool GetIsDead();
	void SetIsDead(bool bDead);
	uint16 GetStateOfMind();
	void SetStateOfMind(uint16 ui16State);
	bool GetActionCrouch();
	PedestrianRouteClass& GetPedestrianRoute();
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy>& GetPedestrianAction();
	ePedestrianAction GetCurrentAction();
	void SetCurrentAction(ePedestrianAction eAction);
	ePedestrianPersonality GetPersonality();
	bool IsAgressive();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	PedestrianAction& operator*();
	PedestrianAction* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	PedestrianAction& operator*();
	PedestrianAction* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type PedestrianClass virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<PedestrianClass,EFactoryType_AIPedestrian,ECageType_AIPedestrianCage> PedestrianFactory;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void PedestrianClass::~PedestrianClass(int __in_chrg);
void fuz::fixed_list<PedestrianAction, 8, ri::fuz_container_failure_policy>::push_front(PedestrianAction &val);
void fuz::fixed_list<PedestrianAction, 8, ri::fuz_container_failure_policy>::push_back(PedestrianAction &val);
creator_function_return_type hamster::CCagedObjectCreator<PedestrianClass, PedestrianClass, 10>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrian.cpppPaaaa();

#endif // PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIAN_H
