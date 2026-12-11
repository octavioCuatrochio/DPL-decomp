// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/network/cNetworkVehicleWrapper.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/network/cNetworkVehicleWrapper.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x305cf8 cNetworkVehicleTransmitterWrapperMaster::NotifyControls
void cNetworkVehicleTransmitterWrapperMaster::NotifyControls(struct SVehicleManipulationPacket &pkt) {
  uint uVar1;
  uint uVar2;
  bool bVar3;
  MAreal fSteerValue2;
  MAreal fBurnout2;
  MAreal fHornVolume2;
  MAreal fLeanFB2;
  bool bNitro2;
  bool bAction12;
  bool bBrakeIsPressed2;
  
  if (0.06666667f <= (this->m_controlstimer).m_timer) {
    return;
  }
  bVar3 = false;
  if (ABS(pkt.fThrust - (this->m_cachepacket).fThrust) < 0.0625f) {
    if (0.0625f <= ABS(pkt.fSteerValue - (this->m_cachepacket).fSteerValue)) {
      bVar3 = true;
      goto LAB_00305df4;
    }
    bVar3 = true;
    if (((0.0625f <= ABS(pkt.fBurnout - (this->m_cachepacket).fBurnout)) || (0.0625f <= ABS(pkt.fLeanFB - (this->m_cachepacket).fLeanFB))) || (0.0625f <= ABS(pkt.fHornVolume - (this->m_cachepacket).fHornVolume))) goto LAB_00305df4;
    AP_LNSET<0,1>(uVar1, pkt.bHandbrake);
    AP_LNSET<1,1>(uVar1, pkt.bNitro);
    AP_LNSET<2,1>(uVar1, pkt.bAction1);
    AP_LNSET<3,1>(uVar1, pkt.bBrakeIsPressed);
    AP_LNSET<0,1>(uVar2, (this->m_cachepacket).bHandbrake);
    AP_LNSET<1,1>(uVar2, (this->m_cachepacket).bNitro);
    AP_LNSET<2,1>(uVar2, (this->m_cachepacket).bAction1);
    AP_LNSET<3,1>(uVar2, (this->m_cachepacket).bBrakeIsPressed);
    bVar3 = ((uVar2 ^ uVar1) & 0xff0000ff) == 0;
  }
  bVar3 = (bool)(bVar3 ^ 1);
LAB_00305df4:
  if (bVar3) {
    fSteerValue2 = pkt.fSteerValue;
    fBurnout2 = pkt.fBurnout;
    fHornVolume2 = pkt.fHornVolume;
    fLeanFB2 = pkt.fLeanFB;
    bVar3 = pkt.bHandbrake;
    bNitro2 = pkt.bNitro;
    bAction12 = pkt.bAction1;
    bBrakeIsPressed2 = pkt.bBrakeIsPressed;
    (this->m_cachepacket).fThrust = pkt.fThrust;
    (this->m_cachepacket).fSteerValue = fSteerValue2;
    (this->m_cachepacket).fBurnout = fBurnout2;
    (this->m_cachepacket).fHornVolume = fHornVolume2;
    (this->m_cachepacket).fLeanFB = fLeanFB2;
    (this->m_cachepacket).bHandbrake = bVar3;
    (this->m_cachepacket).bNitro = bNitro2;
    (this->m_cachepacket).bAction1 = bAction12;
    (this->m_cachepacket).bBrakeIsPressed = bBrakeIsPressed2;
  }
  return;
}

// 0x305e68 cNetworkVehicleTransmitterWrapper::NotifyControls
void cNetworkVehicleTransmitterWrapper::NotifyControls(struct SVehicleManipulationPacket &pkt) {
	auto *pkt__p = &pkt;
  if (this->m_role == eMaster) {
    ((cNetworkVehicleTransmitterWrapperMaster *)((cNetworkVehicleTransmitterWrapperMaster *)this))->cNetworkVehicleTransmitterWrapperMaster::NotifyControls(*(pkt__p));
  }
  return;
}

// 0x305e90 cNetworkVehicleTransmitterWrapper::NotifyVehicleDamage
void cNetworkVehicleTransmitterWrapper::NotifyVehicleDamage(float idbar) {
	// locals in the PS2 build (incl. inlined callees):
	// float idbar;
  if ((this->m_role == eMaster) && (idbar != BITCAST(float,this[0x57].m_role))) {
    this[0x57].m_role = BITCAST(eNetworkRole,idbar);
  }
  return;
}

// 0x305eb8 cNetworkVehicleTransmitterWrapper::NotifyPanelDamage
void cNetworkVehicleTransmitterWrapper::NotifyPanelDamage(struct sPanelDamage &msg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sPanelDamage &msg;
  int dpid2;
  uint64_t uVar2;
  
  if (this->m_role == eMaster) {
    dpid2 = msg.dpid;
    uVar2 = *(uint64_t *)&(msg.data).state;
    *(uint64_t *)(this + dpid2 * 4 + 7) = *(uint64_t *)(msg.data).damage;
    *(uint64_t *)(this + dpid2 * 4 + 9) = uVar2;
  }
  return;
}

// 0x305ef8 cNetworkVehicleTransmitterWrapper::NotifyCriticalStrike
void cNetworkVehicleTransmitterWrapper::NotifyCriticalStrike(float fuse) {
  return;
}

