// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_GEARBOX_CENGINEANDGEARBOX_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_GEARBOX_CENGINEANDGEARBOX_H

struct SEngineAndGearBoxConfig {
	MAreal m_idleRpm;
	MAreal m_redlineRpm;
	MAreal m_impulseScale;
	MAreal m_revUpFactor;
	MAreal m_revUpFactor2;
	MAreal m_revDownFactor;
	MAreal m_revDownFactor2;
	int m_numGears;
	float m_ratios[7];
	bool m_hasReverse;
	bool m_isBike;
	float m_changeDownFactor;
	float m_changeUpFactor;
	float m_kickDownFactor;
	float m_blipFactor;
};

struct CEngineAndGearBox {
private:
	SEngineAndGearBoxConfig m_config;
	MAreal m_maxReverseSpeed;
	MAreal m_maxSpeed;
	bool m_initialised;
	bool m_clutch;
	MAreal m_rpm;
	int m_gear;
	MAreal m_targetRpm;
	MAreal m_throttle;
	bool m_reverseThrottle;
	bool m_freeToSpin;
	MAreal m_loadRamp;
	bool m_bounceingOffRedline;
	MAreal m_wheelSpeed;
	
public:
	CEngineAndGearBox& operator=();
	CEngineAndGearBox();
	CEngineAndGearBox();
	CEngineAndGearBox(CEngineAndGearBox*, int, void);
	void Initialise(SEngineAndGearBoxConfig *config, float initialWheelSpeed, float maxReverseSpeed, float maxSpeed);
	void Step(MAreal wheelSpeed, MAreal throttle, bool freeToSpin, bool wheelsAreLocked, bool hasDriver);
	void Reset();
	void SetMaxSpeed(float maxSpeed);
	MAreal GetClutch();
	MAreal GetRPM();
	MAreal GetEngineLoad();
	int GetGear();
	SEngineAndGearBoxConfig* GetConfig();
	MAreal GetWheelSpin();
private:
	void AdjustRpmToTarget();
	void ClipRpm();
	void AutoTransmission(MAreal wheelSpeed);
	float CalcTargetRpm(int gear, float speed);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CEngineAndGearBox::~CEngineAndGearBox(int __in_chrg);

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_GEARBOX_CENGINEANDGEARBOX_H
