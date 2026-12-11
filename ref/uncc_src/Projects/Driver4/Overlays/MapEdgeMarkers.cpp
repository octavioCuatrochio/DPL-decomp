// STATUS: NOT STARTED

#include "MapEdgeMarkers.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CMapMarkers::Initialise(COverlays *pOverlays, int mapID, int northID) {
	SGameOverlaySpec *pSpec;
	float w;
	float h;
	uint128_t t1;
	uint128_t t2;
}

void CMapMarkers::SetMapMarker(MAv4 _position) {
	bool deleteme;
	MAreal result;
}

void CMapMarkers::DrawItems(CAutoPtr<IViewport,int> piViewport, bool bZoomed) {
	int i;
	CMapMarkers *this;
}

void CMapMarkers::DrawModel(CAutoPtr<IViewport,int> piViewport, SMapItem &item, bool bZoomed, bool bZoomIcon, bool bSelected) {
	MAv4 vec;
	float dist;
	float dir;
	int modelOverride;
	SLitStaticInstance instance;
	MAv4 *this;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	float dX;
	float dY;
	MAreal result;
	MAreal result;
	float dIcon;
	float dMap;
	float dX;
	float dY;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	unsigned int id;
	float rV;
	float gV;
	float bV;
}

void CMapMarkers::DrawPoly(SGameOverlayGraphic *pSpec, float x, float y, float dir, CAutoPtr<IViewport,int> piViewport) {
	SStripInstanceSCT pi;
	SStripVertexSCT poly[4];
	float texW;
	float viewW;
	float texH;
	float viewH;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void MAm4::setZRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void CMapMarkers::Release() {}

void CMapMarkers::Step() {}

void CMapMarkers::SetWidthHeight(float w, float h) {}

void CMapMarkers::SetZoom(float zoom) {}

void CMapMarkers::ResetItems() {}

int CMapMarkers::GetNumItems() {
	int retv;
}

void CMapMarkers::AddItem(SMapItem &item) {}

bool CMapMarkers::GetItem(SMapItem &item) {}

bool CMapMarkers::GetItem(int index, SMapItem &item) {
	CMapMarkers *this;
}

void CMapMarkers::SetSelectedItem(int index) {
	CMapMarkers *this;
	int retv;
}

SGameOverlayGraphic* CMapMarkers::GetGraphic(COverlays *pOverlays, EOverlayID id) {
	SGameOverlaySpec *pSpec;
}

void CMapMarkers::DrawNorth(CAutoPtr<IViewport,int> piViewport) {
	float dir;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
}

uint CMapMarkers::GetModel(EMapIcon icon) {}
