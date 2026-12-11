// STATUS: NOT STARTED

#include "CEngineAndGearBox.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CEngineAndGearBox::Step(MAreal wheelSpeed, MAreal throttle, bool freeToSpin, bool wheelsAreLocked, bool hasDriver) {
	float desiredLoad;
	CEngineAndGearBox *this;
	CEngineAndGearBox *this;
	CEngineAndGearBox *this;
}

void CEngineAndGearBox::AdjustRpmToTarget() {}

void CEngineAndGearBox::AutoTransmission(MAreal wheelSpeed) {
	float changeDownFactor;
	bool shouldChangeDown;
	float newRpm;
	CEngineAndGearBox *this;
	float newRpm;
	CEngineAndGearBox *this;
	float newRpm;
	CEngineAndGearBox *this;
}

CEngineAndGearBox* CEngineAndGearBox::CEngineAndGearBox() {}

void CEngineAndGearBox::~CEngineAndGearBox(int __in_chrg) {}

void CEngineAndGearBox::Initialise(SEngineAndGearBoxConfig *config, float initialWheelSpeed, float maxReverseSpeed, float maxSpeed) {
	int i;
}

void CEngineAndGearBox::Reset() {}

void CEngineAndGearBox::SetMaxSpeed(float maxSpeed) {}

MAreal CEngineAndGearBox::GetClutch() {
	float clutch;
}

MAreal CEngineAndGearBox::GetRPM() {}

MAreal CEngineAndGearBox::GetEngineLoad() {}

MAreal CEngineAndGearBox::GetWheelSpin() {
	float roadRpm;
	float spin;
}

float CEngineAndGearBox::CalcTargetRpm(int gear, float speed) {
	float gearTopSpeed;
}
