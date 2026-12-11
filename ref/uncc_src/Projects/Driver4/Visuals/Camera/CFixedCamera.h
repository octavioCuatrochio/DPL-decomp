// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CFIXEDCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CFIXEDCAMERA_H

extern __vtbl_ptr_type CFixedCamera virtual table[6];
extern CFactory<CFixedCamera,EFactoryType_Camera_Fixed,ECageType_Cameras> g_cFixedCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CFixedCamera::~CFixedCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CFixedCamera, CFixedCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFixedCamera.cpp8Aaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CFIXEDCAMERA_H
