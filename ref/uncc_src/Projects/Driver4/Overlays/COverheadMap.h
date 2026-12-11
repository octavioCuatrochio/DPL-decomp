// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_COVERHEADMAP_H
#define PROJECTS_DRIVER4_OVERLAYS_COVERHEADMAP_H

struct STargetArrow {
	float fDistance;
	float fAngle;
};

struct COverheadMap : IDrawToViewport, IUserCommand {
private:
	MAv3 m_cameraMinPos;
	MAv3 m_cameraMaxPos;
	CAutoPtr<IViewport,int> m_piViewport;
	CMapMarkers m_cMapMarkers;
	SMapItem m_camera;
	SMapItem m_player;
	STargetArrow m_targetArrows[6];
	SGameOverlayGraphic *m_pMapGraphic;
	int8 *m_pMapLookup;
	SSpriteInstance m_copSpriteInstance;
	Sprite m_copSprite;
	CAutoPtr<IRuntimeModelModule,int> m_piRTMM;
	float m_xPos;
	float m_yPos;
	float m_width;
	float m_height;
	float m_aspect;
	float m_zoom;
	float m_lastOrientation;
	int m_nTargetArrows;
	int m_counter;
	int m_flashtimer;
	int m_iEnableCount;
	bool m_bDrawMap;
	bool m_bZoomed;
	bool m_bCopsAware;
	bool m_bCopsWereAware;
	bool m_bCMDRegistered;
	static signed char m_mapLookup78[121];
	static signed char m_mapLookup06[121];
	
public:
	COverheadMap& operator=();
	COverheadMap();
	/* vtable[1] */ virtual COverheadMap(COverheadMap*, int, void);
	COverheadMap();
	bool Initialise(COverlays *pOverlays);
	void Release();
	void Step();
	void Reset();
	void Enable(bool on);
	bool IsEnabled();
	void SetZoomed(bool zoomed);
	bool IsZoomed();
	void SetZoomLevel(float zoom);
	float GetZoomLevel();
	float GetDefaultZoomLevel();
	void ResetItems();
	int GetNumItems();
	void AddItem(SMapItem &item);
	bool GetItem(int index, SMapItem &item);
	bool GetItem();
	void SetSelectedItem(int index);
	void SetCopsAware(bool bAware);
	void SetMapMarker(MAv4 _position);
private:
	void CheckCameraPosition();
	void AddTargetArrow(SMapItem &item);
	void DrawTargetArrows(CAutoPtr<IViewport,int> piViewport);
	void DrawTargetDirections(CAutoPtr<IViewport,int> piViewport);
	float CalcOrientation(float lastOrientation, float currOrientation);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand, char *szParams);
};

extern signed char COverheadMap::m_mapLookup78[121];
extern signed char COverheadMap::m_mapLookup06[121];
extern __vtbl_ptr_type COverheadMap::IUserCommand virtual table[4];
extern __vtbl_ptr_type COverheadMap virtual table[4];
extern CFactory<COverheadMap,EFactoryType_OverheadMap,ECageType_End> factory_OverheadMap;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void COverheadMap::~COverheadMap(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<COverheadMap, COverheadMap>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Overlays_COverheadMap.cppcQaaaa();

#endif // PROJECTS_DRIVER4_OVERLAYS_COVERHEADMAP_H
