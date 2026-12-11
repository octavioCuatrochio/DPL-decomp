// STATUS: NOT STARTED

#include "DistanceOverlay.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CDistanceOverlay::Update() {
	int val1;
	MAreal result;
}

CDistanceOverlay* CDistanceOverlay::CDistanceOverlay() {}

void CDistanceOverlay::Initialise(COverlays *pcOverlays, EOverlayID textID) {}

void CDistanceOverlay::Release() {}

void CDistanceOverlay::Activate(CAutoPtr<ILifeActor,int> piActor1, CAutoPtr<ILifeActor,int> piActor2) {}

void CDistanceOverlay::Deactivate() {}

void CDistanceOverlay::SetValue(int32 iVal) {
	int val1;
}

float CDistanceOverlay::GetValue() {}

MAv4 CDistanceOverlay::GetPosition(CAutoPtr<ILifeActor,int> piActor) {
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piPos;
	QueryGameInterface<IGetPosition> *result;
}
