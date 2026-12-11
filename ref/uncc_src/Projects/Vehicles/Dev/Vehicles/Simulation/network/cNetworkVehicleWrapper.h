// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_NETWORK_CNETWORKVEHICLEWRAPPER_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_NETWORK_CNETWORKVEHICLEWRAPPER_H

// warning: multiple differing types with the same name (size not equal)
struct sParams {
	float damage[2];
	eState state;
	bool suppressfragmentcreation;
	
	sParams& operator=();
	sParams();
	sParams();
	bool IsIdentity();
};

struct sPanelDamage : sVehicleMessage {
	int32 dpid;
	sParams data;
	
	sPanelDamage& operator=();
	sPanelDamage();
	sPanelDamage();
	sPanelDamage();
	bool IsIdentity();
};

enum eNetworkRole {
	eMaster = 0,
	eSlave = 1,
	eUninitialised = -1
};

struct cNetworkVehicleTransmitterWrapper {
protected:
	eNetworkRole m_role;
	
public:
	cNetworkVehicleTransmitterWrapper& operator=();
	cNetworkVehicleTransmitterWrapper();
	void Reset(CAutoPtr<IVehicle,int> piVehicle);
	void Step(CAutoPtr<IVehicle,int> piVehicle);
	eNetworkRole GetNetworkRole();
	void SendMessage(IVehicleMessage &msg);
	void NotifyControls(SVehicleManipulationPacket &pkt);
	void NotifyVehicleDamage(float idbar);
	void NotifyPanelDamage(sPanelDamage &msg);
	void NotifyCriticalStrike(float fuse);
protected:
	cNetworkVehicleTransmitterWrapper();
private:
	cNetworkVehicleTransmitterWrapper();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_NETWORK_CNETWORKVEHICLEWRAPPER_H
