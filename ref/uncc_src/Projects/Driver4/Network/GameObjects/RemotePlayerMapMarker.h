// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_NETWORK_GAMEOBJECTS_REMOTEPLAYERMAPMARKER_H
#define PROJECTS_DRIVER4_NETWORK_GAMEOBJECTS_REMOTEPLAYERMAPMARKER_H

enum MARKERMODE {
	MARKERHIDDEN = 0,
	MARKERDOT = 1,
	MARKERTARGET = 2,
	MARKERFLAG = 3,
	MARKERSWAG = 4
};

struct RemotePlayerMapMarker {
	MAv4 m_Position;
	float m_Heading;
	MARKERMODE m_Mode;
	float m_Colour[3];
	UTF16 *m_MarkerText;
	SMapItem m_item;
	
	RemotePlayerMapMarker& operator=();
	RemotePlayerMapMarker();
	RemotePlayerMapMarker();
	RemotePlayerMapMarker(RemotePlayerMapMarker*, int, void);
	void Init();
	void SetMode(MARKERMODE _mode);
	void Set(MAv4ref _pos, float _heading);
	void Update();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void RemotePlayerMapMarker::~RemotePlayerMapMarker(int __in_chrg);

#endif // PROJECTS_DRIVER4_NETWORK_GAMEOBJECTS_REMOTEPLAYERMAPMARKER_H
