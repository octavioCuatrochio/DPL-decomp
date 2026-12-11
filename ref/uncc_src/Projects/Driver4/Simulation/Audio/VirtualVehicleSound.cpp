// STATUS: NOT STARTED

#include "VirtualVehicleSound.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CVirtualVehicleSound* CVirtualVehicleSound::CVirtualVehicleSound() {
	MAv4 *this;
}

bool CVirtualVehicleSound::Activate(CAutoPtr<const AIVirtualVehicleClass,int> piVehicle) {}

void CVirtualVehicleSound::Update() {
	MAreal result;
	MAv4 *this;
	MAv4 *this;
	float rpm;
	float sqld;
	uint i;
	float volume;
}

void CVirtualVehicleSound::Commit() {
	uint i;
}

void CVirtualVehicleSound::Start() {
	uint i;
	MAv4 *position;
	MAv4 *velocity;
	MAreal result;
}

void CVirtualVehicleSound::InitialiseGearbox(float velocity) {
	SEngineAndGearBoxConfig gc;
	float maxForwardSpeed;
	float maxForwardSpeed2;
	MAreal x;
	MAreal y;
}

void CSound3DWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

void CSound3DWrapper::Release() {
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
	CAutoPtr<ISound3D,int> *this;
}

void CVirtualVehicleSound::~CVirtualVehicleSound(int __in_chrg) {
	CSound3DWrapper *this;
}

void CVirtualVehicleSound::Deactivate(bool bStopNow) {}

void CVirtualVehicleSound::Reactivate(CAutoPtr<const AIVirtualVehicleClass,int> piVehicle) {}

void CVirtualVehicleSound::Stop() {
	uint i;
}

float CVirtualVehicleSound::CalculateVolume(float rpm, SEngGraph &graph) {
	float range;
}
