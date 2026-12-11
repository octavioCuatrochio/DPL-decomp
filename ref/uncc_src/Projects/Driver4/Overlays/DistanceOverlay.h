// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_DISTANCEOVERLAY_H
#define PROJECTS_DRIVER4_OVERLAYS_DISTANCEOVERLAY_H

struct CDistanceOverlay {
private:
	SGameOverlayText *m_pText;
	CAutoPtr<ILifeActor,int> m_piActor[2];
	float m_fValue;
	
public:
	CDistanceOverlay& operator=();
	CDistanceOverlay();
	CDistanceOverlay();
	void Initialise(COverlays *pcOverlays, EOverlayID textID);
	void Release();
	void Activate(CAutoPtr<ILifeActor,int> piActor1, CAutoPtr<ILifeActor,int> piActor2);
	void Deactivate();
	void Update();
	bool IsActive();
	void SetValue(int32 iVal);
	float GetValue();
private:
	MAv4 GetPosition(CAutoPtr<ILifeActor,int> piActor);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_OVERLAYS_DISTANCEOVERLAY_H
