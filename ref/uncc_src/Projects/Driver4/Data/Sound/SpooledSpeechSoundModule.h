// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDSPEECHSOUNDMODULE_H
#define PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDSPEECHSOUNDMODULE_H

struct SSubtitleHeader {
	uint16 bankID;
	unsigned char padding[2];
	SSubtitleEntry entries[16];
};

struct SpooledSoundModule {
protected:
	SSubtitleHeader *m_pSubtitles;
	int m_iActiveBank;
	int m_iActiveSample;
public:
	__vtbl_ptr_type *$vf10568;
	
	SpooledSoundModule& operator=();
	SpooledSoundModule();
	SpooledSoundModule();
	/* vtable[1] */ virtual SpooledSoundModule(SpooledSoundModule*, int, void);
	/* vtable[2] */ virtual bool RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual int GetBank();
	bool IsSubtitlePresent();
	bool ActivateSubtitle();
	void DeactivateSubtitle();
private:
	void* MakePointer(uint32 offset);
protected:
	void RegisterSubtitles();
};

struct SpooledSpeechSoundModule : SpooledSoundModule {
private:
	int m_addr;
	int m_bankID;
	bool m_bDone;
	bool m_bRegistered;
	
public:
	SpooledSpeechSoundModule& operator=();
	SpooledSpeechSoundModule();
	SpooledSpeechSoundModule();
	/* vtable[1] */ virtual SpooledSpeechSoundModule(SpooledSpeechSoundModule*, int, void);
	/* vtable[2] */ virtual bool RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual int GetBank();
	bool InUse();
	void ReallyUnregisterData();
	void Resurrect();
};

extern __vtbl_ptr_type SpooledSpeechSoundModule virtual table[7];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type SpooledSoundModule virtual table[7];

void SpooledSpeechSoundModule::~SpooledSpeechSoundModule(int __in_chrg);
void SpooledSoundModule::~SpooledSoundModule(int __in_chrg);

#endif // PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDSPEECHSOUNDMODULE_H
