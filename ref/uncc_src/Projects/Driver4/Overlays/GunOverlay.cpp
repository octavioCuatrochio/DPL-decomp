// STATUS: NOT STARTED

#include "GunOverlay.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

GunOverlay* GunOverlay::GunOverlay(COverlays *pOverlays, int *pIDs) {}

void GunOverlay::SetType(EWeapons eType) {}

void GunOverlay::Update() {}

void GunOverlay::EnableOverlay(int index, bool bOn) {}
