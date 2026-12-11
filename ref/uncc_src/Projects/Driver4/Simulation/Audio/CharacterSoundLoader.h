// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDLOADER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDLOADER_H

struct SSpooledCharHeader {
	uint32 headerID;
	uint32 charLookupSize;
	uint32 offsetCharLookup;
	uint32 sampleDataSize;
	unsigned int offsetSamples[508];
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_Idle = 0,
	EState_Seeking = 1,
	EState_Loading = 2,
	EState_Loaded = 3,
	EState_Invalid = 4
};

struct CharacterSoundLoader {
private:
	SSpooledCharHeader m_header;
	EState m_eState;
	RI_HFILE m_hFile;
	uint32 *m_pCharLookup;
	void *m_pDataBuffer;
	
public:
	CharacterSoundLoader& operator=();
	CharacterSoundLoader();
	CharacterSoundLoader();
	CharacterSoundLoader(CharacterSoundLoader*, int, void);
	void Initialise(char *szFilename);
	void Release();
	bool IsBusy();
	void Load(uint charType, uint sample);
	bool AreYouDoneYet();
	void* GetDataPointer();
	void Finished();
	uint FindCharacterGroup(uint type);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CharacterSoundLoader::~CharacterSoundLoader(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDLOADER_H
