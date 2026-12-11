// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CTRACKINGCHARACTERCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CTRACKINGCHARACTERCAMERA_H

extern __vtbl_ptr_type CTrackingCharacterCamera virtual table[6];
extern CFactory<CTrackingCharacterCamera,EFactoryType_Camera_Tracking_Character,ECageType_Cameras> factory_TrackingCharacterCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CTrackingCharacterCamera::~CTrackingCharacterCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CTrackingCharacterCamera, CTrackingCharacterCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CTrackingCharacterCamera.cppEyaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CTRACKINGCHARACTERCAMERA_H
