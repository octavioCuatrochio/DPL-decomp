// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CFPSCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CFPSCAMERA_H

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CFPSCamera virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern MAv4 g_previousCameraPosition;
extern MAv4 g_backOfTruckCursorPosition;
extern CFactory<CFPSCamera,EFactoryType_Camera_FPS,ECageType_End> factory_FPSCamera;
extern bool g_drawBackOfTruckCursor;
extern float g_truckCharacterPitch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CFPSCamera::~CFPSCamera(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void hamster::SHamsterDelete::operator()<IRegisterInputMap>(IRegisterInputMap *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CFPSCamera, IFPSCamera>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFPSCamera.cppjDaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CFPSCAMERA_H
