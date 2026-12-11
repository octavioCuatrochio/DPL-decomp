// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEPROGRESSION_H
#define PROJECTS_DRIVER4_LIFE_LIFEPROGRESSION_H

enum EMS_MissionID {
	EMS_MID_NotAGameMission = -2,
	EMS_MID_None = -1,
	EMS_MID_Mission00 = 0,
	EMS_MID_Mission01 = 1,
	EMS_MID_Mission02 = 2,
	EMS_MID_Mission03 = 3,
	EMS_MID_Mission04 = 4,
	EMS_MID_Mission05 = 5,
	EMS_MID_Mission06 = 6,
	EMS_MID_Mission07 = 7,
	EMS_MID_Mission08 = 8,
	EMS_MID_Mission09 = 9,
	EMS_MID_Mission10 = 10,
	EMS_MID_Mission11 = 11,
	EMS_MID_Mission12 = 12,
	EMS_MID_Mission13 = 13,
	EMS_MID_Mission14 = 14,
	EMS_MID_Mission15 = 15,
	EMS_MID_Mission16 = 16,
	EMS_MID_Mission17 = 17,
	EMS_MID_Mission18 = 18,
	EMS_MID_Mission19 = 19,
	EMS_MID_Mission20 = 20,
	EMS_MID_Mission21 = 21,
	EMS_MID_Mission22 = 22,
	EMS_MID_Mission23 = 23,
	EMS_MID_Mission24 = 24,
	EMS_MID_Mission25 = 25,
	EMS_MID_Mission26 = 26,
	EMS_MID_Mission27 = 27,
	EMS_MID_Mission28 = 28,
	EMS_MID_Mission29 = 29,
	EMS_MID_Mission30 = 30,
	EMS_MID_Mission31 = 31,
	EMS_MID_Mission32 = 32,
	EMS_MID_Mission33 = 33,
	EMS_MID_Mission34 = 34,
	EMS_MID_Mission35 = 35,
	EMS_MID_Mission36 = 36,
	EMS_MID_Mission37 = 37,
	EMS_MID_Mission38 = 38,
	EMS_MID_Mission39 = 39,
	EMS_MID_Mission40 = 40,
	EMS_MID_Mission41 = 41,
	EMS_MID_Mission42 = 42,
	EMS_MID_Mission43 = 43,
	EMS_MID_Mission44 = 44,
	EMS_MID_Mission45 = 45,
	EMS_MID_Mission46 = 46,
	EMS_MID_Mission47 = 47,
	EMS_MID_Mission48 = 48,
	EMS_MID_Mission49 = 49,
	EMS_MID_Mission50 = 50,
	EMS_MID_Mission51 = 51,
	EMS_MID_Mission52 = 52,
	EMS_MID_Mission53 = 53,
	EMS_MID_Mission54 = 54,
	EMS_MID_Mission55 = 55,
	EMS_MID_Mission56 = 56,
	EMS_MID_Mission57 = 57,
	EMS_MID_Mission58 = 58,
	EMS_MID_Mission59 = 59,
	EMS_MID_Mission60 = 60,
	EMS_MID_Mission61 = 61,
	EMS_MID_Mission62 = 62,
	EMS_MID_Mission63 = 63,
	EMS_MID_Mission64 = 64,
	EMS_MID_Mission65 = 65,
	EMS_MID_Mission66 = 66,
	EMS_MID_Mission67 = 67,
	EMS_MID_Mission68 = 68,
	EMS_MID_Mission69 = 69,
	EMS_MID_Mission70 = 70,
	EMS_MID_Mission71 = 71,
	EMS_MID_Mission72 = 72,
	EMS_MID_Mission73 = 73,
	EMS_MID_Mission74 = 74,
	EMS_MID_Mission75 = 75,
	EMS_MID_Mission76 = 76,
	EMS_MID_Mission77 = 77,
	EMS_MID_Mission78 = 78,
	EMS_MID_Mission79 = 79,
	EMS_MID_Mission80 = 80,
	EMS_MID_Mission81 = 81,
	EMS_MID_Mission82 = 82,
	EMS_MID_Mission83 = 83,
	EMS_MID_Mission84 = 84,
	EMS_MID_Mission85 = 85,
	EMS_MID_Mission86 = 86,
	EMS_MID_Mission87 = 87,
	EMS_MID_Mission88 = 88,
	EMS_MID_Proto_Base_89 = 89,
	EMS_MID_Proto_ChaseMe_90 = 90,
	EMS_MID_Proto_ChaseThem_91 = 91,
	EMS_MID_Proto_KillGoons_92 = 92,
	EMS_MID_Proto_Online_93 = 93
};

// warning: multiple differing types with the same name (size not equal)
struct SLifeEventData {
	EMS_MissionID eLifeEvent;
	int eStatus;
};

typedef CAutoPtr<CLifeEventList,int> TLifeEventPointer;

struct CAutoPtr<CLifeEventList,int> {
	CLifeEventList *m_pPointer;
	
	CAutoPtr<CLifeEventList,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeEventList,int>& operator=();
	CLifeEventList* operator->();
	CLifeEventList* operator CLifeEventList *();
	bool operator<();
};

struct CLifeEventList {
	TLifeEventPointer m_childPtr;
	TLifeEventPointer m_siblingPtr;
	bool m_bRequestedSpooling;
private:
	MAm4 m_restartPosition;
	MAv4 v4Position;
	uint eventType;
	char *filename;
	LocalisedString *m_eventName;
	char *m_fmvName;
	int display;
	int m_iconType;
	SLifeEventData *m_data;
	bool m_bPreviewViewed;
	bool m_bRestartPositionSet;
	
public:
	CLifeEventList& operator=();
	CLifeEventList();
	CLifeEventList();
	void Initialise(SLifeEventData *pLifeData, int type, char *file, LocalisedString *eventName, char *fmvName, MAv4ref position, int displayOption, int iconType);
	void AddLifeEvent(SLifeEventData *pLifeData, uint type, char *inFilename, LocalisedString *eventName, char *fmvName, MAv4ref pos, int display, int iconType);
	bool GetLifeEvent(int eID, CAutoPtr<CLifeEventList,int> &data);
	void DisplayMarkedEvents();
	void EnableSpooling();
	void DisableSpooling(bool _network);
	void EndAllSubEvents(int ignoreID);
	EMS_MissionID GetID();
	int GetStatus();
	void SetStatus(int status);
	MAv4ref GetPosition();
	char* GetFilename();
	char* GetLifeEventName();
	UTF16* GetLifeEventDescription();
	char* GetFMVPreviewName();
	bool HasPreviewPlayed();
	void SetPreviewPlayedStatus(bool status);
	int GetEventType();
	int GetIconType();
	bool DisplayOnMap();
	bool PlayPreviewFMVOnStart();
	bool AutoSave();
	bool IsFloating();
	bool IsDummy();
	void Shutdown();
	void SetRestartPosition(MAm4ref position);
	MAm4& GetRestartPosition();
	bool RestartPositionSet();
};

struct fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> {
private:
	a4 m_array[4];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CLifeEventList,int>& at();
	CAutoPtr<CLifeEventList,int>& at();
	CAutoPtr<CLifeEventList,int>& operator[]();
	CAutoPtr<CLifeEventList,int>& operator[]();
	CAutoPtr<CLifeEventList,int>* begin();
	CAutoPtr<CLifeEventList,int>* begin();
	CAutoPtr<CLifeEventList,int>* end();
	CAutoPtr<CLifeEventList,int>* end();
	reverse_iterator<hamster::CAutoPtr<CLifeEventList,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CLifeEventList,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CLifeEventList,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CLifeEventList,int> *> rend();
	CAutoPtr<CLifeEventList,int>& front();
	CAutoPtr<CLifeEventList,int>& front();
	CAutoPtr<CLifeEventList,int>& back();
	CAutoPtr<CLifeEventList,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CLifeEventList,int>* erase();
	CAutoPtr<CLifeEventList,int>* erase();
	void clear();
	CAutoPtr<CLifeEventList,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CLifeEventList,int>* typed_array();
	CAutoPtr<CLifeEventList,int>* typed_array();
	CAutoPtr<CLifeEventList,int>* indexed_pointer();
	CAutoPtr<CLifeEventList,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> {
private:
	a4 m_array[40];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CLifeEventList,int>& at();
	CAutoPtr<CLifeEventList,int>& at();
	CAutoPtr<CLifeEventList,int>& operator[]();
	CAutoPtr<CLifeEventList,int>& operator[]();
	CAutoPtr<CLifeEventList,int>* begin();
	CAutoPtr<CLifeEventList,int>* begin();
	CAutoPtr<CLifeEventList,int>* end();
	CAutoPtr<CLifeEventList,int>* end();
	reverse_iterator<hamster::CAutoPtr<CLifeEventList,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CLifeEventList,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CLifeEventList,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CLifeEventList,int> *> rend();
	CAutoPtr<CLifeEventList,int>& front();
	CAutoPtr<CLifeEventList,int>& front();
	CAutoPtr<CLifeEventList,int>& back();
	CAutoPtr<CLifeEventList,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CLifeEventList,int>* erase();
	CAutoPtr<CLifeEventList,int>* erase();
	void clear();
	CAutoPtr<CLifeEventList,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CLifeEventList,int>* typed_array();
	CAutoPtr<CLifeEventList,int>* typed_array();
	CAutoPtr<CLifeEventList,int>* indexed_pointer();
	CAutoPtr<CLifeEventList,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CLifeProgression {
private:
	CAutoPtr<CLifeEventList,int> m_baseLifeEvent;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> m_activeLifeEvents;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> m_waitingToLogicStop;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> m_incidentalEvents;
	CAutoPtr<CLifeEventList,int> m_activeIncidentalLifeEvent;
	SProgressionData *m_lifeEvents;
	SProgressionData m_internalLifeEventsStore;
	SLifeEventData m_lifeEvents_SoftSave[256];
	
public:
	CLifeProgression& operator=();
	CLifeProgression();
	CLifeProgression(CLifeProgression*, int, void);
	CLifeProgression();
	void Initialise();
	void Reset();
	void ClearProgressionData();
	void AddLifeEventData(int eID, int parentID, char *filename, LocalisedString *eventName, char *fmvName, MAv4ref rPosition, int eventType, int displayOption, int iconType);
	bool SetLifeEventStatus(int eID, int eStatus, bool fromStatusControl);
	int GetLifeEventStatus(int eID);
	int GetLifeEventType(int eID);
	bool LifeEventVisible(int eID);
	void SetupOverheadMapInfo();
	void ApplySoftSaveData();
	bool CheckLogicStop(int eID);
	bool InformLogicStopped(int eID);
	bool HaveActiveMissionPreview();
	void PlayActiveMissionPreview();
	UTF16* GetActiveMissionDescription();
	bool HaveMissionPreview(EMS_MissionID ID);
	void PlayMissionPreview(EMS_MissionID ID, bool checkPlayedFlag);
	static CLifeProgression* CreateProgressionObject(/* parameters unknown */);
	static void DeleteProgressionObject(/* parameters unknown */);
	char* GetLifeEventFilename(EMS_MissionID ID);
	int GetActiveLifeEventID();
	bool PlayingPlotOrMiniLifeEvent();
	bool PlayingLifeEvent(EMS_MissionID event);
	void SetLifeEventRestartPoint(EMS_MissionID event, MAm4ref position);
	void OverrideCompletedEvents();
	MAreal CalculateSafeSpoolDistance(CAutoPtr<CLifeEventList,int> pEvent);
	bool SafeToSpool(CAutoPtr<CLifeEventList,int> pEvent);
	void AddToSpoolWaiting(CAutoPtr<CLifeEventList,int> ID, MAreal distance);
	void RemoveFromSpoolWaiting(CAutoPtr<CLifeEventList,int> ID);
	bool InSpoolWaiting(CAutoPtr<CLifeEventList,int> ID);
	void StepSpoolWaiting();
	bool IsWaitingForLogicStop(CAutoPtr<CLifeEventList,int> pEvent);
	bool WaitingToLogicStop();
	void RemoveLifeEventFromSpooling(SpooledEntryID ID);
private:
	bool FindLifeEvent(int eID, CAutoPtr<CLifeEventList,int> &pData, uint &eventType);
	void ShutdownLifeEventSpooling(uint activatedEventType);
	void ActivateLifeEventSpooling(uint activatedEventType);
	void StoreSoftSaveData(CAutoPtr<CLifeEventList,int> pLifeEvent);
	void StripFilename();
	void EnableSpooling(CAutoPtr<CLifeEventList,int> pEvent);
	void EnableIncidentalSpooling();
	void DisableIncidentalSpooling(bool killAll);
	void SaveWeapons();
	void AutoSave();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers> *data;
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern TSpooledWaitingList m_spoolWaitingList;
extern CFactory<CLifeEventList,EFactoryType_LifeProgressionEvent,ECageType_LifeProgressionEvent> factory_lifeProgressionEvent;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void life_progression::RequestLifeEvent(MAv4 position, SpooledEntryID ID, bool floating);
void life_progression::UnrequestLifeEvent(MAv4 position, SpooledEntryID ID, bool floating);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
CAutoPtr<CLifeEventList,int>* hamster::CAutoPtr<CLifeEventList, int> * find<hamster::CAutoPtr<CLifeEventList, int> *, hamster::CAutoPtr<CLifeEventList, int> >(CAutoPtr<CLifeEventList,int> *__first, CAutoPtr<CLifeEventList,int> *__last, CAutoPtr<CLifeEventList,int> &__val);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void PlayPreviewMovie(char *movieName);
CLifeProgression& GetLifeProgression();
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<CLifeEventList>(CLifeEventList *pPointer);
creator_function_return_type hamster::CCagedObjectCreator<CLifeEventList, CLifeEventList, 41>::Create();
void ri_detail::singleton::delete_all();
void CLifeProgression::~CLifeProgression(int __in_chrg);
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeProgression.cppsAaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEPROGRESSION_H
