// STATUS: NOT STARTED

#include "SuspensionSound.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CSuspensionSound::Update(VEHICLE_SOUND_DATA data, VEHICLE_SOUND_DATA prevData) {
	int side;
	eWheelIndex wheel1;
	eWheelIndex wheel2;
	float diff;
	float diff1;
	float diff2;
	MAreal x;
	MAreal y;
}

bool CSuspensionSound::Start(SVehicleSoundSpec *pVSpec, VEHICLE_SOUND_DATA data) {}

void CSuspensionSound::Stop() {}

void CSuspensionSound::TriggerSuspension(int side, int index) {
	COneTimeSound *this;
	CAutoPtr<ISound3D,int> *this;
}
