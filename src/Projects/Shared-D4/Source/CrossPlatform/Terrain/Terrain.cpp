// STATUS: PORTED untested: 0x270938(every trial hit a PS2 FPU special value; hand-reviewed twice against asm)
// bucket: vecmath   PS2 file: Projects/Shared-D4/Source/CrossPlatform/Terrain/Terrain.cpp
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Source/CrossPlatform/Terrain/Terrain.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"

// cvt.w.s: truncate toward zero, saturating
static inline int32_t terrain_float_to_int(float f) {
  if (f >= 2147483648.0f) return 0x7fffffff;
  if (f < -2147483648.0f) return (int32_t)0x80000000;
  return (int32_t)f;
}

// Cell info byte holds two 4-bit entries: even index in the high nibble, odd index in the low one.
static inline unsigned int terrain_cell_nibble(const THeader *header, int32_t index) {
  unsigned int byte = dpl_ptr32<TCellInfo>(header->m_cell_info_base)[index / 2].m_cell_info;
  return (index & 1) ? (byte & 0xf) : (byte >> 4);
}

static inline ECellType terrain_cell_type(const THeader *header, int32_t index) {
  return (ECellType)(int32_t)((_7terrain_cellTypeLookup_g >> (terrain_cell_nibble(header, index) << 2)) & 0xf);
}

// Stored offsets become pointers in place (32-bit addu, byte addition, no scaling).
static inline uint32_t terrain_relocate(uint32_t offset, uint32_t base) {
  return offset + base;
}

// 0x270220 CTerrainHeightData::ResolveTerrain
ETerrainResult CTerrainHeightData::ResolveTerrain(void *raw_memory) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8_t *base;
	// uint8_t *branch_base;
	// uint8_t *leaf_base;
	// struct TTree *tree;
  m_terrain = (THeader *)raw_memory;
  if (m_terrain->m_version == 1000) {
    _7terrain_Terrain_DistanceComponentScale = 42.0f;
  } else if (m_terrain->m_version != 0x3e9) {
    return ETerrainResult_IncorrectVersion;
  }
  THeader *header = m_terrain;
  uint32_t base = dpl_word32(header);
  header->m_cell_info_base = terrain_relocate(header->m_cell_info_base, base);
  header->m_cell_base = terrain_relocate(header->m_cell_base, base);
  header->m_cell_split_base = terrain_relocate(header->m_cell_split_base, base);
  header->m_tree_base = terrain_relocate(header->m_tree_base, base);
  header->m_branch_base = terrain_relocate(header->m_branch_base, base);
  header->m_leaf_base = terrain_relocate(header->m_leaf_base, base);
  header->m_plane_base = terrain_relocate(header->m_plane_base, base);
  header = m_terrain;
  uint32_t branch_base = header->m_branch_base;
  TTree *tree = dpl_ptr32<TTree>(header->m_tree_base);
  if (dpl_word32(tree) < branch_base) {
    do {
      tree->m_branch_base = terrain_relocate(tree->m_branch_base, branch_base);
      tree->m_leaf_base = terrain_relocate(tree->m_leaf_base, header->m_leaf_base);
      tree++;
    } while (dpl_word32(tree) < branch_base);
  }
  if (dpl_word32(tree) != branch_base) {
    return ETerrainResult_Corrupt;
  }
  header = m_terrain;
  m_region_width = header->m_cell_width * (float)header->m_cells_wide;
  m_region_depth = header->m_cell_depth * (float)header->m_cells_deep;
  return ETerrainResult_Success;
}

// 0x270358 CTerrainHeightData::Query
ETerrainResult CTerrainHeightData::Query(MAv4ref position, SelectHeightCallback select_height_callback, void *context) {
	// locals in the PS2 build (incl. inlined callees):
	// ETerrainResult result;
	// struct terrain__TPlane *plane;
	// MAreal x;
	// MAreal z;
	// struct MAv4 plane_equation;
	// struct TTree *tree_begin;
	// struct TTree *tree_end;
	// struct TTree *tree;
	// MAreal height;
  typedef bool (*HeightCallback)(float, terrain__TPlane *, void *);
  HeightCallback callback = (HeightCallback)select_height_callback;
  float pos[4];
  memcpy(pos, &position.m_Vector, sizeof(pos));
  ETerrainResult result = ETerrainResult_TerrainNotFound;
  if (!GetCellAt(pos[0], pos[2])) {
    return ETerrainResult_TerrainNotFound;
  }
  if (m_cell_type == ECellType_Empty) {
    terrain__TPlane *plane = dpl_ptr32<terrain__TPlane>(m_terrain->m_plane_base);
    if (callback(-500.0f, plane, context)) {
      result = ETerrainResult_Success;
    }
    return result;
  }
  if (m_cell_type == ECellType_OnePlane) {
    terrain__TPlane *plane = dpl_ptr32<terrain__TPlane>(m_terrain->m_plane_base) + m_cell->_anon0.m_first_tree;
    float region_z = m_region_z;
    float region_x = m_region_x;
    MAv4 plane_equation = plane->GetPlaneEquation();
    float eq[4];
    memcpy(eq, &plane_equation.m_Vector, sizeof(eq));
    float height = ((eq[3] - eq[0] * region_x) - eq[2] * region_z) / eq[1];
    if (callback(height, plane, context)) {
      result = ETerrainResult_Success;
    }
    return result;
  }
  TTree *tree = dpl_ptr32<TTree>(m_terrain->m_tree_base) + m_cell->_anon0.m_first_tree;
  TTree *tree_end = tree + m_number_of_trees;
  if (tree == tree_end) {
    return ETerrainResult_TerrainNotFound;
  }
  do {
    terrain__TPlane *plane;
    float height;
    GetPlaneAndHeightFromTree(*tree, plane, height);
    if (callback(height, plane, context)) {
      result = ETerrainResult_Success;
    }
    tree++;
  } while (tree != tree_end);
  return result;
}

// 0x2704f0 CTerrainHeightData::GetCellAt
bool CTerrainHeightData::GetCellAt(MAreal x, MAreal z) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal region_x_scaled;
	// MAreal region_z_scaled;
	// int column;
	// int row;
	// int cell_index;
	// bool split_vertical;
  THeader *header = m_terrain;
  float region_x = x - header->m_originX;
  m_region_x = region_x;
  float region_z = z - header->m_originZ;
  m_region_z = region_z;
  if (region_x < 0.0f || m_region_width <= region_x || region_z < 0.0f || !(!(m_region_depth <= region_z))) {
    return false;
  }
  float region_x_scaled = region_x * header->m_inv_scaleX;
  float region_z_scaled = region_z * header->m_inv_scaleZ;
  int32_t column = terrain_float_to_int(region_x_scaled);
  int32_t row = terrain_float_to_int(region_z_scaled);
  m_ucell_x = region_x_scaled - (float)column;
  m_ucell_z = region_z_scaled - (float)row;
  int32_t cell_index = (int32_t)((uint32_t)row * (uint32_t)header->m_cells_wide + (uint32_t)column);
  m_cell_type = terrain_cell_type(header, cell_index);
  m_cell = dpl_ptr32<TCell>(m_terrain->m_cell_base) + cell_index;
  bool split_vertical = true;
  while (m_cell_type == ECellType_Split) {
    header = m_terrain;
    TCellSplit &split = dpl_ptr32<TCellSplit>(header->m_cell_split_base)[m_cell->_anon0.m_first_tree];
    if (split_vertical) {
      if (m_ucell_x < 0.5f) {
        cell_index = split._anon0.m_top_cell_index;
        m_cell_type = terrain_cell_type(header, cell_index);
        m_ucell_x = m_ucell_x + m_ucell_x;
      } else {
        cell_index = split._anon4.m_bottom_cell_index;
        m_cell_type = terrain_cell_type(header, cell_index);
        float shifted = m_ucell_x - 0.5f;
        m_ucell_x = shifted + shifted;
      }
    } else {
      if (m_ucell_z < 0.5f) {
        cell_index = split._anon0.m_top_cell_index;
        m_cell_type = terrain_cell_type(header, cell_index);
        m_ucell_z = m_ucell_z + m_ucell_z;
      } else {
        cell_index = split._anon4.m_bottom_cell_index;
        m_cell_type = terrain_cell_type(header, cell_index);
        float shifted = m_ucell_z - 0.5f;
        m_ucell_z = shifted + shifted;
      }
    }
    m_cell = dpl_ptr32<TCell>(m_terrain->m_cell_base) + cell_index;
    split_vertical = !split_vertical;
  }
  m_number_of_trees = (int)terrain_cell_nibble(m_terrain, cell_index);
  return true;
}

// 0x270938 CTerrainHeightData::GetPlaneAndHeightFromTree
void CTerrainHeightData::GetPlaneAndHeightFromTree(struct TTree &tree, struct terrain__TPlane *&plane, MAreal &height) {
	// locals in the PS2 build (incl. inlined callees):
	// BSPIndex index;
	// struct TBranch *branch;
	// struct TLeaf *leaf;
	// MAreal x;
	// MAreal z;
	// struct MAv4 plane_equation;
  TLeaf *leaf = nullptr;
  TBranch *branch = dpl_ptr32<TBranch>(tree.m_branch_base);
  float ucell_x = m_ucell_x;
  float ucell_z = m_ucell_z;
  do {
    float value = (float)(int)branch->m_a * ucell_x + (float)(int)branch->m_b * ucell_z + (float)(int)branch->m_c;
    BSPIndex index = (-1e-05f < value) ? branch->m_left : branch->m_right;
    if (index < 0) {
      branch = dpl_ptr32<TBranch>(tree.m_branch_base) + -(int)index;
    } else {
      leaf = dpl_ptr32<TLeaf>(tree.m_leaf_base) + index;
    }
  } while (leaf == nullptr);
  terrain__TPlane *found = dpl_ptr32<terrain__TPlane>(m_terrain->m_plane_base) + leaf->m_plane;
  plane = found;
  float region_z = m_region_z;
  float region_x = m_region_x;
  MAv4 plane_equation = found->GetPlaneEquation();
  float eq[4];
  memcpy(eq, &plane_equation.m_Vector, sizeof(eq));
  height = ((eq[3] - eq[0] * region_x) - eq[2] * region_z) / eq[1];
  return;
}
