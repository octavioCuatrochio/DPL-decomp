// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_RACELAMPS_H
#define PROJECTS_DRIVER4_OVERLAYS_RACELAMPS_H

struct RaceLamps {
private:
	COverlays *m_pcOverlays;
	SGameOverlaySpec *m_pGraphics[5];
	
public:
	RaceLamps& operator=();
	RaceLamps(COverlays *pcOverlays, int *pIDs, int group);
	RaceLamps();
	void SetState(int state);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
private:
	void SetGraphic(int index, int state);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_OVERLAYS_RACELAMPS_H
