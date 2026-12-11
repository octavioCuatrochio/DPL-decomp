// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_FILESYSTEM_SOURCE_FILESYSTEM_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_FILESYSTEM_SOURCE_FILESYSTEM_H

typedef unsigned int u_int;
typedef unsigned char u_char;

struct IFileSystem : IInterface {
	IFileSystem& operator=();
	IFileSystem();
	IFileSystem();
	/* vtable[1] */ virtual IFileSystem(IFileSystem*, int, void);
	/* vtable[2] */ virtual bool Initialise();
	/* vtable[3] */ virtual void Release();
	/* vtable[4] */ virtual uint32 GetSectorSize();
	/* vtable[5] */ virtual bool IsBusy();
};

extern __vtbl_ptr_type CFilePS2 virtual table[12];
extern __vtbl_ptr_type CFileSystemPS2 virtual table[7];
extern CFactory<CFilePS2,EFactoryType_File,ECageType_Files> factory_FilePS2;
extern CSingleton<CFileSystemPS2,ESingletonType_FileSystem,ECageType_End> singleton_FileSystemPS2;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern sceCdRMode CFilePS2::rMode;
extern __vtbl_ptr_type IInterface virtual table[3];

void CFilePS2::~CFilePS2(int __in_chrg);
void CFileSystemPS2::~CFileSystemPS2(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CFilePS2, IFile, 0>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CFileSystemPS2, IFileSystem>::Create();
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_FileSystem_Source_FileSystem.cppyxaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_FILESYSTEM_SOURCE_FILESYSTEM_H
