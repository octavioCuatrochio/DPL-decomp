// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CDEADPLAYERCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CDEADPLAYERCAMERA_H

extern int wipe::deathwipe::static_instancecount;
extern bool CDeadPlayerCamera_bAllowStep;
extern float CDeadPlayerCamera_fSpeed;
extern float CDeadPlayerCamera_fMotionBlur;
extern __vtbl_ptr_type CDeadPlayerCamera virtual table[7];
extern __vtbl_ptr_type wipe::deathwipe virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CDeadPlayerCamera,EFactoryType_Camera_Character_Dead_Player,ECageType_Cameras> factory_camera_character_dead_player;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

deathwipe* hamster::CManualPtrImpl::ptr<wipe::deathwipe>::type CWipeManager::AddWipe<wipe::deathwipe>(deathwipe &val, EAddWipe eAddType, bool bSpeedDependent);
void wipe::deathwipe::~deathwipe(int __in_chrg);
void CDeadPlayerCamera::~CDeadPlayerCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CDeadPlayerCamera, ICharacterCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CDeadPlayerCamera.cppxEaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CDEADPLAYERCAMERA_H
