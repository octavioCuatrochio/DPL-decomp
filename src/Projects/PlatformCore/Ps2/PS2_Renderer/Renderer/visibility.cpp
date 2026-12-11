// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/visibility.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/visibility.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3225b8 modelIsVisible
bool modelIsVisible(struct PS2Viewport *viewport, struct Model *model, struct MAm4 &instanceToWorld, struct CFrustrum *occluderFrusta, ELodType lod, uint32 roomMask) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned __int128 boundingBoxData[8];
	// struct MAv4 *boundingBox;
	// ELodType lhs;
	// MAreal result;
	// struct MAv4 *points;
	// uint32 roomMask;
	if (((int)lod & 0x41f) == 0) return false;
	if (((int)lod & 0x100) != 0) return true;
	float d[4];
	for (int lane = 0; lane < 4; lane++) {
		d[lane] = AP_F4(instanceToWorld.m_Matrix.col[3])[lane] - AP_F4(viewport->cameraPosition_m.m_Vector)[lane];
		d[lane] = d[lane] * d[lane];
	}
	float distanceSquared = d[0] + d[1];
	distanceSquared = distanceSquared + d[2];
	distanceSquared = distanceSquared + d[3];
	if (360000000.0f < distanceSquared) return false; // 0x4daba950: further than ~18974 units
	struct MAv4 boundingBox[8];
	model->getBoundingBox(boundingBox);
	for (int i = 0; i < 8; i++) {
		float v[4];
		memcpy(v, AP_F4(boundingBox[i].m_Vector), sizeof v);
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(boundingBox[i].m_Vector)[lane] = AP_F4(instanceToWorld.m_Matrix.col[0])[lane] * v[0] + AP_F4(instanceToWorld.m_Matrix.col[1])[lane] * v[1]
				+ AP_F4(instanceToWorld.m_Matrix.col[2])[lane] * v[2] + AP_F4(instanceToWorld.m_Matrix.col[3])[lane] * v[3];
		}
	}
	if (occluderFrusta == nullptr) return true;
	if (!occluderFrusta->IsBoxInFrustrum(boundingBox)) return false;
	if (occluderFrusta->IsBoxAntiOccluded(boundingBox, roomMask)) return false;
	return !occluderFrusta->IsBoxOccluded(boundingBox);
}

// 0x322700 clearVisibilityCache
void clearVisibilityCache() {
  return;
}

