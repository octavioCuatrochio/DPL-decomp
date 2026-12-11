// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_PAUSEMAPHANDLER_H
#define PROJECTS_DRIVER4_OVERLAYS_PAUSEMAPHANDLER_H

struct ContiguousActionArray<EInputAction_Pause_MapOrientation,EInputAction_Movie_Skip,ESingletonType_InputManager_Frontend> {
	static EInputAction begin;
	static EInputAction end;
private:
	static unsigned int size;
	Input inputs[15];
	
public:
	ContiguousActionArray<EInputAction_Pause_MapOrientation,EInputAction_Movie_Skip,ESingletonType_InputManager_Frontend>& operator=();
	ContiguousActionArray();
	ContiguousActionArray();
	void Step();
	Input& operator[]();
	void Reconnect();
};

struct CPauseMapHandler : IUserCommand {
private:
	ContiguousActionArray<EInputAction_Pause_MapOrientation,EInputAction_Movie_Skip,ESingletonType_InputManager_Frontend> m_test;
	CAutoPtr<IOverheadMap,int> m_piOHMap;
	CNumberSlew m_buttonVals[9];
	float m_oldMapZoom;
	float m_newMapZoom;
	SMapItem m_oldMapPos;
	SMapItem m_newMapPos;
	SMapItem m_sItemOfInterest;
	int m_currentItem;
	int m_iEnableCount;
	bool m_bOverlays;
	COneTimeSound m_MapMarkerSoundOn;
	COneTimeSound m_MapMarkerSoundOff;
	COneTimeSound m_MapMarkerSoundMove;
	
public:
	CPauseMapHandler& operator=();
	CPauseMapHandler();
	CPauseMapHandler();
	/* vtable[1] */ virtual CPauseMapHandler(CPauseMapHandler*, int, void);
	void Initialise();
	void Release();
	void Step();
private:
	void FindItemOfInterest(MAv4ref pos, SMapItem &interest);
	void FindNextItem();
	void FindPrevItem();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

extern __vtbl_ptr_type CPauseMapHandler virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void CPauseMapHandler::~CPauseMapHandler(int __in_chrg);

#endif // PROJECTS_DRIVER4_OVERLAYS_PAUSEMAPHANDLER_H
