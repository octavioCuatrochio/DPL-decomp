// STATUS: NOT STARTED

#include "CTerrainSearch.h"

typedef struct {
	PHv3 normal;
	PHreal height;
	PHint materialIndex;
	int pad[2];
} PHterrainData;

struct SHamsterObject_OnHeap<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch> {
	SHamsterObject_OnHeap<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch>,hamster::SHamsterObject_InCage<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch,ECageType_End> > : SHamsterObject_OnHeap<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch> {
};

struct CHamsterObject<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch>,hamster::SHamsterObject_InCage<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch,ECageType_End> > {
};

struct CSingleton<CTerrainSearch,ESingletonType_TerrainSearch,ECageType_End> : CHamsterObject<CTerrainSearch,hamster::ESingletonType,ESingletonType_TerrainSearch,CTerrainSearch,ECageType_End> {
};

struct SingleHeightLookup {
	MAreal m_query_height;
	MAreal m_height;
	MAreal m_water_height;
	TPlane *m_plane;
};

STerrainInformation g_Terrain_Info;
CSingleton<CTerrainSearch,ESingletonType_TerrainSearch,ECageType_End> singleton_TerrainSearch;
CTerrainSearch *terrain::pTerrainSearch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool terrain::GetFullTerrainInfo(MAreal height, TPlane *plane, void *context) {
	MAreal query_height;
	TPlane *this;
	TPlane *this;
	MAv4 plane_equation;
	TPlane *this;
	TPlane *this;
	TPlane *this;
	MAv4 plane_equation;
	TPlane *this;
	TPlane *this;
}

MAreal CTerrainSearch::GetTerrainHeight(MAv4ref v4Position) {
	SingleHeightLookup shlookup;
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> terrain_data;
	MAreal result;
	size_t size;
	CAutoPtr<TerrainDataModule,int> *i;
	size_t index;
	CAutoPtr<TerrainDataModule,int> *this;
	CTerrainHeightData *this;
	CAutoPtr<TerrainDataModule,int> *this;
	size_t size;
	size_t size;
}

void CTerrainSearch::GetTerrainInformation(MAv4ref v4Position, STerrainInformation *&pInfo) {
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> terrain_data;
	MAreal result;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	size_t size;
	CAutoPtr<TerrainDataModule,int> *i;
	size_t index;
	CAutoPtr<TerrainDataModule,int> *this;
	CTerrainHeightData *this;
	CAutoPtr<TerrainDataModule,int> *this;
	size_t size;
	size_t size;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAv4 terrain::TPlane::GetPlaneEquation() {
	MAv4 plane_equation;
	float rootx;
	float rootz;
}

void terrain::PhysicsTerrainCB(MAv3 *pv3Position, PHterrainData *pTerrainData) {
	STerrainInformation *info;
	MAv3 *this;
}

bool terrain::SelectSingleHeight(MAreal height, TPlane *plane, void *context) {
	MAreal query_height;
	TPlane *this;
}

void CTerrainSearch::Initialise() {}

PHterrainCB CTerrainSearch::GetTerrainCallback() {}

creator_function_return_type hamster::CHamsterObjectCreator<CTerrainSearch, CTerrainSearch>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Terrain_CTerrainSearch.cppCdaaaa() {}
