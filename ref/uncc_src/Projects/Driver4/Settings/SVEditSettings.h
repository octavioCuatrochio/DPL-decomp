// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SETTINGS_SVEDITSETTINGS_H
#define PROJECTS_DRIVER4_SETTINGS_SVEDITSETTINGS_H

struct SGarage {
	SVehicle vehicles[128];
};

struct SVEditSettings {
	uint32 crc;
	SGarage sGarage;
	
	SVEditSettings& operator=();
	SVEditSettings();
	SVEditSettings();
	void Initialise();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SETTINGS_SVEDITSETTINGS_H
