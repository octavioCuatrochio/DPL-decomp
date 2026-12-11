// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDMISSIONSOUNDMODULE_H
#define PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDMISSIONSOUNDMODULE_H

struct SpooledMissionSoundModule : SpooledSoundModule {
private:
	int m_addr;
	int m_bankID;
	bool m_bDone;
	bool m_bRegistered;
	
public:
	SpooledMissionSoundModule& operator=();
	SpooledMissionSoundModule();
	SpooledMissionSoundModule();
	/* vtable[1] */ virtual SpooledMissionSoundModule(SpooledMissionSoundModule*, int, void);
	/* vtable[2] */ virtual bool RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual int GetBank();
	bool InUse();
	void ReallyUnregisterData();
	void Resurrect();
};

extern __vtbl_ptr_type SpooledMissionSoundModule virtual table[7];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type SpooledSoundModule virtual table[7];

void SpooledMissionSoundModule::~SpooledMissionSoundModule(int __in_chrg);
void SpooledSoundModule::~SpooledSoundModule(int __in_chrg);

#endif // PROJECTS_DRIVER4_DATA_SOUND_SPOOLEDMISSIONSOUNDMODULE_H
