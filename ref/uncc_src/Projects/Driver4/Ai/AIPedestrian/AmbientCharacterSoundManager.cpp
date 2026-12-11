// STATUS: NOT STARTED

#include "AmbientCharacterSoundManager.h"

struct CAmbientCharacterSoundManager {
private:
	MAreal m_rRoughTimeBetweenAmbientSounds;
	MAreal m_rRandomLeewayMaxBetweenAmbientSounds;
	MAreal m_rAmbientTimeCount;
	bool m_bMuteAudio;
	HamsterRandomClass m_randomNumberGenerator;
	CAmbientCharacterSoundPositionWrapper m_characterPositionWrapper;
	
public:
	CAmbientCharacterSoundManager& operator=();
	CAmbientCharacterSoundManager();
	CAmbientCharacterSoundManager();
	CAmbientCharacterSoundManager(CAmbientCharacterSoundManager*, int, void);
	void MuteAudio(bool bMuteAudio);
	void Step();
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CAmbientCharacterSoundManager::Step() {}

CAmbientCharacterSoundManager* CAmbientCharacterSoundManager::CAmbientCharacterSoundManager() {
	HamsterRandomClass *this;
}

void CAmbientCharacterSoundManager::~CAmbientCharacterSoundManager(int __in_chrg) {}

void CAmbientCharacterSoundManager::MuteAudio(bool bMuteAudio) {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}
