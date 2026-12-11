// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMPATROLVEHICLE_AIFELONYSYSTEMPATROLVEHICLE_H
#define PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMPATROLVEHICLE_AIFELONYSYSTEMPATROLVEHICLE_H

struct AIFelonySystemPatrolVehicleClass {
private:
	CAutoPtr<IVehicle,int> m_piVehicle;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> m_piVehicleDriver;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> m_piVehiclePassenger;
	bool m_bIsStillCiv;
	bool m_bIsBorrowed;
	bool m_bIsSecondaryVehicleType;
	bool m_bIsWaitingForPassenger;
	
public:
	AIFelonySystemPatrolVehicleClass& operator=();
	AIFelonySystemPatrolVehicleClass();
	AIFelonySystemPatrolVehicleClass();
	AIFelonySystemPatrolVehicleClass(AIFelonySystemPatrolVehicleClass*, int, void);
	AIFelonySystemPatrolVehicleClass();
	void Initialise();
	CAutoPtr<IVehicle,int> GetVehicle();
	void SetVehicle();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> GetVehicleDriver();
	void SetVehicleDriver();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> GetVehiclePassenger();
	void SetVehiclePassenger();
	void SetIsStillCiv();
	bool GetIsStillCiv();
	void SetIsBorrowed();
	bool GetIsBorrowed();
	void SetIsSecondaryVehicleType();
	bool GetIsSecondaryVehicleType();
	void SetIsWaitingForPassenger();
	bool GetIsWaitingForPassenger();
};

extern CFactory<AIFelonySystemPatrolVehicleClass,EFactoryType_PatrolVehicle,ECageType_PatrolVehicle> factoryPatrolVehicle;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void AIFelonySystemPatrolVehicleClass::~AIFelonySystemPatrolVehicleClass(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<AIFelonySystemPatrolVehicleClass, AIFelonySystemPatrolVehicleClass, 21>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolVehicle_AIFelonySystemPatrolVehicle.cppEEaaaa();

#endif // PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMPATROLVEHICLE_AIFELONYSYSTEMPATROLVEHICLE_H
