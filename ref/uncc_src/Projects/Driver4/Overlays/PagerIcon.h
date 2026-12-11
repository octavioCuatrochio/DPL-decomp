// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_PAGERICON_H
#define PROJECTS_DRIVER4_OVERLAYS_PAGERICON_H

struct PagerIcon {
private:
	COneTimeSound m_cSound;
	SGameOverlaySpec *m_pPagerSpec;
	SGameOverlayGraphic *m_pPagerGraphic;
	float m_fFlashValue;
	float m_fPagerStartTime;
	
public:
	PagerIcon& operator=();
	PagerIcon();
	PagerIcon();
	PagerIcon(PagerIcon*, int, void);
	void Initialise(COverlays *pcOverlays, int *pIDs);
	void Update();
	void Activate();
	void Deactivate();
	void UpdateDraw();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_OVERLAYS_PAGERICON_H
