// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_CGAMEOVERLAYMANAGER_H
#define PROJECTS_DRIVER4_OVERLAYS_CGAMEOVERLAYMANAGER_H

struct SViewportInfo {
	float x;
	float y;
	float w;
	float h;
	float aspectRatio;
};

struct SHit {
	bool bActive;
	int time;
};

struct CAutoPtr<IGameOverlay,int> {
	CGameOverlay *m_pPointer;
	
	CAutoPtr<IGameOverlay,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGameOverlay,int>& operator=();
	CGameOverlay* operator->();
	CGameOverlay* operator CGameOverlay *();
	bool operator<();
};

struct CAutoPtr<IOverheadMapSetup,int> {
	COverheadMap *m_pPointer;
	
	CAutoPtr<IOverheadMapSetup,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IOverheadMapSetup,int>& operator=();
	COverheadMap* operator->();
	COverheadMap* operator COverheadMap *();
	bool operator<();
};

struct CGameOverlayManager : IDrawToViewport {
private:
	CPauseMapHandler m_cPauseMapHandler;
	COverlays m_overlays;
	CAutoPtr<IGameOverlay,int> m_piGameOverlay;
	CAutoPtr<IOverheadMapSetup,int> m_piOHMap;
	SViewportInfo m_viewportInfo;
	SHit m_hits[4];
	uint32 m_hitLR;
	uint32 m_hitTB;
	float m_fLastCrosshairX;
	float m_fLastCrosshairY;
	int m_iEnableCount;
	bool m_bInitialised;
	bool m_bShowOverlays;
	bool m_bCrosshairEnabled;
	bool m_bLastCrosshairEnabled;
	bool m_bPauseMapInputEnabled;
	bool m_bOnPauseMap;
	
public:
	CGameOverlayManager& operator=();
	CGameOverlayManager();
	CGameOverlayManager();
	/* vtable[1] */ virtual CGameOverlayManager(CGameOverlayManager*, int, void);
	bool Initialise();
	void Release();
	void Step();
	void Reset();
	void Activate();
	void Deactivate();
	void EnableOverlays(bool on);
	bool OverlaysEnabled();
	void EnableCrosshair(bool on);
	CAutoPtr<IGameOverlay,int> GetOverlay();
	CAutoPtr<IOverheadMap,int> GetOverheadMap();
	void CreateOverheadMap();
	void DeleteOverheadMap();
	void EnableOverheadMap(bool on);
	bool OverheadMapEnabled();
	void AddOverheadMapItem(SMapItem &item);
	void EnableFullscreenMap();
	void DisableFullscreenMap();
	void UpdateFullscreenMap();
	void EnablePauseMapInput(bool bOn);
	void DrawCrosshair(CAutoPtr<IViewport,int> piViewport, STargetInfo &target, MAv4 *colour, bool hardcoded);
	void RegisterHit(EHitSide side);
private:
	void MakeColour();
	void DrawGraphic(CAutoPtr<IViewport,int> piViewport, float x, float y, SGameOverlaySpec &spec, MAv4 *colour);
	void DrawHitGraphic(CAutoPtr<IViewport,int> piViewport, int side, float fAlpha);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
};

enum EHitSide {
	EHitSide_Left = 0,
	EHitSide_Top = 1,
	EHitSide_Right = 2,
	EHitSide_Bottom = 3
};

struct STargetInfo {
	MAv4 m_v4Direction;
	MAv4 m_v4Position;
	bool m_bValidTarget;
	ICharacter *m_pTargetCharacter;
};

extern __vtbl_ptr_type CGameOverlayManager virtual table[4];
extern CSingleton<CGameOverlayManager,ESingletonType_GameOverlayManager,ECageType_End> singleton_GameOverlayManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void CGameOverlayManager::~CGameOverlayManager(int __in_chrg);
void void hamster::SHamsterDelete::operator()<CGameOverlay>(CGameOverlay *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CGameOverlayManager, CGameOverlayManager>::Create();
void void hamster::SHamsterDelete::operator()<COverheadMap>(COverheadMap *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Overlays_CGameOverlayManager.cpp1Caaaa();

#endif // PROJECTS_DRIVER4_OVERLAYS_CGAMEOVERLAYMANAGER_H
