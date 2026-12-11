// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_TARGETMANAGER_H
#define PROJECTS_DRIVER4_LIFE_TARGETMANAGER_H

enum EMapItem {
	EMapItem_Uninitialised = 0,
	EMapItem_Camera = 1,
	EMapItem_Player = 2,
	EMapItem_Vehicle = 3,
	EMapItem_Character = 4,
	EMapItem_CopCar = 5,
	EMapItem_GoonCar = 6,
	EMapItem_Target = 7,
	EMapItem_PlotMission = 8,
	EMapItem_MiniMission = 9,
	EMapItem_SafeHouse = 10,
	EMapItem_VEditGarage = 11,
	EMapItem_Network_Portal = 12,
	EMapItem_Network_Player = 13,
	EMapItem_Positional_Marker = 14,
	EMapItem_COUNT = 15
};

union UMapSubItem {
	SMapCopOrGoon cop_goon;
	SMapTarget target;
	SMapMission mission;
	SMapVehicle vehicle;
	SMapCharacter character;
	SMapNetPlayer network;
	SMapPosMarker posmarker;
};

struct SMapItem {
	MAv4 position;
	float orientation;
	EMapItem type;
	UTF16 *utfDescription;
	UMapSubItem subItem;
};

struct CAutoPtr<IOverheadMap,int> {
	COverheadMap *m_pPointer;
	
	CAutoPtr<IOverheadMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IOverheadMap,int>& operator=();
	COverheadMap* operator->();
	COverheadMap* operator COverheadMap *();
	bool operator<();
};

typedef fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> TTargetableCharacters;
typedef fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> TTargetableVehicles;
typedef fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> TTargetableProps;
typedef fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> TTargetableHelicopters;

struct SObjectiveIcon {
	MAv4 m_colour;
	LocalisedString *m_localisedString;
	CAutoPtr<ILifeActor,int> m_pTarget;
	PI_HANDLE m_modelHandle;
	int m_activity;
	int m_displayType;
	int m_visibility;
	int m_material;
	bool m_minimapDisplayArrow;
	bool m_displayAsCop;
	bool m_bRotate;
	bool m_bParticleEffect;
	PARTICLE_EFFECT_HANDLE m_ParticleEffectHandle;
	Type m_ParticleEffectType;
	bool m_bUseColour;
	MAreal m_rotation;
	MAreal m_heightOffset;
};

struct CAutoPtr<CLifeInstance_Character,int> {
	CLifeInstance_Character *m_pPointer;
	
	CAutoPtr<CLifeInstance_Character,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeInstance_Character,int>& operator=();
	CLifeInstance_Character* operator->();
	CLifeInstance_Character* operator CLifeInstance_Character *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CLifeInstance_Character,int>& at();
	CAutoPtr<CLifeInstance_Character,int>& at();
	CAutoPtr<CLifeInstance_Character,int>& operator[]();
	CAutoPtr<CLifeInstance_Character,int>& operator[]();
	CAutoPtr<CLifeInstance_Character,int>* begin();
	CAutoPtr<CLifeInstance_Character,int>* begin();
	CAutoPtr<CLifeInstance_Character,int>* end();
	CAutoPtr<CLifeInstance_Character,int>* end();
	reverse_iterator<hamster::CAutoPtr<CLifeInstance_Character,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CLifeInstance_Character,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CLifeInstance_Character,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CLifeInstance_Character,int> *> rend();
	CAutoPtr<CLifeInstance_Character,int>& front();
	CAutoPtr<CLifeInstance_Character,int>& front();
	CAutoPtr<CLifeInstance_Character,int>& back();
	CAutoPtr<CLifeInstance_Character,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CLifeInstance_Character,int>* erase();
	CAutoPtr<CLifeInstance_Character,int>* erase();
	void clear();
	CAutoPtr<CLifeInstance_Character,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CLifeInstance_Character,int>* typed_array();
	CAutoPtr<CLifeInstance_Character,int>* typed_array();
	CAutoPtr<CLifeInstance_Character,int>* indexed_pointer();
	CAutoPtr<CLifeInstance_Character,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CLifeInstance_Vehicle,int>& at();
	CAutoPtr<CLifeInstance_Vehicle,int>& at();
	CAutoPtr<CLifeInstance_Vehicle,int>& operator[]();
	CAutoPtr<CLifeInstance_Vehicle,int>& operator[]();
	CAutoPtr<CLifeInstance_Vehicle,int>* begin();
	CAutoPtr<CLifeInstance_Vehicle,int>* begin();
	CAutoPtr<CLifeInstance_Vehicle,int>* end();
	CAutoPtr<CLifeInstance_Vehicle,int>* end();
	reverse_iterator<hamster::CAutoPtr<CLifeInstance_Vehicle,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CLifeInstance_Vehicle,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CLifeInstance_Vehicle,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CLifeInstance_Vehicle,int> *> rend();
	CAutoPtr<CLifeInstance_Vehicle,int>& front();
	CAutoPtr<CLifeInstance_Vehicle,int>& front();
	CAutoPtr<CLifeInstance_Vehicle,int>& back();
	CAutoPtr<CLifeInstance_Vehicle,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CLifeInstance_Vehicle,int>* erase();
	CAutoPtr<CLifeInstance_Vehicle,int>* erase();
	void clear();
	CAutoPtr<CLifeInstance_Vehicle,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CLifeInstance_Vehicle,int>* typed_array();
	CAutoPtr<CLifeInstance_Vehicle,int>* typed_array();
	CAutoPtr<CLifeInstance_Vehicle,int>* indexed_pointer();
	CAutoPtr<CLifeInstance_Vehicle,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<ILifeActor_Prop,int> {
	ILifeActor_Prop *m_pPointer;
	
	CAutoPtr<ILifeActor_Prop,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeActor_Prop,int>& operator=();
	ILifeActor_Prop* operator->();
	ILifeActor_Prop* operator ILifeActor_Prop *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ILifeActor_Prop,int>& at();
	CAutoPtr<ILifeActor_Prop,int>& at();
	CAutoPtr<ILifeActor_Prop,int>& operator[]();
	CAutoPtr<ILifeActor_Prop,int>& operator[]();
	CAutoPtr<ILifeActor_Prop,int>* begin();
	CAutoPtr<ILifeActor_Prop,int>* begin();
	CAutoPtr<ILifeActor_Prop,int>* end();
	CAutoPtr<ILifeActor_Prop,int>* end();
	reverse_iterator<hamster::CAutoPtr<ILifeActor_Prop,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor_Prop,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ILifeActor_Prop,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ILifeActor_Prop,int> *> rend();
	CAutoPtr<ILifeActor_Prop,int>& front();
	CAutoPtr<ILifeActor_Prop,int>& front();
	CAutoPtr<ILifeActor_Prop,int>& back();
	CAutoPtr<ILifeActor_Prop,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ILifeActor_Prop,int>* erase();
	CAutoPtr<ILifeActor_Prop,int>* erase();
	void clear();
	CAutoPtr<ILifeActor_Prop,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ILifeActor_Prop,int>* typed_array();
	CAutoPtr<ILifeActor_Prop,int>* typed_array();
	CAutoPtr<ILifeActor_Prop,int>* indexed_pointer();
	CAutoPtr<ILifeActor_Prop,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<CLifeActor_Helicopter,int> {
	CLifeActor_Helicopter *m_pPointer;
	
	CAutoPtr<CLifeActor_Helicopter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_Helicopter,int>& operator=();
	CLifeActor_Helicopter* operator->();
	CLifeActor_Helicopter* operator CLifeActor_Helicopter *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CLifeActor_Helicopter,int>& at();
	CAutoPtr<CLifeActor_Helicopter,int>& at();
	CAutoPtr<CLifeActor_Helicopter,int>& operator[]();
	CAutoPtr<CLifeActor_Helicopter,int>& operator[]();
	CAutoPtr<CLifeActor_Helicopter,int>* begin();
	CAutoPtr<CLifeActor_Helicopter,int>* begin();
	CAutoPtr<CLifeActor_Helicopter,int>* end();
	CAutoPtr<CLifeActor_Helicopter,int>* end();
	reverse_iterator<hamster::CAutoPtr<CLifeActor_Helicopter,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CLifeActor_Helicopter,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CLifeActor_Helicopter,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CLifeActor_Helicopter,int> *> rend();
	CAutoPtr<CLifeActor_Helicopter,int>& front();
	CAutoPtr<CLifeActor_Helicopter,int>& front();
	CAutoPtr<CLifeActor_Helicopter,int>& back();
	CAutoPtr<CLifeActor_Helicopter,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CLifeActor_Helicopter,int>* erase();
	CAutoPtr<CLifeActor_Helicopter,int>* erase();
	void clear();
	CAutoPtr<CLifeActor_Helicopter,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CLifeActor_Helicopter,int>* typed_array();
	CAutoPtr<CLifeActor_Helicopter,int>* typed_array();
	CAutoPtr<CLifeActor_Helicopter,int>* indexed_pointer();
	CAutoPtr<CLifeActor_Helicopter,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<ITarget,int> {
	ITarget *m_pPointer;
	
	CAutoPtr<ITarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ITarget,int>& operator=();
	ITarget* operator->();
	ITarget* operator ITarget *();
	bool operator<();
};

struct fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	STarget& at();
	STarget& at();
	STarget& operator[]();
	STarget& operator[]();
	STarget* begin();
	STarget* begin();
	STarget* end();
	STarget* end();
	reverse_iterator<CTargetManager::STarget *> rbegin();
	reverse_iterator<const CTargetManager::STarget *> rbegin();
	reverse_iterator<CTargetManager::STarget *> rend();
	reverse_iterator<const CTargetManager::STarget *> rend();
	STarget& front();
	STarget& front();
	STarget& back();
	STarget& back();
	void push_back();
	void pop_back();
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	STarget* erase();
	STarget* erase();
	void clear();
	STarget* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	STarget* typed_array();
	STarget* typed_array();
	STarget* indexed_pointer();
	STarget* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> {
private:
	a16 m_array[160];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SObjectiveIcon& at();
	SObjectiveIcon& at();
	SObjectiveIcon& operator[]();
	SObjectiveIcon& operator[]();
	SObjectiveIcon* begin();
	SObjectiveIcon* begin();
	SObjectiveIcon* end();
	SObjectiveIcon* end();
	reverse_iterator<CTargetManager::SObjectiveIcon *> rbegin();
	reverse_iterator<const CTargetManager::SObjectiveIcon *> rbegin();
	reverse_iterator<CTargetManager::SObjectiveIcon *> rend();
	reverse_iterator<const CTargetManager::SObjectiveIcon *> rend();
	SObjectiveIcon& front();
	SObjectiveIcon& front();
	SObjectiveIcon& back();
	SObjectiveIcon& back();
	void push_back();
	void pop_back();
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SObjectiveIcon* erase();
	SObjectiveIcon* erase();
	void clear();
	SObjectiveIcon* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SObjectiveIcon* typed_array();
	SObjectiveIcon* typed_array();
	SObjectiveIcon* indexed_pointer();
	SObjectiveIcon* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CTargetManager {
	TTargetableCharacters m_targetableCharacters;
	TTargetableVehicles m_targetableVehicles;
	TTargetableProps m_targetableProps;
	TTargetableHelicopters m_targetableHelicopters;
private:
	static unsigned int MAX_TARGETS;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> m_vTargets;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> m_objectiveIcons;
	
public:
	CTargetManager& operator=();
	CTargetManager();
	CTargetManager();
	CTargetManager(CTargetManager*, int, void);
	void Initialise();
	void RegisterTarget(CAutoPtr<ITarget,int> piTarget, EMapItem eItemType, bool bShowArrow);
	void UnregisterTarget(CAutoPtr<ITarget,int> piTarget);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void AddTargetsToOverheadMap(CAutoPtr<IOverheadMap,int> piMap);
	void AddObjectiveIcon(SObjectiveIcon &objectiveIcon, bool particleEffect);
	void RemoveObjectiveIcon(CAutoPtr<ILifeActor,int> pActor);
	void CreateParticleEffect(SObjectiveIcon &objectiveIcon);
	void RemoveParticleEffect(SObjectiveIcon &objectiveIcon);
	void RegisterTargetCharacter(CAutoPtr<CLifeInstance_Character,int> pCharacterActor);
	void RegisterTargetVehicle(CAutoPtr<CLifeInstance_Vehicle,int> pVehicleInstance);
	void RegisterTargetProp(CAutoPtr<ILifeActor_Prop,int> pPropActor);
	void RegisterTargetHelicopter(CAutoPtr<CLifeActor_Helicopter,int> pHelicopterActor);
	void UnregisterTargetCharacter(CAutoPtr<CLifeInstance_Character,int> pCharacterActor);
	void UnregisterTargetVehicle(CAutoPtr<const CLifeInstance_Vehicle,int> pVehicleInstance);
	void UnregisterTargetProp(CAutoPtr<ILifeActor_Prop,int> pPropActor);
	void UnregisterTargetHelicopter(CAutoPtr<CLifeActor_Helicopter,int> pHelicopterActor);
	TTargetableCharacters& GetTargetableLifeSystemCharacters();
	TTargetableVehicles& GetTargetableLifeSystemVehicles();
	TTargetableProps& GetTargetableLifeSystemProps();
	TTargetableHelicopters& GetTargetableLifeSystemHelicopters();
private:
	void SetupCharacterIcon(SMapItem &item, SObjectiveIcon &objective);
	void SetupVehicleIcon(SMapItem &item, SObjectiveIcon &objective);
	void SetupHelicopterIcon(SMapItem &item, SObjectiveIcon &objective);
	void SetupMarkerIcon(SMapItem &item, SObjectiveIcon &objective);
	void SetupTrainIcon(SMapItem &item, SObjectiveIcon &objective);
	void SetupTestVolumeIcon(SMapItem &item, SObjectiveIcon &objective);
	void RenderObjectiveIcon(MAm4ref matrix, CAutoPtr<IViewport_Draw,int> piViewport, SObjectiveIcon &objective);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CSingleton<CTargetManager,ESingletonType_TargetManager,ECageType_End> singleton_tm;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern arg<1> {anonymous}::_1;
extern arg<2> {anonymous}::_2;
extern arg<3> {anonymous}::_3;
extern arg<4> {anonymous}::_4;
extern arg<5> {anonymous}::_5;
extern arg<6> {anonymous}::_6;
extern arg<7> {anonymous}::_7;
extern arg<8> {anonymous}::_8;
extern arg<9> {anonymous}::_9;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CTargetManager::~CTargetManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CHamsterObjectCreator<CTargetManager, CTargetManager>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_TargetManager.cpplAbaaa();

#endif // PROJECTS_DRIVER4_LIFE_TARGETMANAGER_H
