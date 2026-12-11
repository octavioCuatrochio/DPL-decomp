// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CAMERAMOVING_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CAMERAMOVING_H

struct IInputMap : IInterface {
	IInputMap& operator=();
	IInputMap();
	IInputMap();
	/* vtable[1] */ virtual IInputMap(IInputMap*, int, void);
	/* vtable[2] */ virtual bool IsPressed();
	/* vtable[3] */ virtual bool WasPressed();
	bool JustPressed();
	bool JustReleased();
	bool JustChanged();
	/* vtable[4] */ virtual float GetValue();
	/* vtable[5] */ virtual GAMEPAD_ID GetPadID();
	/* vtable[6] */ virtual void Step();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void camera::MoveCameraWithSpeed(MAm4 &rmatCamera, IInputMap *piInputMap, float fSpeed, float fRotationSpeed, float fSecondSpeedMultiplier);
void camera::MoveCamera(MAm4 &rmatCamera, IInputMap *piInputMap, float fSecondSpeedMultiplier);
void camera::MoveCameraHeightRelativeSpeed(MAm4 &rmatCamera, IInputMap *piInputMap, float fSecondSpeedMultiplier);

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CAMERAMOVING_H
