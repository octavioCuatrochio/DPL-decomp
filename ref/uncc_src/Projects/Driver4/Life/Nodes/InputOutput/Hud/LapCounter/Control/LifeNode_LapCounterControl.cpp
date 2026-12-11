// STATUS: NOT STARTED

#include "LifeNode_LapCounterControl.h"

struct CLifeNode_HUDLapCounterControl : BaseLifeNode {
private:
	CRaceManager m_raceManager;
	COneTimeSound m_cSoundChannel;
	LocalisedString m_racePositionText;
	LocalisedString m_currentLapText;
	LocalisedString m_currentLapTimeText;
	LocalisedString m_bestLapTimeText;
	LocalisedString m_previousLapTimeText;
	EOverlayGroup m_eLapTimesGroupID;
	EOverlayGroup m_eRacePositionGroupID;
	CAutoPtr<IGameOverlay,int> m_piOverlay;
	int m_iLapCount;
	int m_iOpponentCount;
	int m_iLastKnownLap;
	bool m_bShowLap;
	bool m_bShowTimes;
	bool m_bShowPosition;
	
public:
	CLifeNode_HUDLapCounterControl& operator=();
	CLifeNode_HUDLapCounterControl();
	CLifeNode_HUDLapCounterControl();
	/* vtable[1] */ virtual CLifeNode_HUDLapCounterControl(CLifeNode_HUDLapCounterControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	void SetOverlayTime(EOverlayID eOverlayID, MAreal fTime);
};

struct SHamsterObject_InCage<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large> {
	SHamsterObject_InCage<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large> > : SHamsterObject_InCage<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large> {
};

struct CHamsterObject<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large> > {
};

struct CFactory<CLifeNode_HUDLapCounterControl,EFactoryType_LifeNode_HUDLapCounterControl,ECageType_MissionNodes_Large> : CHamsterObject<CLifeNode_HUDLapCounterControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDLapCounterControl,ILifeNode,ECageType_MissionNodes_Large> {
};

__vtbl_ptr_type CLifeNode_HUDLapCounterControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDLapCounterControl::~CLifeNode_HUDLapCounterControl,
		/* .__delta2 = */ -4296
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Update,
		/* .__delta2 = */ -31008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Render,
		/* .__delta2 = */ -31016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Enable,
		/* .__delta2 = */ -32024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Disable,
		/* .__delta2 = */ -31592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::IsEnabled,
		/* .__delta2 = */ -31048
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Initialise,
		/* .__delta2 = */ -31216
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::SetNodeName,
		/* .__delta2 = */ -30832
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetNodeName,
		/* .__delta2 = */ -30824
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetOwnerID,
		/* .__delta2 = */ -30808
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetUID,
		/* .__delta2 = */ -30768
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDLapCounterControl::OnInitialise,
		/* .__delta2 = */ -3880
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDLapCounterControl::OnEnable,
		/* .__delta2 = */ -2808
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19968
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDLapCounterControl::OnDisable,
		/* .__delta2 = */ -984
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDLapCounterControl::OnUpdate,
		/* .__delta2 = */ -672
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnUpdate,
		/* .__delta2 = */ 19992
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeNode_HUDLapCounterControl,EFactoryType_LifeNode_HUDLapCounterControl,ECageType_MissionNodes_Large> factorytype_lifenode_HUDLapCounterControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_HUDLapCounterControl::~CLifeNode_HUDLapCounterControl(int __in_chrg) {}

void CLifeNode_HUDLapCounterControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> m_pDriverActor;
	CAutoPtr<ILifeActor,int> piOpponentActor;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,5,ri::fuz_container_failure_policy> vecOpponentsActors;
	int iCheckpointCount;
	CAutoPtr<ILifeActor,int> piCheckpointActor;
	fixed_vector<hamster::CAutoPtr<ILifeActor,int>,31,ri::fuz_container_failure_policy> vecCheckpointActors;
	int iFlags;
	EType eEra;
	int iOpponent;
	char szBuffer[32];
	int iCheckpoint;
	char szBuffer[32];
	size_t size;
	size_t size;
	size_t size;
	size_t size;
}

void CLifeNode_HUDLapCounterControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	UTF16 *m_pRacePositionUTFText;
	UTF16 *m_pCurrentLapUTFText;
	UTF16 *m_pCurrentLapTimeUTFText;
	UTF16 *m_pBestLapTimeUTFText;
	UTF16 *m_pPreviousLapTimeUTFText;
	STime time;
	RI_HTEXT hText;
	RI_HTEXT hText;
	RI_HTEXT hText;
	RI_HTEXT hText;
	RI_HTEXT hText;
}

void CLifeNode_HUDLapCounterControl::OnDisable() {}

int CLifeNode_HUDLapCounterControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CRaceManager& CRaceManager::operator=(CRaceManager &_ctor_arg) {
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<SBasicRacer,5,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	size_t size;
}

void CLifeNode_HUDLapCounterControl::SetOverlayTime(EOverlayID eOverlayID, MAreal fTime) {
	int iMins;
	int iSecs;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDLapCounterControl, ILifeNode, 40>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_LapCounter_Control_LifeNode_LapCounterControl.cppyIaaaa() {}
