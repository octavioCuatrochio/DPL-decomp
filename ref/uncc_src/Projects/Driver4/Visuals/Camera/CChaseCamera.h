// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CCHASECAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CCHASECAMERA_H

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,144> {
	type x[9];
};

struct CChaseCamera {
private:
	MAm4 m_matCurrentMatrix;
	MAm4 m_matPreviousMatrix;
	SChaseCameraSettings m_settings;
	
public:
	CChaseCamera& operator=();
	CChaseCamera();
	CChaseCamera();
	void Step(MAv4ref new_position, MAv4ref new_heading);
	void Set();
	MAm4& GetMatrix();
	SChaseCameraSettings GetSettings();
private:
	void SetupCurrentCameraMatrix(MAv4ref position, MAv4ref heading_in);
	static void ApplyPitchLimit(/* parameters unknown */);
};

struct CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<MAv4> > {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,48> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<MAv4> >*, int, void);
	CCatchUp<MAv4>& GetReference();
	CCatchUp<MAv4>& GetReference();
	CCatchUp<MAv4>& operator*();
	CCatchUp<MAv4>& operator*();
	CCatchUp<MAv4>* operator->();
	CCatchUp<MAv4>* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<MAv4> >& operator=();
};

extern __vtbl_ptr_type CChaseCamera_WithOffset virtual table[7];
extern CFactory<CChaseCamera_WithOffset,EFactoryType_Camera_Chase,ECageType_Cameras> factory_ChaseCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CChaseCamera_WithOffset::~CChaseCamera_WithOffset(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CChaseCamera_WithOffset, IChaseCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CChaseCamera.cppvNaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CCHASECAMERA_H
