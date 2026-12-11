// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_AUTOSAVEICON_H
#define PROJECTS_DRIVER4_OVERLAYS_AUTOSAVEICON_H

struct AutoSaveIcon {
private:
	COverlays *m_pcOverlays;
	SGameOverlaySpec *m_pBusySpec;
	SGameOverlaySpec *m_pErrorSpec;
	float m_fFlashValue;
	bool m_bOverrideStatus;
	bool m_bErrorIcon;
	
public:
	AutoSaveIcon& operator=();
	AutoSaveIcon();
	AutoSaveIcon();
	void Initialise(COverlays *pcOverlays, int *pIDs);
	void Update();
	void Override(bool bOverride, bool bErrorIcon);
	void UpdateDraw(CAutoPtr<IViewport_Draw,int> piViewport, bool bPaused);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_OVERLAYS_AUTOSAVEICON_H
