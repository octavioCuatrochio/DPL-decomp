// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_MENUMOVIE_H
#define PROJECTS_DRIVER4_MENU_MENUMOVIE_H

typedef struct {
	uint32 currentFrame;
	float videoWidth;
	float videoHeight;
	float textureWidth;
	float textureHeight;
	float uFactor;
	float vFactor;
	PI_MATERIAL_HANDLE materialHandle;
} SMovieDetails;

extern __vtbl_ptr_type CMenuMovie virtual table[8];
extern CSingleton<CMenuMovie,ESingletonType_MenuMovie,ECageType_End> singleton_MenuMovie;
extern CFactory<CMenuMovieReleaser,EFactoryType_MenuMovieReleaser,ECageType_End> factory_MenuMovieReleaser;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CMenuMovieReleaser virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];

void CMenuMovie::~CMenuMovie(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CMenuMovie, IMenuMovie>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CMenuMovieReleaser, ITask>::Create();
void CMenuMovieReleaser::~CMenuMovieReleaser(int __in_chrg);
void void hamster::SHamsterDelete::operator()<CMovie>(CMovie *pPointer);
void void hamster::DeleteSingletonObjectVar<IMenuMovie>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuMovie.cppDqaaaa();

#endif // PROJECTS_DRIVER4_MENU_MENUMOVIE_H
