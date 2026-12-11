// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_TEXT_SPOOLINGTEXTMODULE_H
#define PROJECTS_DRIVER4_DATA_TEXT_SPOOLINGTEXTMODULE_H

struct SpoolingTextModule : IChunkDataModule {
private:
	int m_textID;
	RI_HTEXT m_hText;
	
public:
	SpoolingTextModule& operator=();
	SpoolingTextModule();
	/* vtable[6] */ virtual SpoolingTextModule(SpoolingTextModule*, int, void);
	SpoolingTextModule();
	RI_HTEXT GetTextID();
	RI_HTEXT GetTextHandle();
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

extern __vtbl_ptr_type SpoolingTextModule virtual table[8];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

void SpoolingTextModule::~SpoolingTextModule(int __in_chrg);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);

#endif // PROJECTS_DRIVER4_DATA_TEXT_SPOOLINGTEXTMODULE_H
