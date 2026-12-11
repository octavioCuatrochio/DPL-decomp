// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SOURCE_VEHICLEDAMAGE_VEHICLEDAMAGE_H
#define PROJECTS_DRIVER4_SOURCE_VEHICLEDAMAGE_VEHICLEDAMAGE_H

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void vehicleDamage::DamageVehicle(CAutoPtr<IVehicle,int> pVehicle, ePartSubType part, MAreal damageLevel);
bool vehicleDamage::CheckVehiclePanelFlags(CAutoPtr<IVehicle,int> piVehicle, int32 dpid, uint32 flagstocheckfor);

#endif // PROJECTS_DRIVER4_SOURCE_VEHICLEDAMAGE_VEHICLEDAMAGE_H
