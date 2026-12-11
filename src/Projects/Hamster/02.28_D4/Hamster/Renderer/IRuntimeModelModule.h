// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_D4/Hamster/Renderer/IRuntimeModelModule.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Renderer/IRuntimeModelModule.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39a6d0 SetSStripVertexPNTC
void SetSStripVertexPNTC(struct SStripVertexPNTC *vertex, MAv4ref position, MAv4ref normal, MAv2ref texcoords, MAv4ref colour) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float fVar1;
  
  vertex->pos[2] = AP_F4(position.m_Vector)[2];
  vertex->normal[2] = AP_F4(normal.m_Vector)[2];
  vertex->normal[0] = AP_F4(normal.m_Vector)[0];
  vertex->normal[1] = AP_F4(normal.m_Vector)[1];
  vertex->pos[0] = AP_F4(position.m_Vector)[0];
  vertex->pos[1] = AP_F4(position.m_Vector)[1];
  vertex->uv[0] = (texcoords.m_Vector).v[0];
  fVar1 = (texcoords.m_Vector).v[1];
  vertex->colour[3] = AP_F4(colour.m_Vector)[3];
  vertex->uv[1] = fVar1;
  vertex->colour[0] = AP_F4(colour.m_Vector)[0];
  vertex->colour[1] = AP_F4(colour.m_Vector)[1];
  vertex->colour[2] = AP_F4(colour.m_Vector)[2];
  return;
}

