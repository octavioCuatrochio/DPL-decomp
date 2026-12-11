// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_SCRIPTCOUNTERCOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_SCRIPTCOUNTERCOLLECTION_H

struct CScriptCounterCollection {
private:
	size_t m_DataLength;
	void *m_pRawData;
	
public:
	CScriptCounterCollection& operator=();
	CScriptCounterCollection();
	CScriptCounterCollection();
	CScriptCounterCollection(CScriptCounterCollection*, int, void);
	void Initialise(void *pData, size_t length);
	void Release();
	void Reset();
	size_t GetNumCounters();
	ScriptedCounter GetCounter(size_t index);
};

extern CFactory<CScriptCounterCollection,EFactoryType_ScriptCounterCollection,ECageType_End> factory_scriptCounterCollection;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CScriptCounterCollection::~CScriptCounterCollection(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CScriptCounterCollection, CScriptCounterCollection>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ScriptCounterCollection.cppSDaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_SCRIPTCOUNTERCOLLECTION_H
