// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CTHRILLCAMTM_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CTHRILLCAMTM_H

extern __vtbl_ptr_type CThrillCamTM virtual table[10];
extern CFactory<CThrillCamTM,EFactoryType_ThrillCamTM,ECageType_Cameras> g_cThrillCamTM;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CThrillCamTM::~CThrillCamTM(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CThrillCamTM, IThrillCamTM, 25>::Create();
void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CThrillCamTM.cppTAaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CTHRILLCAMTM_H
