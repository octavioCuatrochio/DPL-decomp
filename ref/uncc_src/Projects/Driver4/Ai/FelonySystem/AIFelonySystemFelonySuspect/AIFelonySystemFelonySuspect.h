// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYSUSPECT_AIFELONYSYSTEMFELONYSUSPECT_H
#define PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYSUSPECT_AIFELONYSYSTEMFELONYSUSPECT_H

struct FelonySystemFelonyStatusClass {
private:
	bool m_bFelonyFlag;
	bool m_bFelonyStatus;
	uint32 m_ui32FelonyStatusToggleTimer;
	uint32 m_ui32FelonyStatusReOffendTimer;
	
public:
	FelonySystemFelonyStatusClass& operator=();
	FelonySystemFelonyStatusClass();
	FelonySystemFelonyStatusClass();
	void SetFelonyFlag();
	bool GetFelonyFlag();
	void SetFelonyStatus();
	bool GetFelonyStatus();
	void SetFelonyStatusToFelonyFlag();
	uint32 GetFelonyStatusToggleTimer();
	void SetFelonyStatusToggleTimer();
	void DecrementFelonyStatusToggleTimer();
	uint32 GetFelonyStatusReOffendTimer();
	void SetFelonyStatusReOffendTimer();
	void DecrementFelonyStatusReOffendTimer();
};

struct AIFelonySystemFelonySuspectClass {
private:
	CAutoPtr<const CCharacter,int> m_pCharacter;
	FelonySystemChaseStatusClass m_ChaseStatusArray[2];
	FelonySystemFelonyStatusClass m_VehicleFelonyStatusArray[17];
	FelonySystemFelonyStatusClass m_WeaponFelonyStatusArray[18];
	FelonySystemFelonyStatusClass m_InCarWeaponFelonyStatusArray[10];
	Enum m_eCurrentSpeedLimit;
	bool m_bIsOnFoot;
	bool m_bIsPullingSomeoneOutOfAVehicle;
	bool m_bIsOnRoad;
	bool m_bCurrentWrongWayFlag;
	uint16 m_ui16CollisionFelonyImmunityTimer;
	
public:
	AIFelonySystemFelonySuspectClass& operator=();
	AIFelonySystemFelonySuspectClass(CAutoPtr<const CCharacter,int> inCharacter, MAreal inCopFelonyLevel, MAreal inGoonFelonyLevel, uint16 inCopTimeAtLarge, uint16 inGoonTimeAtLarge, bool inIsPriorityCharacter, bool inIsOnFoot);
	AIFelonySystemFelonySuspectClass();
	AIFelonySystemFelonySuspectClass();
	AIFelonySystemFelonySuspectClass(AIFelonySystemFelonySuspectClass*, int, void);
	void SetCharacter();
	CAutoPtr<const CCharacter,int> GetCharacter();
	void CreateChaseTargets();
	FelonySystemChaseStatusClass& GetChaseStatusClass();
	FelonySystemFelonyStatusClass& GetVehicleFelonyStatusClass();
	FelonySystemFelonyStatusClass& GetWeaponFelonyStatusClass();
	FelonySystemFelonyStatusClass& GetInCarWeaponFelonyStatusClass();
	void SetCurrentSpeedLimit();
	Enum GetCurrentSpeedLimit();
	void SetIsOnFoot();
	bool GetIsOnFoot();
	void SetIsPullingSomeoneOutOfAVehicle();
	bool GetIsPullingSomeoneOutOfAVehicle();
	void SetIsOnRoad();
	bool GetIsOnRoad();
	void SetCurrentWrongWayFlag();
	bool GetCurrentWrongWayFlag();
	void SetCollisionFelonyImmunityTimer();
	void DecrementCollisionFelonyImmunityTimer();
	uint16 GetCollisionFelonyImmunityTimer();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void AIFelonySystemFelonySuspectClass::~AIFelonySystemFelonySuspectClass(int __in_chrg);

#endif // PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYSUSPECT_AIFELONYSYSTEMFELONYSUSPECT_H
