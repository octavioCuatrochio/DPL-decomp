// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CBONNETCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CBONNETCAMERA_H

struct IRegisterInputMap : IInputMap {
	IRegisterInputMap& operator=();
	IRegisterInputMap();
	IRegisterInputMap();
	/* vtable[1] */ virtual IRegisterInputMap(IRegisterInputMap*, int, void);
	/* vtable[7] */ virtual void Initialise();
	/* vtable[8] */ virtual void RegisterInputAction();
	/* vtable[9] */ virtual void RegisterInputAction();
	/* vtable[10] */ virtual void RegisterInputAction();
	/* vtable[11] */ virtual void RegisterInputAction();
	/* vtable[12] */ virtual void RegisterAction();
	/* vtable[13] */ virtual void SetManager();
};

struct CContainedNonHamsterObject<CLookAround> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,20> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<CLookAround>*, int, void);
	CLookAround& GetReference();
	CLookAround& GetReference();
	CLookAround& operator*();
	CLookAround& operator*();
	CLookAround* operator->();
	CLookAround* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<CLookAround>& operator=();
};

extern float g_fTest;
extern float g_fExpand;
extern __vtbl_ptr_type CBonnetCamera virtual table[6];
extern CFactory<CBonnetCamera,EFactoryType_Camera_Bonnet,ECageType_Cameras> factory_bonnetCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CBonnetCamera::~CBonnetCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CBonnetCamera, CBonnetCamera, 25>::Create();
void void hamster::SHamsterDelete::operator()<IRegisterInputMap>(IRegisterInputMap *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CBonnetCamera.cpp4Caaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CBONNETCAMERA_H
