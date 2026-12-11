// STATUS: NOT STARTED

#include "OneTimeSpooledSound.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void COneTimeSpooledSound::RequestBank(int bank) {}

void COneTimeSpooledSound::Trigger3D(int sample, float volume, CAutoPtr<const IMovingObject,int> piObject) {}

void COneTimeSpooledSound::Trigger2D(int sample, float volume) {
	uint128_t t1;
	uint128_t t2;
}

void COneTimeSpooledSound::TriggerVocal(int sample, float volume) {
	uint128_t t1;
	uint128_t t2;
}

void COneTimeSpooledSound::Step() {}

COneTimeSpooledSound* COneTimeSpooledSound::COneTimeSpooledSound() {
	MAv4 *this;
}

void COneTimeSpooledSound::~COneTimeSpooledSound(int __in_chrg) {}

bool COneTimeSpooledSound::IsBankPresent() {}

void COneTimeSpooledSound::Trigger3D(int sample, float volume, MAv4ref position, MAv4ref velocity) {}

void COneTimeSpooledSound::Stop() {}

void COneTimeSpooledSound::Release() {}

void COneTimeSpooledSound::SoundCallback(ESoundCallbackCause cause, int param) {}
