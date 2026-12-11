// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_FRONTEND_CGENERICSTRINGMANAGER_H
#define PROJECTS_DRIVER4_FRONTEND_CGENERICSTRINGMANAGER_H

struct STextHandle {
	char szFilename[260];
	RI_HTEXT hText;
};

struct CGenericStringManager {
private:
	ELanguage m_language;
	STextHandle m_textHandles[3];
	
public:
	CGenericStringManager& operator=();
	CGenericStringManager();
	CGenericStringManager();
	CGenericStringManager(CGenericStringManager*, int, void);
	void LoadText(EGenericTextID eID, char *szFilename);
	void UnloadText(EGenericTextID eID);
	RI_HTEXT GetHandle(EGenericTextID eID);
	UTF16* GetString(EGenericTextID eID, int index);
	void ChangeLanguage();
};

extern CSingleton<CGenericStringManager,ESingletonType_GenericStringManager,ECageType_End> singleton_GenericStringManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CGenericStringManager::~CGenericStringManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CGenericStringManager, CGenericStringManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Frontend_CGenericStringManager.cppJMaaaa();

#endif // PROJECTS_DRIVER4_FRONTEND_CGENERICSTRINGMANAGER_H
