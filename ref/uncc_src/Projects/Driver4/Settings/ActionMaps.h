// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SETTINGS_ACTIONMAPS_H
#define PROJECTS_DRIVER4_SETTINGS_ACTIONMAPS_H

enum EActionMap {
	EActionMap_Frontend = 0,
	EActionMap_Simulation = 1,
	EActionMap_Visuals = 2,
	NUM_ACTION_MAPS = 3
};

extern char *ActionMaps::m_buttonNames[19];
extern char *ActionMaps::m_stickNames[8];
extern ActionMaps g_ActionMaps;
extern char *ActionMaps::m_actionNames[104];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Settings_ActionMaps.cppFiaaaa();

#endif // PROJECTS_DRIVER4_SETTINGS_ACTIONMAPS_H
