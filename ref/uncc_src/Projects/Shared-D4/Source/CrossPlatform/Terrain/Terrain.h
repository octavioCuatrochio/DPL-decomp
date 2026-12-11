// STATUS: NOT STARTED

#ifndef PROJECTS_SHARED_D4_SOURCE_CROSSPLATFORM_TERRAIN_TERRAIN_H
#define PROJECTS_SHARED_D4_SOURCE_CROSSPLATFORM_TERRAIN_TERRAIN_H

enum ETerrainResult {
	ETerrainResult_Success = 0,
	ETerrainResult_IncorrectVersion = 1,
	ETerrainResult_TerrainNotFound = 2,
	ETerrainResult_Corrupt = 3
};

enum ECellType {
	ECellType_Empty = 0,
	ECellType_Tree = 1,
	ECellType_MaxTrees = 13,
	ECellType_Split = 14,
	ECellType_OnePlane = 15
};

struct THeader {
	int m_data_size;
	int m_version;
	int m_number_of_cells;
	int m_cells_wide;
	int m_cells_deep;
	float m_originX;
	float m_originY;
	float m_originZ;
	float m_cell_width;
	float m_cell_depth;
	float m_inv_scaleX;
	float m_inv_scaleZ;
	TCellInfo *m_cell_info_base;
	TCell *m_cell_base;
	TCellSplit *m_cell_split_base;
	TTree *m_tree_base;
	TBranch *m_branch_base;
	TLeaf *m_leaf_base;
	TPlane *m_plane_base;
};

struct TCellInfo {
	unsigned char m_cell_info;
	
	TCellInfo& operator=();
	TCellInfo();
	TCellInfo();
	int GetUpperNumberOfTrees();
	int GetLowerNumberOfTrees();
	ECellType GetUpperCellType();
	ECellType GetLowerCellType();
	void SetCellInfo(int upper_cell_info, int lower_cell_info);
};

struct TCell {
	union {
		short unsigned int m_first_tree;
		short unsigned int m_plane;
		short unsigned int m_split;
	};
};

struct TCellSplit {
	union {
		int m_top_cell_index;
		int m_left_cell_index;
	};
	union {
		int m_bottom_cell_index;
		int m_right_cell_index;
	};
};

struct TTree {
	TBranch *m_branch_base;
	TLeaf *m_leaf_base;
};

struct TBranch {
	CellUnit m_a;
	CellUnit m_b;
	CellUnit m_c;
	BSPIndex m_left;
	BSPIndex m_right;
	
	TBranch& operator=();
	TBranch();
	TBranch();
	bool IsOn();
	bool IsLeftOf();
	bool IsRightOf();
	bool IsLeftEqualOf();
	bool IsRightEqualOf();
};

struct TLeaf {
	short unsigned int m_plane;
};

struct CTerrainHeightData {
protected:
	THeader *m_terrain;
	ECellType m_cell_type;
	int m_number_of_trees;
	TCell *m_cell;
	MAreal m_region_x;
	MAreal m_region_z;
	MAreal m_ucell_x;
	MAreal m_ucell_z;
	MAreal m_region_width;
	MAreal m_region_depth;
	
public:
	CTerrainHeightData& operator=();
	CTerrainHeightData();
	CTerrainHeightData();
	ETerrainResult ResolveTerrain(void *raw_memory);
	ETerrainResult Query(MAv4ref position, SelectHeightCallback select_height_callback, void *context);
	THeader* GetDataStructure();
	MAreal CellWidth();
	MAreal CellDepth();
	int CellsWide();
	int CellsDeep();
	int GetCellIndex(MAreal x, MAreal z);
	char* GetCellTypeStr(int cell_index);
	ECellType GetCellType();
	int GetNumberOfTrees();
	bool GetCellAt(MAreal x, MAreal z);
	void GetPlaneAndHeightFromTree(TTree &tree, TPlane *&plane, MAreal &height);
	TPlane* GetDefaultPlane();
};

extern uint64 terrain::cellTypeLookup_g;
extern float terrain::Terrain_DistanceComponentScale;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_SHARED_D4_SOURCE_CROSSPLATFORM_TERRAIN_TERRAIN_H
