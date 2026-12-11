// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEEVENTCREATIONDATA_H
#define PROJECTS_DRIVER4_LIFE_LIFEEVENTCREATIONDATA_H

struct ILifeEventCreationData : IInterface {
	ILifeEventCreationData& operator=();
	ILifeEventCreationData();
	ILifeEventCreationData();
	/* vtable[1] */ virtual ILifeEventCreationData(ILifeEventCreationData*, int, void);
	/* vtable[2] */ virtual void* LoadCreationData();
	/* vtable[3] */ virtual unsigned int GetCreationDataSize();
};

struct CBinaryStream {
private:
	uint8 *constCursor;
	uint8 *cursor;
	
public:
	CBinaryStream& operator=();
	CBinaryStream();
	CBinaryStream();
	CBinaryStream();
	CBinaryStream& align();
	CBinaryStream& advance();
	CBinaryStream& offset();
	uint8* GetConstCursor();
	uint8* GetCursor();
};

extern __vtbl_ptr_type CLifeEventCreationData virtual table[6];
extern CFactory<CLifeEventCreationData,EFactoryType_LifeEventCreationData,ECageType_End> factory_LifeEventCreationData;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CLifeEventCreationData::~CLifeEventCreationData(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeEventCreationData, ILifeEventCreationData_Initialise>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventCreationData.cpp5Vaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEEVENTCREATIONDATA_H
