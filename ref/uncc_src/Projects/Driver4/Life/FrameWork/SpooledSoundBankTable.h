// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_SPOOLEDSOUNDBANKTABLE_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_SPOOLEDSOUNDBANKTABLE_H

struct CLifeSpooledSoundBankTable {
private:
	MAv2 m_position;
	int32 m_bank;
	bool m_bRegistered;
	
public:
	CLifeSpooledSoundBankTable& operator=();
	CLifeSpooledSoundBankTable();
	CLifeSpooledSoundBankTable();
	CLifeSpooledSoundBankTable(CLifeSpooledSoundBankTable*, int, void);
	void Initialise(void *pData);
	void Release();
	void RequestData(uint16 missionId);
	bool AreYouDoneYet();
};

extern CFactory<CLifeSpooledSoundBankTable,EFactoryType_LifeSpooledSoundBankTable,ECageType_End> factory_lifeSpooledSoundBankTable;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

void CLifeSpooledSoundBankTable::~CLifeSpooledSoundBankTable(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSpooledSoundBankTable, CLifeSpooledSoundBankTable>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_SpooledSoundBankTable.cpp0Gaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_SPOOLEDSOUNDBANKTABLE_H
