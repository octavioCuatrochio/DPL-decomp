// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_THRILLCAM_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_THRILLCAM_H

struct ICamera : IInterface {
	ICamera& operator=();
	ICamera();
	ICamera();
	/* vtable[1] */ virtual ICamera(ICamera*, int, void);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

ICamera* camera::CreateThrillCam(CAutoPtr<const IVehicle,int> piVehicle, float fZoom, float fBlur, float fSpeedMultiplier, float fVerticalOffset);
ICamera* camera::CreateCharacterThrillCam(CAutoPtr<const ICharacter,int> piCharacter, float fZoom, float fBlur, float fSpeedMultiplier, float fVerticalOffset);

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_THRILLCAM_H
