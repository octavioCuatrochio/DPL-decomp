// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFELOGIC_H
#define PROJECTS_DRIVER4_LIFE_LIFELOGIC_H

enum kMissionResult {
	kInvalidResult = 0,
	kMissionFailed = 1,
	kMissionSucceeded = 2,
	kMissionEnded = 3
};

struct CLifeLogic {
private:
	float m_fEndTimer;
	LocalisedString m_EndMessage;
	bool m_bTerminated;
	bool m_bPerformTermination;
	bool m_bRestartOnTerminate;
	kMissionResult m_eResult;
	EMS_MissionID m_eLifeEventID;
	
public:
	CLifeLogic& operator=();
	CLifeLogic();
	CLifeLogic();
	CLifeLogic(CLifeLogic*, int, void);
	void Reset();
	void Update(CAutoPtr<CActiveNodeCollectionManager,int> pActiveNodeManager);
	bool HasFailed();
	bool HasSucceeded();
	LocalisedString GetEndMessage();
	void Draw(CAutoPtr<IViewport_Draw,int> pViewport);
	void End(kMissionResult result, LocalisedString &message, float fDelay);
	void End();
	void End();
	void SetTerminationReason(kMissionResult result);
	CLifeLogic* Initialise(EMS_MissionID ID);
	void DisableActiveNodes(CAutoPtr<CActiveNodeCollectionManager,int> pActiveNodeManager);
private:
	void TerminateMission();
};

struct CAutoPtr<CActiveNodeCollectionManager,int> {
	CActiveNodeCollectionManager *m_pPointer;
	
	CAutoPtr<CActiveNodeCollectionManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CActiveNodeCollectionManager,int>& operator=();
	CActiveNodeCollectionManager* operator->();
	CActiveNodeCollectionManager* operator CActiveNodeCollectionManager *();
	bool operator<();
};

extern CFactory<CLifeLogic,EFactoryType_LifeLogic,ECageType_End> factory_lifeLogic;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifeLogic::~CLifeLogic(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeLogic, CLifeLogic>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeLogic.cpp0naaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFELOGIC_H
