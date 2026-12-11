// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_HUD_LAPCOUNTER_CONTROL_LIFENODE_LAPCOUNTERCONTROL_H
#define PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_HUD_LAPCOUNTER_CONTROL_LIFENODE_LAPCOUNTERCONTROL_H

struct SRacer {
	SBasicRacer structBasicRacer;
	MAreal fCurrentLapTime;
	MAreal fCurrentBestLapTime;
	MAreal fCurrentPreviousLapTime;
	uint16_t uiCurrentRacePosition;
	bool bFinished;
};

struct fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SBasicRacer& at();
	SBasicRacer& at();
	SBasicRacer& operator[]();
	SBasicRacer& operator[]();
	SBasicRacer* begin();
	SBasicRacer* begin();
	SBasicRacer* end();
	SBasicRacer* end();
	reverse_iterator<SBasicRacer *> rbegin();
	reverse_iterator<const SBasicRacer *> rbegin();
	reverse_iterator<SBasicRacer *> rend();
	reverse_iterator<const SBasicRacer *> rend();
	SBasicRacer& front();
	SBasicRacer& front();
	SBasicRacer& back();
	SBasicRacer& back();
	void push_back();
	void pop_back();
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SBasicRacer* erase();
	SBasicRacer* erase();
	void clear();
	SBasicRacer* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SBasicRacer* typed_array();
	SBasicRacer* typed_array();
	SBasicRacer* indexed_pointer();
	SBasicRacer* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CRaceManager {
private:
	SRacer m_structMainRacer;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> m_vecOpponentRacers;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> m_vecCheckpointActors;
	uint16_t m_uiNumOfLaps;
	uint16_t m_uiNumOfCheckpoints;
	bool m_bRaceStarted;
	
public:
	CRaceManager& operator=(CRaceManager &_ctor_arg);
	CRaceManager(CAutoPtr<ILifeActor,int> piActor, fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> vecOpponentsActors, fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> vecCheckpointActors, uint16_t uiNumOfLaps, uint16_t uiNumOfCheckpoints);
	CRaceManager();
	CRaceManager();
	CRaceManager(CRaceManager*, int, void);
	void StopRace();
	void Update();
	bool StartRace();
	bool IsRaceStarted();
	bool IsMainRacerFinished();
	uint16_t GetCurrentRacePosition();
	uint16_t GetCurrentRaceLap();
	MAreal GetCurrentLapTime();
	MAreal GetCurrentBestLapTime();
	void SetCurrentBestLapTime(MAreal fNewBestTime);
	MAreal GetCurrentPreviousLapTime();
private:
	MAreal GetRaceProgress(SBasicRacer structRacer);
	bool IsInCheckpoint(CAutoPtr<ILifeActor,int> piActor, CAutoPtr<ILifeActor,int> piCheckpoint);
};

extern __vtbl_ptr_type CLifeNode_HUDLapCounterControl virtual table[19];
extern CFactory<CLifeNode_HUDLapCounterControl,EFactoryType_LifeNode_HUDLapCounterControl,ECageType_MissionNodes_Large> factorytype_lifenode_HUDLapCounterControl;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

void CLifeNode_HUDLapCounterControl::~CLifeNode_HUDLapCounterControl(int __in_chrg);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDLapCounterControl, ILifeNode, 40>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_LapCounter_Control_LifeNode_LapCounterControl.cppyIaaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_INPUTOUTPUT_HUD_LAPCOUNTER_CONTROL_LIFENODE_LAPCOUNTERCONTROL_H
