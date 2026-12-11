// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CVEHICLECHASECAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CVEHICLECHASECAMERA_H

struct SChaseCameraSettings {
	MAreal fDistance;
	MAreal fHeight;
	MAreal fLookAtOffset;
	MAreal fIgnoreRadius;
};

struct IVehicleObserver : IInterface {
	IVehicleObserver& operator=();
	IVehicleObserver();
	IVehicleObserver();
	/* vtable[1] */ virtual IVehicleObserver(IVehicleObserver*, int, void);
	/* vtable[2] */ virtual void Notify();
};

struct Temporary_CChaseCameraSettings {
private:
	CAutoPtr<IVehicle,int> m_piVehicle;
	SChaseCameraSettings defaultSettings;
	
public:
	Temporary_CChaseCameraSettings& operator=();
	Temporary_CChaseCameraSettings();
	Temporary_CChaseCameraSettings();
	void RegisterObserver();
	void UnregisterObserver();
	void Step();
	CAutoPtr<const IMovingObject,int> GetInterest();
	SChaseCameraSettings& GetSettings(CAutoPtr<IVehicle,int> piVehicle);
private:
	static SChaseCameraSettings GetSettings(/* parameters unknown */);
};

struct CVehicleChaseCamera : IVehicleObserver {
private:
	CAutoPtr<IVehicle,int> m_piInterest;
	MAv4 m_heading;
	MAv4 m_headingLastValid;
	Temporary_CChaseCameraSettings m_settings;
	SChaseCameraSettings m_oldSettings;
	unsigned int m_nBlend;
	CChaseCamera m_camera;
	MAreal prev_accel;
	MAv4 prev_pos;
	MAreal prev_speed;
	MAv4 prev_vel;
public:
	MAreal m_FOVAdjust;
	
	CVehicleChaseCamera& operator=();
	CVehicleChaseCamera(CAutoPtr<IVehicle,int> piInterest);
	/* vtable[1] */ virtual CVehicleChaseCamera(CVehicleChaseCamera*, int, void);
	CVehicleChaseCamera();
	void Step();
	void SetHeading(MAv4ref heading);
	float GetInterestDistance();
	CAutoPtr<const IVehicle,int> GetInterest();
	CAutoPtr<IVehicle,int> GetNonConstInterest();
	MAm4& GetMatrix();
	SChaseCameraSettings GetSettings();
	MAreal GetFOVAdjust();
	MAreal GetPOIAdjust();
	/* vtable[2] */ virtual void Notify();
private:
	void UpdatePreviousVelocity();
};

extern __vtbl_ptr_type CVehicleChaseCamera virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CVehicleChaseCamera::~CVehicleChaseCamera(int __in_chrg);

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CVEHICLECHASECAMERA_H
