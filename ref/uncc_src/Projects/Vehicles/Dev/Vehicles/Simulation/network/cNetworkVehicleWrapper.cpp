// STATUS: NOT STARTED

#include "cNetworkVehicleWrapper.h"

struct cNetworkVehicleReceiverWrapper {
private:
	SVehicleManipulationPacket m_cachepacket;
	
public:
	cNetworkVehicleReceiverWrapper& operator=();
	cNetworkVehicleReceiverWrapper();
	cNetworkVehicleReceiverWrapper();
	void Reset();
	void ReceiveMessage(CAutoPtr<IVehicle,int> piVehicle, void *pData);
	void Step(CAutoPtr<IVehicle,int> piVehicle);
};

struct cFloatStepTimer<8> {
private:
	float m_timer;
	
public:
	cFloatStepTimer<8>& operator=();
	cFloatStepTimer();
	cFloatStepTimer();
	void Reset();
	void GetTimerFraction();
	void Step();
	bool QueryEdge();
};

struct cFloatStepTimer<30> {
private:
	float m_timer;
	
public:
	cFloatStepTimer<30>& operator=();
	cFloatStepTimer();
	cFloatStepTimer();
	void Reset();
	void GetTimerFraction();
	void Step();
	bool QueryEdge();
};

struct cNetworkVehicleTransmitterWrapperMaster : cNetworkVehicleTransmitterWrapper {
private:
	SVehicleManipulationPacket m_cachepacket;
	sParams m_cachepdmg[20];
	float m_cachedbar;
	cFloatStepTimer<8> m_controlstimer;
	cFloatStepTimer<30> m_damagetimer;
	
public:
	cNetworkVehicleTransmitterWrapperMaster& operator=();
	cNetworkVehicleTransmitterWrapperMaster();
	cNetworkVehicleTransmitterWrapperMaster();
	void Reset();
	void Step(CAutoPtr<IVehicle,int> piVehicle);
	void SendMessage();
	void NotifyControls(SVehicleManipulationPacket &pkt);
	void NotifyVehicleDamage(float idbar);
	void NotifyPanelDamage(sPanelDamage &msg);
	void NotifyCriticalStrike(float fuse);
};

struct cNetworkVehicleTransmitterWrapperSlave : cNetworkVehicleTransmitterWrapper {
	cNetworkVehicleTransmitterWrapperSlave& operator=();
	cNetworkVehicleTransmitterWrapperSlave();
	cNetworkVehicleTransmitterWrapperSlave();
	void Reset();
	void Step();
	void SendMessage();
	void NotifyControls();
	void NotifyVehicleDamage();
	void NotifyPanelDamage();
	void NotifyCriticalStrike();
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void cNetworkVehicleTransmitterWrapperMaster::Step(CAutoPtr<IVehicle,int> piVehicle) {
	cFloatStepTimer<8> *this;
	cFloatStepTimer<30> *this;
	uint i;
	IVehicleDamagePart *pDPart;
}

void cNetworkVehicleTransmitterWrapperMaster::NotifyControls(SVehicleManipulationPacket &pkt) {
	SVehicleManipulationPacket *this;
	SVehicleManipulationPacket *this;
}

void cNetworkVehicleTransmitterWrapperMaster::Reset() {
	uint i;
}

void cNetworkVehicleTransmitterWrapperMaster::SendMessage() {}

void cNetworkVehicleTransmitterWrapperMaster::NotifyVehicleDamage(float idbar) {}

void cNetworkVehicleTransmitterWrapperMaster::NotifyPanelDamage(sPanelDamage &msg) {}

void cNetworkVehicleTransmitterWrapperMaster::NotifyCriticalStrike(float fuse) {}

void cNetworkVehicleTransmitterWrapperSlave::Reset() {}

void cNetworkVehicleTransmitterWrapperSlave::Step() {}

void cNetworkVehicleTransmitterWrapperSlave::SendMessage() {}

void cNetworkVehicleTransmitterWrapperSlave::NotifyControls() {}

void cNetworkVehicleTransmitterWrapperSlave::NotifyVehicleDamage() {}

void cNetworkVehicleTransmitterWrapperSlave::NotifyPanelDamage() {}

void cNetworkVehicleTransmitterWrapperSlave::NotifyCriticalStrike() {}

void cNetworkVehicleReceiverWrapper::Reset() {}

void cNetworkVehicleReceiverWrapper::ReceiveMessage(CAutoPtr<IVehicle,int> piVehicle, void *pData) {
	IVehicleMessage *pMsg;
	sVehicleMessage *this;
}

void cNetworkVehicleReceiverWrapper::Step(CAutoPtr<IVehicle,int> piVehicle) {}

void cNetworkVehicleTransmitterWrapper::Reset(CAutoPtr<IVehicle,int> piVehicle) {
	cNetworkVehicleTransmitterWrapperMaster *this;
	uint i;
	cNetworkVehicleTransmitterWrapperSlave *this;
}

void cNetworkVehicleTransmitterWrapper::Step(CAutoPtr<IVehicle,int> piVehicle) {
	cNetworkVehicleTransmitterWrapperSlave *this;
}

void cNetworkVehicleTransmitterWrapper::SendMessage(IVehicleMessage &msg) {}

void cNetworkVehicleTransmitterWrapper::NotifyControls(SVehicleManipulationPacket &pkt) {
	cNetworkVehicleTransmitterWrapperSlave *this;
}

void cNetworkVehicleTransmitterWrapper::NotifyVehicleDamage(float idbar) {
	cNetworkVehicleTransmitterWrapperMaster *this;
	float idbar;
	cNetworkVehicleTransmitterWrapperSlave *this;
}

void cNetworkVehicleTransmitterWrapper::NotifyPanelDamage(sPanelDamage &msg) {
	cNetworkVehicleTransmitterWrapperMaster *this;
	sPanelDamage &msg;
	cNetworkVehicleTransmitterWrapperSlave *this;
}

void cNetworkVehicleTransmitterWrapper::NotifyCriticalStrike(float fuse) {}
