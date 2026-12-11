// STATUS: NOT STARTED

#include "CharacterSoundLoader.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CharacterSoundLoader* CharacterSoundLoader::CharacterSoundLoader() {}

void CharacterSoundLoader::~CharacterSoundLoader(int __in_chrg) {}

void CharacterSoundLoader::Initialise(char *szFilename) {}

void CharacterSoundLoader::Release() {}

void CharacterSoundLoader::Load(uint charType, uint sample) {
	uint offset;
}

bool CharacterSoundLoader::AreYouDoneYet() {}

bool CharacterSoundLoader::IsBusy() {}

void* CharacterSoundLoader::GetDataPointer() {}

void CharacterSoundLoader::Finished() {}

uint CharacterSoundLoader::FindCharacterGroup(uint type) {}
