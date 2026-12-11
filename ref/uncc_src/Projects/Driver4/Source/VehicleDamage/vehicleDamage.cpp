// STATUS: NOT STARTED

#include "vehicleDamage.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void vehicleDamage::DamageVehicle(CAutoPtr<IVehicle,int> pVehicle, ePartSubType part, MAreal damageLevel) {
	int32 partIndex;
	int32 dpid;
	uint index;
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	sPanelDamage damageMessage;
	int32 idpid;
	float fdamage1;
	float fdamage2;
}

bool vehicleDamage::CheckVehiclePanelFlags(CAutoPtr<IVehicle,int> piVehicle, int32 dpid, uint32 flagstocheckfor) {
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	uint index;
}
