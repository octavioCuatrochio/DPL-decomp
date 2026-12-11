// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_INITIALISATIONDATA_BUILDINFO_H
#define PROJECTS_DRIVER4_INITIALISATIONDATA_BUILDINFO_H

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers> *data;
};

extern CBuildInfo g_buildInfo;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

fixed_list_node_pointers* fuz::fixed_node_allocator<CBuildInfo::SBuildInfo, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(SBuildInfo &val);
void _GLOBAL_$I$z__Projects_Driver4_InitialisationData_BuildInfo.cppxFaaaa();

#endif // PROJECTS_DRIVER4_INITIALISATIONDATA_BUILDINFO_H
