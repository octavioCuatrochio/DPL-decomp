// STATUS: NOT STARTED

#include "Terrain.h"

typedef bool (*SelectHeightCallback)(/* parameters unknown */);
uint64 terrain::cellTypeLookup_g = 18307432725236224272;
float terrain::Terrain_DistanceComponentScale = 29.f;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

ETerrainResult CTerrainHeightData::ResolveTerrain(void *raw_memory) {
	uint8_t *base;
	uint8_t *branch_base;
	uint8_t *leaf_base;
	TTree *tree;
}

ETerrainResult CTerrainHeightData::Query(MAv4ref position, SelectHeightCallback select_height_callback, void *context) {
	ETerrainResult result;
	TPlane *plane;
	TPlane *this;
	MAreal x;
	MAreal z;
	MAv4 plane_equation;
	TTree *tree_begin;
	TTree *tree_end;
	TTree *tree;
	TPlane *plane;
	MAreal height;
}

char* CTerrainHeightData::GetCellTypeStr(int cell_index) {
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
}

bool CTerrainHeightData::GetCellAt(MAreal x, MAreal z) {
	MAreal region_x_scaled;
	MAreal region_z_scaled;
	int column;
	int row;
	int cell_index;
	bool split_vertical;
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	TCellInfo *this;
	CTerrainHeightData *this;
	int cell_index;
	TCellInfo *this;
	TCellInfo *this;
}

void CTerrainHeightData::GetPlaneAndHeightFromTree(TTree &tree, TPlane *&plane, MAreal &height) {
	BSPIndex index;
	TBranch *branch;
	TLeaf *leaf;
	TBranch *this;
	MAreal x;
	MAreal z;
	MAreal x;
	MAreal z;
	MAv4 plane_equation;
}

MAv4 terrain::TPlane::GetPlaneEquation() {
	MAv4 plane_equation;
	float rootx;
	float rootz;
}

int CTerrainHeightData::GetCellIndex(MAreal x, MAreal z) {
	int column;
	int row;
}

void terrain::TCellInfo::SetCellInfo(int upper_cell_info, int lower_cell_info) {}
