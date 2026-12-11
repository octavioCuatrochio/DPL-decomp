// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_MAPEDGEMARKERS_H
#define PROJECTS_DRIVER4_OVERLAYS_MAPEDGEMARKERS_H

enum EMapIcon {
	EMapIcon_Default = 0,
	EMapIcon_CircuitRace = 1,
	EMapIcon_Repoman = 2,
	EMapIcon_SafeHouse = 3,
	EMapIcon_StreetRace = 4,
	EMapIcon_TimeTravel = 5,
	EMapIcon_Vedit = 6,
	EMapIcon_78_LoanShark = 7,
	EMapIcon_06_Hitman = 8
};

struct CMapMarkers {
private:
	bool m_MapMarkerActive;
	SMapItem m_MapMarker;
	SMapItem m_sItems[32];
	SMapItem m_camera;
	SMapItem m_player;
	SGameOverlayGraphic *m_pNorth;
	float m_width;
	float m_height;
	float m_zoom;
	float m_northDir;
	float m_minDistance;
	float m_highlight;
	int m_nItems;
	int m_selectedItem;
	int m_iCounter;
	
public:
	CMapMarkers& operator=();
	CMapMarkers();
	CMapMarkers();
	bool Initialise(COverlays *pOverlays, int mapID, int northID);
	void Release();
	void Step();
	void SetWidthHeight(float w, float h);
	void SetZoom(float zoom);
	void ResetItems();
	int GetNumItems();
	void AddItem(SMapItem &item);
	bool GetItem(int index, SMapItem &item);
	bool GetItem();
	void SetSelectedItem(int index);
	void DrawItems(CAutoPtr<IViewport,int> piViewport, bool bZoomed);
	void SetMapMarker(MAv4 _position);
private:
	SGameOverlayGraphic* GetGraphic(COverlays *pOverlays, EOverlayID id);
	void DrawModel(CAutoPtr<IViewport,int> piViewport, SMapItem &item, bool bZoomed, bool bZoomIcon, bool bSelected);
	void DrawNorth(CAutoPtr<IViewport,int> piViewport);
	void DrawPoly(SGameOverlayGraphic *pSpec, float x, float y, float dir, CAutoPtr<IViewport,int> piViewport);
	uint GetModel(EMapIcon icon);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);

#endif // PROJECTS_DRIVER4_OVERLAYS_MAPEDGEMARKERS_H
