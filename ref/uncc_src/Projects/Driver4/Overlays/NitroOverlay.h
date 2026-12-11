// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_NITROOVERLAY_H
#define PROJECTS_DRIVER4_OVERLAYS_NITROOVERLAY_H

struct NitroOverlay {
private:
	NumberArray *m_pcValue;
	SGameOverlaySpec *m_pLED;
	SGameOverlayGraphic **m_pOverlays;
	MAv4 *m_pColours;
	int m_nOverlays;
	float m_fDivider;
	bool m_bEnabled;
	
public:
	NitroOverlay& operator=();
	NitroOverlay(COverlays *pcOverlays, int *pIDs, float fScalar, int *pIDs2, int count, float fDivider, float fMax, bool bAnalogue);
	NitroOverlay();
	NitroOverlay(NitroOverlay*, int, void);
	void Initialise(float value);
	void SetValues(bool bInUse, float fAmount);
	void Update();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void NitroOverlay::~NitroOverlay(int __in_chrg);

#endif // PROJECTS_DRIVER4_OVERLAYS_NITROOVERLAY_H
