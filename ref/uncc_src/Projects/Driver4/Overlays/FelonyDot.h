// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_FELONYDOT_H
#define PROJECTS_DRIVER4_OVERLAYS_FELONYDOT_H

struct CFelonyDot {
private:
	SGameOverlaySpec *m_pOverlay;
	MAv4 m_colourFrom;
	MAv4 m_colourTo;
	float m_colourFraction;
	bool m_bActive;
	
public:
	CFelonyDot& operator=();
	CFelonyDot();
	CFelonyDot();
	void Initialise(SGameOverlaySpec *pSpec);
	void Update();
	void Activate(MAv4ref colourFrom, MAv4ref colourTo, float fSeconds);
	void Deactivate();
	MAv4ref GetColour();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_OVERLAYS_FELONYDOT_H
