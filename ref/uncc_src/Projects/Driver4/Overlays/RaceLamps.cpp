// STATUS: NOT STARTED

#include "RaceLamps.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void RaceLamps::SetState(int state) {}

RaceLamps* RaceLamps::RaceLamps(COverlays *pcOverlays, int *pIDs, int group) {}

void RaceLamps::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	int i;
}

void RaceLamps::SetGraphic(int index, int state) {}
