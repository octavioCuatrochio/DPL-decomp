// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CTRACKINGCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CTRACKINGCAMERA_H

struct ILodHint : IInterface {
	ILodHint& operator=();
	ILodHint();
	ILodHint();
	/* vtable[1] */ virtual ILodHint(ILodHint*, int, void);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[3] */ virtual void SetLodHint();
};

struct CAutoPtr<const ILodHint,int> {
	ILodHint *m_pPointer;
	
	CAutoPtr<const ILodHint,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const ILodHint,int>& operator=();
	ILodHint* operator->();
	ILodHint* operator ILodHint *();
	bool operator<();
};

struct CAutoPtr<const IGetPosition,int> {
	IGetPosition *m_pPointer;
	
	CAutoPtr<const IGetPosition,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IGetPosition,int>& operator=();
	IGetPosition* operator->();
	IGetPosition* operator IGetPosition *();
	bool operator<();
};

extern __vtbl_ptr_type CTrackingCamera virtual table[6];
extern CFactory<CTrackingCamera,EFactoryType_Camera_Tracking,ECageType_Cameras> factory_TrackingCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CTrackingCamera::~CTrackingCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CTrackingCamera, CTrackingCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CTrackingCamera.cpprDaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CTRACKINGCAMERA_H
