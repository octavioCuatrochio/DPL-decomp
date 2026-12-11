// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIANMANAGER_H
#define PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIANMANAGER_H

typedef short int int16_t;
typedef int16_t int16;

enum PavementPieceTypeEnum {
	PavementPieceTypeArc = 0,
	PavementPieceTypeStraight = 1,
	PavementPieceTypeNumberOf = 2
};

struct PavementPiece {
private:
	PavementPieceTypeEnum ePavementPieceType;
public:
	__vtbl_ptr_type *$vf28242;
	
	PavementPiece& operator=();
	PavementPiece();
	PavementPiece();
	/* vtable[1] */ virtual MAreal closestParameter();
	/* vtable[2] */ virtual MAv4 tangentDirectionUnit();
	/* vtable[3] */ virtual MAv4 normalDirectionUnit();
	/* vtable[4] */ virtual MAv4 position();
	/* vtable[5] */ virtual MAv4 position();
	/* vtable[6] */ virtual MAreal length();
	/* vtable[7] */ virtual MAreal reciprocalLength();
	PavementPieceTypeEnum GetPavementPieceType();
};

struct CAutoPtr<PedestrianClass,int> {
	PedestrianClass *m_pPointer;
	
	CAutoPtr<PedestrianClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<PedestrianClass,int>& operator=();
	PedestrianClass* operator->();
	PedestrianClass* operator PedestrianClass *();
	bool operator<();
};

struct CAutoPtr<IPlayer,int> {
	IPlayer *m_pPointer;
	
	CAutoPtr<IPlayer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IPlayer,int>& operator=();
	IPlayer* operator->();
	IPlayer* operator IPlayer *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<PedestrianClass,int>& at();
	CAutoPtr<PedestrianClass,int>& at();
	CAutoPtr<PedestrianClass,int>& operator[]();
	CAutoPtr<PedestrianClass,int>& operator[]();
	CAutoPtr<PedestrianClass,int>* begin();
	CAutoPtr<PedestrianClass,int>* begin();
	CAutoPtr<PedestrianClass,int>* end();
	CAutoPtr<PedestrianClass,int>* end();
	reverse_iterator<hamster::CAutoPtr<PedestrianClass,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<PedestrianClass,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<PedestrianClass,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<PedestrianClass,int> *> rend();
	CAutoPtr<PedestrianClass,int>& front();
	CAutoPtr<PedestrianClass,int>& front();
	CAutoPtr<PedestrianClass,int>& back();
	CAutoPtr<PedestrianClass,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<PedestrianClass,int>* erase();
	CAutoPtr<PedestrianClass,int>* erase();
	void clear();
	CAutoPtr<PedestrianClass,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<PedestrianClass,int>* typed_array();
	CAutoPtr<PedestrianClass,int>* typed_array();
	CAutoPtr<PedestrianClass,int>* indexed_pointer();
	CAutoPtr<PedestrianClass,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

enum RouteGrowType {
	RouteGrowType_None = 0,
	RouteGrowType_ExistingSection = 1,
	RouteGrowType_NewSection = 2,
	RouteGrowType_NewSection_Crossing = 3,
	RouteGrowType_Lost = 4
};

struct SAttractorParkedPed {
	Base m_base;
	Direction m_direction;
	
	SAttractorParkedPed& operator=();
	SAttractorParkedPed();
	SAttractorParkedPed();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	MAv4 GetDirection();
};

struct fixed_vector<MAv4,16,ri::fuz_container_failure_policy> {
private:
	a16 m_array[16];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<MAv4,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	MAv4& at();
	MAv4& at();
	MAv4& operator[]();
	MAv4& operator[]();
	MAv4* begin();
	MAv4* begin();
	MAv4* end();
	MAv4* end();
	reverse_iterator<MAv4 *> rbegin();
	reverse_iterator<const MAv4 *> rbegin();
	reverse_iterator<MAv4 *> rend();
	reverse_iterator<const MAv4 *> rend();
	MAv4& front();
	MAv4& front();
	MAv4& back();
	MAv4& back();
	void push_back();
	void pop_back();
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy>& operator=();
	void assign();
	MAv4* erase();
	MAv4* erase();
	void clear();
	MAv4* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	MAv4* typed_array();
	MAv4* typed_array();
	MAv4* indexed_pointer();
	MAv4* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct AIPedestrianManager : ResidentAreaDependantEventInterface, ResidentAreaChangedEventInterface {
private:
	HamsterRandomClass m_randomNumberGenerator;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> m_tPedestrian;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> m_tShotRegister;
	CAutoPtr<PedestrianClass,int> m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[32];
	CAutoPtr<PedestrianClass,int> m_pPedestriansPlayingAudioArray[3];
	CAutoPtr<CCharacter,int> m_pCCharacterLODPedestrians[32];
	CAutoPtr<PedestrianClass,int> pPreviousTargetedPedestrian;
	MAv4 m_InitialPosition;
	MAv4 m_PositionChangeDirectionUnit;
	MAv4 m_v4Target;
	float m_rRealArraySizeMAX_PEDESTRIANS[32];
	float m_rSequentialAudioTime[3];
	MAreal m_rParrallelAudioTime;
	MAreal m_InitialHeading;
	MAreal m_HeadingChangePerGameStep;
	MAreal m_rGroundHeight;
	bool m_bPathMatchesTerrain;
	MAreal m_rNoPingRadius;
	int32 m_pingInCounter;
	bool m_Crouch;
	bool m_bDoneDisc;
	bool m_bAllowPlayingAudio;
	uint8 m_ui8PingInAtStart;
	uint8 m_ui8DesiredPedestrianNumber;
	uint8 m_ui8InternalStepdownTimer;
	bool m_bStepCountFrequencyBy2;
	bool m_bStepCountFrequencyBy4;
	bool m_bStepCountFrequencyBy8;
	uint8 ui8InCarOnFoot;
	SAttractorParkedPed *AIPedestrianManagerAttractorPtrArray[16];
	int32 m_tannerOptionIndex;
	bool m_tannerOnlyOverrideOn;
	bool m_bAgressivePedestriansAllowed;
	bool m_bGangWarefareEnabled;
	bool m_bPopulateStreets;
	
public:
	AIPedestrianManager& operator=();
	AIPedestrianManager();
	AIPedestrianManager();
	/* vtable[1] */ virtual AIPedestrianManager(AIPedestrianManager*, int, void);
	void initialise();
	void step();
	bool hasSparePedestrianSlot();
	bool registerCharacter(CAutoPtr<CCharacter,int> pCCharacter);
	bool unregisterCharacter(CAutoPtr<CCharacter,int> &pInCharacter);
	bool deleteLeastSignificantPedestrian();
	bool requestDeletion(CAutoPtr<PedestrianClass,int> &pPedestrian);
	RouteGrowType GetSuccessorPavement(CAutoPtr<PedestrianClass,int> inPedestrian, Class *&OUTpNextPavementLane, bool &OUTbDirectionWith, Class *pCheckPavementLane, AIDirectionEnum eDirectionWith);
	void SetupTurnFulcrum(CAutoPtr<PedestrianClass,int> inPedestrian, Class *&pPavementLane, bool &bDirectionWith);
	unsigned int GetNumberOfManagedPedestrians();
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy>& GetManagedPedestriansPtr();
	void RegisterBeingShot(ICharacter *hitPedestrian, CAutoPtr<ICharacter,int> perpetrator);
	void RegisterBeingMeleed(ICharacter *hitPedestrian, CAutoPtr<ICharacter,int> perpetrator);
	void RegisterHitByCar(ICharacter *hitPedestrian, MAv4 *relative_position, CAutoPtr<IVehicle,int> piVehicle);
	void RegisterShotFired(MAv4 fromPosition);
	void RegisterExplosion(MAv4 position);
	void SetPedestrianDensity(MAreal rDensity);
	void RemoveAllPedestrians();
	void AllowAgressivePedestrians(bool bAllowed);
	bool GetAgressivePedestriansAllowed();
	void EnableGangWarefare(bool bEnable);
	bool GangWarefareEnabled();
	void SetPedestriansPlayAudio(bool bON);
	uint8 GetXNearestPedestrians(MAv4 v4Position, CAutoPtr<PedestrianClass,int> *RETURNListPointer, uint8 MaximumReturnNumber, MAreal rRadiusSquared);
	bool CheckForAnyPedestrians(MAv4 v4Position, MAreal rRadiusSquared, CAutoPtr<PedestrianClass,int> excludePedestrian, MAv4 &v4VectorToNearest, bool justCheck, bool includePlayer);
	CAutoPtr<PedestrianClass,int> GetPedestrianFromCCharacter(CAutoPtr<const CCharacter,int> pCCharacter);
	/* vtable[2] */ virtual void residentAreaChangedEvent();
	/* vtable[2] */ virtual void residentAreaDependantEventLeftResidentArea(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr);
	/* vtable[3] */ virtual void residentAreaDependantEventEnteredResidentArea();
	bool MaximisePedestrianPopulation(MAreal rRadiusToUse);
	void PlayCharacterSound(CAutoPtr<PedestrianClass,int> pPedestrian, uint category);
private:
	MAreal GroundHeightCheck(MAv4 v4CheckPosition);
public:
	bool GetRandomBool();
	uint32 GetRandomUInt32();
	MAreal GetRandomMAreal();
	void PedestrianManagerCharacterTypeSignificance(fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy> &cTypeScoreMap);
	MAreal PedestrianSignificanceScore(MAv4 mav4CameraPosition, MAv4 mav4CameraFacingVector, MAv4 v4CharacterPosition, MAv4 v4CameraToCharacterVector, MAreal rCameraToCharacterDistanceSquared, bool bInCar);
	MAreal PedestrianSignificanceScore();
private:
	void ShareStateOfMind();
	void updatePedestrianLOD(CAutoPtr<IPlayer,int> piPlayer);
	void updateVehicleScare(CAutoPtr<IPlayer,int> piPlayer);
	void updateTargeted(CAutoPtr<IPlayer,int> piPlayer);
	void updatePavementBlockages(CAutoPtr<IPlayer,int> piPlayer);
	void CheckCharacterSeeWeapon(CAutoPtr<IPlayer,int> piPlayer, CAutoPtr<PedestrianClass,int> pPedestrian);
	void CheckCharacterHeardWeapon(CAutoPtr<PedestrianClass,int> pPedestrian);
	CAutoPtr<PedestrianClass,int> createPedestrian(CAutoPtr<CCharacter,int> pInCharacter, CAutoPtr<const PavementPiece,int> pPavementSegment, Class *pInAIRoadPavemetLane, MAreal rInLaneParameter, bool bInDirectionWith, MAreal rInTrackOffset, uint8 childOf);
	bool Avoidance(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 v4CheckPosition, MAv4 v4CheckVelocity, MAreal &rInOutTotalObstruction, MAreal &rInOutStearValue, bool bJustPlayerCharacter);
	void AvoidanceReaction(MAv4 v4CheckVelocity, MAv4 v4VectorToAPed, MAv4 v4APedVelocity, MAreal rTrackOffset, MAreal &rRightObstructionTotal, MAreal &rLeftObstructionTotal, bool &bTakeAvoidingAction, MAreal rCollisionRadius);
	bool Collision(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 v4CheckVelocity, MAv4 v4CheckPosition, MAv4 &v4OutAnyCollision, bool bJustPlayerCharacter, bool bStaticCollision);
	void CollisionReaction(MAv4 v4CheckVelocity, MAv4 v4VectorToAPed, MAv4 &v4OutAnyCollision, bool &bTakeAvoidingAction, bool bStaticCollision, MAreal rPedestrianCollisionRadius);
	bool Corridor(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 &v4InOutFinalPosition);
	void WalkSection(CAutoPtr<PedestrianClass,int> inPedestrian);
	void DoStaticCollision(CAutoPtr<PedestrianClass,int> inPedestrian);
	bool StaticCollision(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 &v4StaticCollision, uint16 &ui16MindStateChanges, bool bPlayerOnly);
	bool ActiveCollision(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 &v4CurrentPosition, MAv4 &v4IdealNextUpdateVelocity, MAv4 &v4IdealNextUpdatePosition, MAreal &rAntiCollideHeading, MAreal rUpdateStepWalkDistance);
	bool PingInPedestrians(MAreal rRadiusToUse);
	bool GetPath(Class *&returnAIRoadPavemetLanePtr, MAreal &laneParameter);
	bool AnyNeighbours(MAv4 &checkPosition, MAreal radius);
	CAutoPtr<PedestrianClass,int> PromoteCharacterToPedestrian(CAutoPtr<CCharacter,int> pInCharacter);
	bool CheckStateChange(CAutoPtr<CCharacter,int> pCCharacter, uint index);
	CAutoPtr<PedestrianClass,int> GetLeastSignificantPedestrian(bool bConsiderAll, MAreal &rReturnScore);
	bool IsNULLPointer();
public:
	void draw(CAutoPtr<IViewport_Draw,int> viewport_DrawPtr, IDebugFontManager &debugFontManager);
	void pingInPedestrianAttractor(MAv4 v4Location);
	void AdjustPingTime(int16 ui16Count, int16 ui16MaxValue);
	void GetIdealPingDistance(bool &RETURNbUsingCameraDistance, MAreal &RETURNrMAXCameraDistanceORPingRadiusSquared);
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

extern MAreal PEDESTRIAN_MAXIMUM_HEADING_CHANGE_PER_UPDATE;
extern MAreal SLOW_DOWN_TOLLERANCE;
extern MAreal PEDESTRIAN_BUMPED_VELOCITY;
extern MAreal rOBSTACLE_STEER_MULTIPLIER;
extern MAreal rOBSTACLE_SLOW_MULTIPLIER;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type attractor::ArrayInserter<SAttractorParkedPed> virtual table[4];
extern __vtbl_ptr_type AIPedestrianManager::ResidentAreaChangedEventInterface virtual table[4];
extern __vtbl_ptr_type AIPedestrianManager virtual table[5];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<AIPedestrianManager,ESingletonType_AIPedestrianManager,ECageType_End> singleton_AIPedestrianManager;
extern CFactory<ChamferArc,EFactoryType_CurveSegment,ECageType_CurveSegment> PedestrianPavementCurveSegmentFactory;
extern CFactory<StraightSection,EFactoryType_StraightSegment,ECageType_StraightSegment> PedestrianPavementStraightSegmentFactory;
extern CFactory<GenericPavementWrapper,EFactoryType_GenericPavement,ECageType_GenericPavement> PedestrianPavementGenericPavementWrapperFactory;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AIPedestrianManager::~AIPedestrianManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void hamster::SHamsterDelete::operator()<PersonalityClass>(PersonalityClass *pPointer);
CAutoPtr<PedestrianClass,int>* hamster::CAutoPtr<PedestrianClass, int> * find<hamster::CAutoPtr<PedestrianClass, int> *, hamster::CAutoPtr<PedestrianClass, int> >(CAutoPtr<PedestrianClass,int> *__first, CAutoPtr<PedestrianClass,int> *__last, CAutoPtr<PedestrianClass,int> &__val);
ChamferArc* ChamferArc * hamster::CreateCageSlotObject<ChamferArc>(ECageType eCage);
creator_function_return_type hamster::CCagedObjectCreator<StraightSection, StraightSection, 8>::Create();
void attractor::ArrayInserter<SAttractorParkedPed>::~ArrayInserter(int __in_chrg);
MAreal& fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::operator[](ECharacterType &key);
float SCREEN_X_COORD_(float x);
float SCREEN_Y_COORD_(float y);
void void hamster::SHamsterDelete::operator()<PedestrianClass>(PedestrianClass *pPointer);
void void hamster::DeleteSingletonObjectVar<PersonalityClass>(ESingletonType eSingletonType);
void void hamster::SHamsterDelete::operator()<PavementPiece>(PavementPiece *pPointer);
CAutoPtr<PedestrianClass,int>* hamster::CAutoPtr<PedestrianClass, int> * remove<hamster::CAutoPtr<PedestrianClass, int> *, hamster::CAutoPtr<PedestrianClass, int> >(CAutoPtr<PedestrianClass,int> *__first, CAutoPtr<PedestrianClass,int> *__last, CAutoPtr<PedestrianClass,int> &__value);
void void hamster::SHamsterDelete::operator()<ChamferArc>(ChamferArc *pPointer);
void void hamster::SHamsterDelete::operator()<StraightSection>(StraightSection *pPointer);
void void hamster::SHamsterDelete::operator()<GenericPavementWrapper>(GenericPavementWrapper *pPointer);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<AIPedestrianManager, AIPedestrianManager>::Create();
creator_function_return_type hamster::CCagedObjectCreator<ChamferArc, ChamferArc, 7>::Create();
creator_function_return_type hamster::CCagedObjectCreator<GenericPavementWrapper, GenericPavementWrapper, 9>::Create();
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::equal_range(ECharacterType &key);
void _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianManager.cppzHaaaa();

#endif // PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIANMANAGER_H
