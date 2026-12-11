// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CARSPECIFICATIONCAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CARSPECIFICATIONCAMERA_H

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

ICamera* camera::CreateCarSpecificationCamera(CAutoPtr<const IVehicle,int> piVehicle, EFXType camera_type);

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CARSPECIFICATIONCAMERA_H
