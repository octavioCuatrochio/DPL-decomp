// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_HEALTHOVERLAY_H
#define PROJECTS_DRIVER4_OVERLAYS_HEALTHOVERLAY_H

struct HealthOverlay {
private:
	NumberArray *m_pcValue;
	SGameOverlayGraphic *m_pLight;
	float m_fAlpha;
	bool m_bAnalogue;
	
public:
	HealthOverlay& operator=();
	HealthOverlay(COverlays *pcOverlays, int *pIDs, float fScalar, float fMax, bool bAnalogue, float fIncVal, float fDecVal);
	HealthOverlay();
	HealthOverlay(HealthOverlay*, int, void);
	void Initialise(float value);
	void AddValue();
	void SetValue(float fValue);
	float GetValue();
	void Update();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void HealthOverlay::~HealthOverlay(int __in_chrg);

#endif // PROJECTS_DRIVER4_OVERLAYS_HEALTHOVERLAY_H
