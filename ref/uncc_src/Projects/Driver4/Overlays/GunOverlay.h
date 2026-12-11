// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_GUNOVERLAY_H
#define PROJECTS_DRIVER4_OVERLAYS_GUNOVERLAY_H

struct GunOverlay {
private:
	SGameOverlaySpec *m_pOvls[8];
	int m_iCurrWeapon;
	int m_iLastWeapon;
	
public:
	GunOverlay& operator=();
	GunOverlay(COverlays *pOverlays, int *pIDs);
private:
	void EnableOverlay(int index, bool bOn);
public:
	GunOverlay();
	void SetType(EWeapons eType);
	void Update();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_OVERLAYS_GUNOVERLAY_H
