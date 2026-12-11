// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_TERRAIN_CTERRAINSEARCH_H
#define PROJECTS_DRIVER4_SIMULATION_TERRAIN_CTERRAINSEARCH_H

struct TPlane {
	uint16_t m_plane_rootx;
	uint16_t m_plane_rootz;
	int16_t m_plane_w;
	uint8_t m_mat_and_flags;
	uint8_t pad;
	
	TPlane& operator=();
	TPlane();
	TPlane();
	uint32_t GetMaterialReference();
	void SetMaterialReference();
	uint32_t GetSurfaceFlags();
	void SetSurfaceFlags();
	MAreal GetHeightAt();
	MAv4 GetNormal();
	MAv4 GetPlaneEquation();
	void SetPlaneEquation();
};

struct STerrainInformation {
	MAv4 v4Normal;
	MAreal fQueryHeight;
	MAreal fHeight;
	MAreal fWaterHeight;
	uint32 MaterialIndex;
	uint32 SurfaceFlags;
};

typedef void (*PHterrainCB)(/* parameters unknown */);

struct CTerrainSearch {
	CTerrainSearch& operator=();
	CTerrainSearch();
	CTerrainSearch();
	void Initialise();
	MAreal GetTerrainHeight(MAv4ref v4Position);
	void GetTerrainInformation(MAv4ref v4Position, STerrainInformation *&pInfo);
	PHterrainCB GetTerrainCallback();
};

extern STerrainInformation g_Terrain_Info;
extern CSingleton<CTerrainSearch,ESingletonType_TerrainSearch,ECageType_End> singleton_TerrainSearch;
extern CTerrainSearch *terrain::pTerrainSearch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool terrain::GetFullTerrainInfo(MAreal height, TPlane *plane, void *context);
void terrain::PhysicsTerrainCB(MAv3 *pv3Position, PHterrainData *pTerrainData);
bool terrain::SelectSingleHeight(MAreal height, TPlane *plane, void *context);
creator_function_return_type hamster::CHamsterObjectCreator<CTerrainSearch, CTerrainSearch>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Terrain_CTerrainSearch.cppCdaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_TERRAIN_CTERRAINSEARCH_H
