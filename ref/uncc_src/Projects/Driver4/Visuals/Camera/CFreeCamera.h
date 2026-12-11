// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CFREECAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CFREECAMERA_H

extern __vtbl_ptr_type CFreeCamera virtual table[7];
extern CFactory<CFreeCamera,EFactoryType_Camera_Free,ECageType_Cameras> factory_FreeCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CFreeCamera::~CFreeCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CFreeCamera, IFreeCamera, 25>::Create();
void void hamster::SHamsterDelete::operator()<IInputMap>(IInputMap *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFreeCamera.cppYpaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CFREECAMERA_H
