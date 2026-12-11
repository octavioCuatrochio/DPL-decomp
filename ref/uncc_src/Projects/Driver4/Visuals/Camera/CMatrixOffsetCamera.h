// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CMATRIXOFFSETCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CMATRIXOFFSETCAMERA_H

struct IGetMatrix : IGetPosition {
	IGetMatrix& operator=();
	IGetMatrix();
	IGetMatrix();
	/* vtable[1] */ virtual IGetMatrix(IGetMatrix*, int, void);
	/* vtable[4] */ virtual MAm4 GetMatrix();
};

extern __vtbl_ptr_type CMatrixOffsetCamera virtual table[8];
extern CFactory<CMatrixOffsetCamera,EFactoryType_Camera_MatrixOffset,ECageType_Cameras> g_cMatrixOffsetCamera;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CMatrixOffsetCamera::~CMatrixOffsetCamera(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CMatrixOffsetCamera, IMatrixOffsetCamera, 25>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CMatrixOffsetCamera.cppquaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CMATRIXOFFSETCAMERA_H
