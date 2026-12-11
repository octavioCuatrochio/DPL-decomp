// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_C3RDPERSONCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_C3RDPERSONCAMERA_H

struct ICharacterCamera : ICamera {
	ICharacterCamera& operator=();
	ICharacterCamera();
	ICharacterCamera();
	/* vtable[1] */ virtual ICharacterCamera(ICharacterCamera*, int, void);
	/* vtable[5] */ virtual ICharacterCamera* Initialise();
};

struct CContainedNonHamsterObject<CCameraCollision> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,144> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<CCameraCollision>*, int, void);
	CCameraCollision& GetReference();
	CCameraCollision& GetReference();
	CCameraCollision& operator*();
	CCameraCollision& operator*();
	CCameraCollision* operator->();
	CCameraCollision* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<CCameraCollision>& operator=();
};

extern __vtbl_ptr_type C3rdPersonCamera virtual table[7];
extern CFactory<C3rdPersonCamera,EFactoryType_Camera_Character_3rdPerson,ECageType_Cameras> factory_camera_character_3rdPerson;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void C3rdPersonCamera::~C3rdPersonCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<C3rdPersonCamera, ICharacterCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_C3rdPersonCamera.cppFNaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_C3RDPERSONCAMERA_H
