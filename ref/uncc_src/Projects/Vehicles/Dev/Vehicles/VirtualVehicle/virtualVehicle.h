// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_VIRTUALVEHICLE_VIRTUALVEHICLE_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_VIRTUALVEHICLE_VIRTUALVEHICLE_H

struct sLight {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

extern cBatchLinearMorphInstance &VirtualVehicle::batcher;
extern sLight *VirtualVehicle::pLightsBuffer;
extern MAm4 VirtualVehicle::mcam;
extern unsigned char VirtualVehicle::batchmem[4720];
extern unsigned char VirtualVehicle::lightsmem[2048];
extern MAreal VirtualVehicle::fova;
extern MAreal VirtualVehicle::cfova;
extern MAreal VirtualVehicle::cfova2;
extern bool VirtualVehicle::roomzeroisvisible;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void VirtualVehicle::BeginDrawingVVs(CAutoPtr<IViewport,int> piVP);
void VirtualVehicle::draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &worldTransformationMatrix, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, int tint, ePartSubType *pLights, sLight *pIllumination);
void VirtualVehicle::EndDrawingVVs();
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_VirtualVehicle_virtualVehicle.cppTDaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_VIRTUALVEHICLE_VIRTUALVEHICLE_H
