// STATUS: PORTED untested: 0x276cf8(PS2 CreateObject loops in emulator) | untested asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Simulation/VehicleAcquisition/vehicleAcquisition.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/VehicleAcquisition/vehicleAcquisition.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x276900 VehicleAcquisitionClass::acquirableVehicleManagerVehicle
struct CAutoPtr_IVehicle_int_ VehicleAcquisitionClass::acquirableVehicleManagerVehicle(unsigned int index) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int subIndex;
	// unsigned int AIManagerNumberOfVehicles;
	// unsigned int missionNumberOfVehicles;
	// unsigned int felonyNumberOfVehicles;
	unsigned int AIManagerNumberOfVehicles = AIManagerAcquirableVehicleManagerNumberOfVehicles();
	if (index < AIManagerNumberOfVehicles) {
		return AIManagerAcquirableVehicleManagerVehicle(index);
	}
	unsigned int subIndex = index - AIManagerNumberOfVehicles;
	LifeAcquirableVehicleManagerAutoPtrClass life = lifeAcquirableVehicleManagerGetSingleton();
	unsigned int missionNumberOfVehicles = life->acquirableVehicleManagerNumberOfVehicles();
	if (subIndex < missionNumberOfVehicles) {
		life = lifeAcquirableVehicleManagerGetSingleton();
		return life->acquirableVehicleManagerVehicle(subIndex);
	}
	subIndex -= missionNumberOfVehicles;
	AIFelonySystemFelonyManagerClass *felony = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	unsigned int felonyNumberOfVehicles = felony->acquirableVehicleManagerNumberOfVehicles();
	if (subIndex < felonyNumberOfVehicles) {
		felony = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
		return felony->acquirableVehicleManagerVehicle(subIndex);
	}
	subIndex -= felonyNumberOfVehicles;
	if (subIndex < GetNumberofAquirableNetworkVehicles()) {
		return GetAquirableNetworkVehicle(subIndex);
	}
	CAutoPtr_IVehicle_int_ none;
	none.m_pPointer = nullptr;
	return none;
}

// 0x276b38 VehicleAcquisitionClass::acquirableVehicleManagerNumberOfVehicles
unsigned int VehicleAcquisitionClass::acquirableVehicleManagerNumberOfVehicles() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int returnValue;
	unsigned int returnValue = AIManagerAcquirableVehicleManagerNumberOfVehicles();
	LifeAcquirableVehicleManagerAutoPtrClass life = lifeAcquirableVehicleManagerGetSingleton();
	returnValue += life->acquirableVehicleManagerNumberOfVehicles();
	returnValue += ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->acquirableVehicleManagerNumberOfVehicles();
	return returnValue + GetNumberofAquirableNetworkVehicles();
}

// 0x276ba8 VehicleAcquisitionClass::acquirableVehicleManagerMaximumDistance
float VehicleAcquisitionClass::acquirableVehicleManagerMaximumDistance() {
	// locals in the PS2 build (incl. inlined callees):
	// float maximumDistance;
	// float managerMaximumDistance;
  LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerGetSingleton2;
  float fVar2;
  float fVar3;
  
  fVar2 = AcquirableVehicleManager__defaultMaximumDistance();
  fVar3 = AIManagerAcquirableVehicleManagerMaximumDistance();
  fVar3 = BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < fVar3) | BITCAST(int,fVar3) * (uint)(fVar2 >= fVar3));
  lifeAcquirableVehicleManagerGetSingleton2 = lifeAcquirableVehicleManagerGetSingleton();
  fVar2 = BITCAST(float,(lifeAcquirableVehicleManagerGetSingleton2)->acquirableVehicleManagerMaximumDistance());
  fVar3 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar3 < fVar2) | BITCAST(int,fVar2) * (uint)(fVar3 >= fVar2));
  fVar2 = BITCAST(float,((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[ESingletonType_FelonyManager]))->acquirableVehicleManagerMaximumDistance());
  return BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar3 < fVar2) | BITCAST(int,fVar2) * (uint)(fVar3 >= fVar2));
}

// 0x276c18 VehicleAcquisitionClass::acquirableVehicleManagerBorrowVehicle
void VehicleAcquisitionClass::acquirableVehicleManagerBorrowVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
  LifeAcquirableVehicleManagerAutoPtrClass pIVar1;
  
  AIManagerAcquirableVehicleManagerBorrowVehicle(vehicleAutoPtr);
  pIVar1 = lifeAcquirableVehicleManagerGetSingleton();
  (pIVar1)->acquirableVehicleManagerBorrowVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)});
  ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->acquirableVehicleManagerBorrowVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)})
  ;
  return;
}

// 0x276c80 VehicleAcquisitionClass::acquirableVehicleManagerReturnVehicle
void VehicleAcquisitionClass::acquirableVehicleManagerReturnVehicle(struct CAutoPtr_IVehicle_int_ &vehicleAutoPtr) {
	auto *vehicleAutoPtr__p = &vehicleAutoPtr;
  LifeAcquirableVehicleManagerAutoPtrClass pIVar1;
  
  AIManagerAcquirableVehicleManagerReturnVehicle(*vehicleAutoPtr__p);
  pIVar1 = lifeAcquirableVehicleManagerGetSingleton();
  (pIVar1)->acquirableVehicleManagerReturnVehicle(*(vehicleAutoPtr__p));
  ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->acquirableVehicleManagerReturnVehicle(*(vehicleAutoPtr__p));
  return;
}

// 0x276ce8 vehicleAcquisitionGetSingleton
VehicleAcquisitionAutoPtrClass vehicleAcquisitionGetSingleton() {
  return (VehicleAcquisitionAutoPtrClass)(_7hamster_g_aSingletons[0x6e]);
}

// 0x276cf8 vehicleAcquisitionNew
VehicleAcquisitionAutoPtrClass vehicleAcquisitionNew() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  _7hamster_g_aSingletons[0x6e] = hamster__CreateObject(ESingletonType_vehicleAcquisition);
  return (VehicleAcquisitionAutoPtrClass)(_7hamster_g_aSingletons[0x6e]);
}

// 0x276d20 vehicleAcquisitionDelete
void vehicleAcquisitionDelete(VehicleAcquisitionAutoPtrClass &vehicleAcquisitionAutoPtr) {
  vehicleAcquisitionAutoPtr = (VehicleAcquisitionAutoPtrClass)0x0;
  void_hamster__DeleteSingletonObjectVar_VehicleAcquisitionClass_(ESingletonType_vehicleAcquisition);
  return;
}

