// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Vehicles/Dev/Vehicles/IVehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/IVehicle.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x3b3728 VEHICLE_SOUND_DATA2::VEHICLE_SOUND_DATA2
VEHICLE_SOUND_DATA2::VEHICLE_SOUND_DATA2() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// PS2 asm: the two 8-entry arrays are cleared in one loop (fSuspensionCompressions[i], iSurfaceTypes[i]),
	// 8 iterations (the PS2 bound is &fSlidingDoorFraction; both arrays are 8 long)
	// v4Position = (0, 0, 0, 1) and v4Velocity = (0, 0, 0, 0) as four float lanes (lane 0 first)
	const float position[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	memcpy(&this->v4Position.m_Vector, position, sizeof(position));
	this->v4Velocity.m_Vector = 0;
	this->fWaterImpact = 0.0f;
	this->panelclose = PST_INVALID;
	this->fRPM = 0.0f;
	this->fLoad = 0.0f;
	this->fBraking = 0.0f;
	this->fSpeed = 0.0f;
	this->fHornVolume = 0.0f;
	this->fSlidingDoorFraction = 0.0f;
	this->fCargoBayDoorFraction = 0.0f;
	this->fHornPitch = 0.0f;
	this->bEngineRunning = false;
	this->bReversing = false;
	this->bRequiresNoSound = false;
	this->bWindowShatter = false;
	this->bWindowFrost = false;
	this->bCarDead = false;
	this->bSirenOn = false;
	this->bEngineOverheat = false;
	this->fEngineFire = 0.0f;
	this->fWake = 0.0f;
	// wheeldamage: 8 entries, PS2 counts 7 down to -1
	for (int i = 0; i < 8; ++i) {
		this->wheeldamage[i].blowntyre = false;
		this->wheeldamage[i].wheeloff = false;
	}
	this->bNitro = false;
	this->fSkidding[0] = 0.0f;
	this->fSkidding[1] = 0.0f;
	for (int i = 0; i < 8; ++i) {
		this->fSuspensionCompressions[i] = 0.0f;
		this->iSurfaceTypes[i] = 0;
	}
}

// 0x3cc2f0 IVehicle::~IVehicle
IVehicle::~IVehicle() {


  return;
}

// 0x3cc348 IVehicle::IVehicle
IVehicle::IVehicle() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3cc3d8 IVehicle::GetNetworkWrapper
struct cNetworkVehicleTransmitterWrapper *IVehicle::GetNetworkWrapper() {
  return nullptr;
}

// 0x3cc3e0 IVehicle::SendManipulationPacketInternal
void IVehicle::SendManipulationPacketInternal(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cc3e8 IVehicle::VehicleIsInsideTrailer
bool IVehicle::VehicleIsInsideTrailer(struct CAutoPtr_const_IVehicle_int_ unused0) {
  return false;
}

// 0x3cc3f0 IVehicle::GetCargoBayDoorsOpenFraction
MAreal IVehicle::GetCargoBayDoorsOpenFraction() {
  return 0.0f;
}

// 0x3cc400 IVehicle::GetSlidingDoorsOpenFraction
MAreal IVehicle::GetSlidingDoorsOpenFraction() {
  return 0.0f;
}

// 0x3cc410 IVehicle::GetCargoCrateWorldMatrix
void IVehicle::GetCargoCrateWorldMatrix(struct MAm4 &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cc418 IVehicle::LoadCargoCrate
void IVehicle::LoadCargoCrate(bool unused0) {
  return;
}

// 0x3cc420 IVehicle::SetCargoCrateTint
void IVehicle::SetCargoCrateTint(struct MAv4 &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cc428 IVehicle::TruckHookup
void IVehicle::TruckHookup(struct CAutoPtr_IVehicle_int_ unused0) {
  return;
}

// 0x3cc430 IVehicle::TruckUnHook
void IVehicle::TruckUnHook() {
  return;
}

// 0x3cc438 IVehicle::SendCraneManipulationPacket
void IVehicle::SendCraneManipulationPacket(SCraneManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cc440 IVehicle::SendTankManipulationPacket
void IVehicle::SendTankManipulationPacket(struct STankManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cf9b0 IVehicle::MakeStatic
bool IVehicle::MakeStatic() {
  bool setPhysicsState;
  
  setPhysicsState = (this)->SetPhysicsState(eStatic);
  return setPhysicsState;
}

// 0x3cf9e0 IVehicle::MakeDynamic
bool IVehicle::MakeDynamic() {
  bool setPhysicsState;
  
  setPhysicsState = (this)->SetPhysicsState(eDynamic);
  return setPhysicsState;
}

// 0x3cfa10 IVehicle::MakeInfiniteMass
bool IVehicle::MakeInfiniteMass() {
  bool setPhysicsState;
  
  setPhysicsState = (this)->SetPhysicsState(eInfiniteMass);
  return setPhysicsState;
}

// 0x3cfa40 IVehicle::GetPassenger
struct CAutoPtr_ICharacter_int_ IVehicle::GetPassenger(EVehicleDoor passengerDoor) {
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((ICharacter *)0x0)};
}

// 0x3cfa48 IVehicle::IncPhysicalChildren
bool IVehicle::IncPhysicalChildren() {
  return false;
}

// 0x3cfa50 IVehicle::DecPhysicalChildren
void IVehicle::DecPhysicalChildren() {
  return;
}

// 0x3cfa58 IVehicle::GetDefaultMutableCollisionShape
struct cMutableCollisionShape *IVehicle::GetDefaultMutableCollisionShape() {
  return nullptr;
}

// 0x3cfa60 IVehicle::SwapCollisionShape
void IVehicle::SwapCollisionShape(struct cMutableCollisionShape *unused0) {
  return;
}

// 0x3cfa68 IVehicle::ResetCollisionShape
void IVehicle::ResetCollisionShape() {
  return;
}

// 0x3cfa70 IVehicle::GetCollisionShape
struct cMutableCollisionShape *IVehicle::GetCollisionShape() {
  return nullptr;
}

// 0x3cfa78 IVehicle::ReleaseRTModel
bool IVehicle::ReleaseRTModel(struct MAv4 &unused0) {
	auto *param_2 = &unused0;
  return false;
}

// 0x3cfa80 IVehicle::NumRTModelsHeld
uint IVehicle::NumRTModelsHeld() {
  return 0;
}

// 0x3cfa88 IVehicle::BulletHolder
void *IVehicle::BulletHolder() {
  return 0;
}

// 0x3cfa90 IVehicle::BulletsHeld
uint IVehicle::BulletsHeld() {
  return 0;
}

// 0x3cfa98 IVehicle::ReleaseBulletHolder
void IVehicle::ReleaseBulletHolder() {
  return;
}

// 0x3cfaa0 IVehicle::ReleaseDamageSectionHolder
bool IVehicle::ReleaseDamageSectionHolder() {
  return false;
}

// 0x3cfaa8 IVehicle::ReleaseMovingPartHolder
bool IVehicle::ReleaseMovingPartHolder() {
  return false;
}

// 0x3cfab0 IVehicle::ReleaseAnimatingPanelManager
bool IVehicle::ReleaseAnimatingPanelManager() {
  return false;
}

// 0x3cfab8 IVehicle::ReleaseCollisionShape
bool IVehicle::ReleaseCollisionShape() {
  return false;
}

// 0x3cfac0 IVehicle::DissolveMulti
bool IVehicle::DissolveMulti(bool bkeepallparts) {
  return false;
}

// 0x3cfac8 IVehicle::GetMulti
PHmulti *IVehicle::GetMulti() {
  return nullptr;
}

// 0x3cfad0 IVehicle::GetPhysicsObjects
uint IVehicle::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
  return 0;
}

// 0x3cfad8 IVehicle::SetOverrideIVehicle
void IVehicle::SetOverrideIVehicle(struct CAutoPtr_IVehicle_int_ unused0) {
  return;
}

// 0x3cfae0 IVehicle::GetBoundingBoxHack
bool IVehicle::GetBoundingBoxHack(struct MAv4 &hack) {
  return false;
}

// 0x3cfae8 IVehicle::SaveCreationDataInternal
void IVehicle::SaveCreationDataInternal(void *unused0) {
  return;
}

// 0x3cfaf0 IVehicle::GetCreationDataSize
size_t IVehicle::GetCreationDataSize() {
  return 0;
}

// 0x3cfaf8 IVehicle::GetCreationDataVersion
uint32 IVehicle::GetCreationDataVersion() {
  return 0;
}

// 0x3cfb00 IVehicle::QueryVehicleDamageInternal
MAreal IVehicle::QueryVehicleDamageInternal() {
  return 0.0f;
}

