// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUSCREENLOADER_H
#define PROJECTS_DRIVER4_MENU_CMENUSCREENLOADER_H

enum EMenuScrLoaderReturn {
	eMenuScrLoader_Success = 1,
	eMenuScrLoader_AlreadyLoaded = 2,
	eMenuScrLoader_Loading = 3,
	eMenuScrLoader_Unloading = 4,
	eMenuScrLoader_Queuing = 5,
	eMenuScrLoader_Deactivating = 6,
	eMenuScrLoader_Error = 7
};

struct IMenuScreenLoader : IInterface {
	IMenuScreenLoader& operator=();
	IMenuScreenLoader();
	IMenuScreenLoader();
	/* vtable[1] */ virtual IMenuScreenLoader(IMenuScreenLoader*, int, void);
	/* vtable[2] */ virtual EMenuScrLoaderReturn LoadMaterials();
	/* vtable[3] */ virtual void UnloadMaterials();
	/* vtable[4] */ virtual bool IsMaterialsLoaded();
	/* vtable[5] */ virtual uint8 GetContainerID();
	/* vtable[6] */ virtual bool AreYouDoneYet();
};

extern __vtbl_ptr_type CMenuScreenLoader::ITask virtual table[4];
extern __vtbl_ptr_type CMenuScreenLoader virtual table[8];
extern CSingleton<CMenuScreenLoader,ESingletonType_MenuScreenLoader,ECageType_End> singlerton_menuScreenLoader;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CMenuScreenLoader::~CMenuScreenLoader(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CMenuScreenLoader, IMenuScreenLoader>::Create();
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Menu_CMenuScreenLoader.cppeBaaaa();

#endif // PROJECTS_DRIVER4_MENU_CMENUSCREENLOADER_H
