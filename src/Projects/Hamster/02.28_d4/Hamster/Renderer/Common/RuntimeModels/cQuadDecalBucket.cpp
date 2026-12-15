// STATUS: PORTED (retest 2026-12-11: RESULT OK; earlier tester-gap notes resolved) untested: 0x2c4670 0x2c60b0 (reviewed vs asm)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/cQuadDecalBucket.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/cQuadDecalBucket.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c4268 cQuadDecalBucket::AddQuadInternal
static void cqdb_write_vert(SStripVertexPNTC *svert, MAv4 &vert, MAv4 &normal, MAreal U, MAreal V, MAv4 &colour) {
	svert->pos[0] = AP_F4(vert.m_Vector)[0];
	svert->pos[1] = AP_F4(vert.m_Vector)[1];
	svert->pos[2] = AP_F4(vert.m_Vector)[2];
	svert->normal[0] = AP_F4(normal.m_Vector)[0];
	svert->normal[1] = AP_F4(normal.m_Vector)[1];
	float n2 = AP_F4(normal.m_Vector)[2];
	svert->uv[0] = U;
	svert->uv[1] = V;
	svert->normal[2] = n2;
	float c1 = AP_F4(colour.m_Vector)[1];
	float c2 = AP_F4(colour.m_Vector)[2];
	float c3 = AP_F4(colour.m_Vector)[3];
	svert->colour[0] = AP_F4(colour.m_Vector)[0];
	svert->colour[1] = c1;
	svert->colour[2] = c2;
	svert->colour[3] = c3;
}

// PS2 address arithmetic: (m_Next * 4 + k) * 0x30 wraps at 32 bits and is added to the buffer address
static SStripVertexPNTC *cqdb_vert_ptr(SStripVertexPNTC *verts, uint32_t next, uint32_t k) {
	uint32_t byteOffset = (next * 4u + k) * 0x30u;
	return (SStripVertexPNTC *)((char *)verts + (int64_t)(int32_t)byteOffset);
}

void cQuadDecalBucket::AddQuadInternal(struct MAv4 &vert1, struct MAv4 &normal1, MAreal U1, MAreal V1, struct MAv4 &colour1, struct MAv4 &vert2, struct MAv4 &normal2, MAreal U2, MAreal V2, struct MAv4 &colour2, struct MAv4 &vert3, struct MAv4 &normal3, MAreal U3, MAreal V3, struct MAv4 &colour3, struct MAv4 &vert4, struct MAv4 &normal4, MAreal U4, MAreal V4, struct MAv4 &colour4) {
	cqdb_write_vert(cqdb_vert_ptr(this->m_Verts, this->m_Next, 0), vert1, normal1, U1, V1, colour1);
	cqdb_write_vert(cqdb_vert_ptr(this->m_Verts, this->m_Next, 1), vert2, normal2, U2, V2, colour2);
	cqdb_write_vert(cqdb_vert_ptr(this->m_Verts, this->m_Next, 2), vert3, normal3, U3, V3, colour3);
	cqdb_write_vert(cqdb_vert_ptr(this->m_Verts, this->m_Next, 3), vert4, normal4, U4, V4, colour4);
}

// 0x2c4570 cQuadDecalBucket::Draw
void cQuadDecalBucket::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &transform, struct sPassLightsAround *pcopylight, bool dolighting, bool dovisibilitytest, uint whichsubstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLitRunTimeModelInstance inst;
	// uint128_t t2;
	// uint128_t t1;
	// unsigned int nContainerID;
	// unsigned int nId;
	auto *transform__p = &transform;
  unsigned __int128 auVar1;
  SLitRunTimeModelInstance inst;
  
  if (this->m_nQuads == 0) {
    return;
  }
  auVar1 = ZEXT416(0x3f800000) << 0x20 | ZEXT416(0x3f800000);
  AP_F4(inst.colour.m_Vector)[0] = AP_LN<0,4>(auVar1);
  AP_F4(inst.colour.m_Vector)[1] = AP_LN<4,4>(auVar1);
  AP_F4(inst.colour.m_Vector)[2] = 1.0f;
  AP_F4(inst.colour.m_Vector)[3] = 0.0f;
  inst.roomMask = 1;
  inst.distanceFromCamera = 0.0f;
  if (pcopylight != (sPassLightsAround *)0x0) {
    if (!dolighting) {
      inst.hModel.handle_m = (this->m_hModel).handle_m;
      goto LAB_002c45f8;
    }
    auVar1 = (unsigned __int128)(*(uint8_t (*) [16])(pcopylight->ambColour).m_Vector);
    AP_F4(inst.light.vDir.m_Vector)[0] = AP_F4((pcopylight->light).vDir.m_Vector)[0];
    AP_F4(inst.light.vDir.m_Vector)[1] = AP_F4((pcopylight->light).vDir.m_Vector)[1];
    AP_F4(inst.light.vDir.m_Vector)[2] = AP_F4((pcopylight->light).vDir.m_Vector)[2];
    AP_F4(inst.light.vDir.m_Vector)[3] = AP_F4((pcopylight->light).vDir.m_Vector)[3];
    AP_F4(inst.light.vColour.m_Vector)[0] = AP_F4((pcopylight->light).vColour.m_Vector)[0];
    AP_F4(inst.light.vColour.m_Vector)[1] = AP_F4((pcopylight->light).vColour.m_Vector)[1];
    AP_F4(inst.light.vColour.m_Vector)[2] = AP_F4((pcopylight->light).vColour.m_Vector)[2];
    AP_F4(inst.light.vColour.m_Vector)[3] = AP_F4((pcopylight->light).vColour.m_Vector)[3];
    inst.eConfig = pcopylight->eConfig;
    AP_F4(inst.ambColour.m_Vector)[0] = AP_LN<0,4>(auVar1);
    AP_F4(inst.ambColour.m_Vector)[1] = AP_LN<4,4>(auVar1);
    AP_F4(inst.ambColour.m_Vector)[2] = AP_LN<8,4>(auVar1);
    AP_F4(inst.ambColour.m_Vector)[3] = AP_LN<12,4>(auVar1);
  }
  inst.hModel.handle_m = (this->m_hModel).handle_m;
LAB_002c45f8:
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[3])[0] = AP_F4((transform__p->m_Matrix).col[3])[0];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[3])[1] = AP_F4((transform__p->m_Matrix).col[3])[1];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[3])[2] = AP_F4((transform__p->m_Matrix).col[3])[2];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[3])[3] = AP_F4((transform__p->m_Matrix).col[3])[3];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[0])[0] = AP_F4((transform__p->m_Matrix).col[0])[0];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[0])[1] = AP_F4((transform__p->m_Matrix).col[0])[1];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[0])[2] = AP_F4((transform__p->m_Matrix).col[0])[2];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[0])[3] = AP_F4((transform__p->m_Matrix).col[0])[3];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[1])[0] = AP_F4((transform__p->m_Matrix).col[1])[0];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[1])[1] = AP_F4((transform__p->m_Matrix).col[1])[1];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[1])[2] = AP_F4((transform__p->m_Matrix).col[1])[2];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[1])[3] = AP_F4((transform__p->m_Matrix).col[1])[3];
  inst.nNumVerticesUsed = this->m_nQuads << 2;
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[2])[0] = AP_F4((transform__p->m_Matrix).col[2])[0];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[2])[1] = AP_F4((transform__p->m_Matrix).col[2])[1];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[2])[2] = AP_F4((transform__p->m_Matrix).col[2])[2];
  AP_F4(inst.mtxWorldTransform.m_Matrix.col[2])[3] = AP_F4((transform__p->m_Matrix).col[2])[3];
  inst.whichSubstance = whichsubstance;
  if ((pcopylight == (sPassLightsAround *)0x0) || (!dolighting)) {
    ((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::AddRunTimeModelInstance((SRunTimeModelInstance *)&inst);
  }
  else {
    ((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::AddRunTimeModelInstance(&inst);
  }
  return;
}

// 0x2c4670 cRMMQuadDecalBucket::AddQuad
void cRMMQuadDecalBucket::AddQuad(MAv4ref position, MAv4ref normal, MAreal size) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  uint uVar1;
  PackedQuad *pPVar2;
  
  uVar1 = (uint)this->m_bin;
  if ((this->m_quad_bin[uVar1].m_num_quads == this->m_quad_bin[uVar1].m_max_quads) || (this->m_quad_bin[uVar1].m_fade_step < 10)) {
    uVar1 = (uVar1 + 1) % 5;
    this->m_bin = (uint8)uVar1;
    this->m_quad_bin[uVar1].m_num_quads = '\0';
  }
  pPVar2 = this->m_quad_bin[this->m_bin].m_quads + this->m_quad_bin[this->m_bin].m_num_quads;
  pPVar2->m_position[1] = AP_F4(position.m_Vector)[1];
  pPVar2->m_position[2] = AP_F4(position.m_Vector)[2];
  pPVar2->m_normal[0] = (signed char)(int)(AP_F4(normal.m_Vector)[0] * 127.0f);
  pPVar2->m_normal[1] = (signed char)(int)(AP_F4(normal.m_Vector)[1] * 127.0f);
  pPVar2->m_normal[2] = (signed char)(int)(AP_F4(normal.m_Vector)[2] * 127.0f);
  pPVar2->m_position[0] = AP_F4(position.m_Vector)[0];
  pPVar2->m_size = (uint8)(int)((size * 255.0f) / this->m_max_quad_size);
  this->m_quad_bin[this->m_bin].m_time_to_live = 1000;
  this->m_quad_bin[this->m_bin].m_fade_step = '\n';
  this->m_quad_bin[this->m_bin].m_num_quads = this->m_quad_bin[this->m_bin].m_num_quads + '\x01';
  this->UpdateRTModel(this->m_bin);
  return;
}

// 0x2c4810 cRMMQuadDecalBucket::UpdateRTModel
void cRMMQuadDecalBucket::UpdateRTModel(uint8 bin) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal alpha;
	// struct SStripVertexPNTC *vb;
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	// uint8 q;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	IRuntimeModelModule *rtm = this->m_rtm_quads.m_pPointer;
	float alpha = (float)this->m_quad_bin[bin].m_fade_step * 0.1f;
	MAv4 colourv;
	AP_SET4(colourv.m_Vector, 1.0f, 1.0f, 1.0f, alpha);
	SStripVertexPNTC *vb = rtm->GetVertexPointer();
	if (this->m_quad_bin[bin].m_num_quads != 0) {
		uint8 q = 0;
		while (true) {
			PackedQuad *pq = this->m_quad_bin[bin].m_quads + q;
			MAv4 positionv;
			AP_SET4(positionv.m_Vector, pq->m_position[0], pq->m_position[1], pq->m_position[2], 1.0f);
			MAv4 normalv;
			AP_SET4(normalv.m_Vector, (float)(int)pq->m_normal[0] * 0.007874016f, (float)(int)pq->m_normal[1] * 0.007874016f, (float)(int)pq->m_normal[2] * 0.007874016f, 0.0f);
			MAv4ref position;
			position.m_Vector = positionv.m_Vector;
			MAv4ref normal;
			normal.m_Vector = normalv.m_Vector;
			MAv4ref colour;
			colour.m_Vector = colourv.m_Vector;
			float size = (float)pq->m_size * this->m_max_quad_size * 0.003921569f;
			this->UpdateQuad(vb + q * 4, position, normal, size, colour);
			q = (uint8)(q + 1);
			if (this->m_quad_bin[bin].m_num_quads <= q) {
				break;
			}
		}
	}
	this->m_rtm_quads.m_pPointer->UpdateModel((int)this->m_quad_bin[bin].m_rtm, (int)((uint)this->m_quad_bin[bin].m_num_quads << 2));}

// 0x2c4a20 cRMMQuadDecalBucket::UpdateQuad
void cRMMQuadDecalBucket::UpdateQuad(struct SStripVertexPNTC *vb, MAv4ref position, MAv4ref normal, MAreal size, MAv4ref colour) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 x;
	// struct MAv4 y;
	// struct MAv4 z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  MAv4ref norm;
  MAv4ref norm_00;
  MAv4ref norm_01;
  MAv4ref norm_02;
  MAreal u;
  float fVar12;
  float fVar13;
  MAv4ref pos;
  float fVar14;
  float fVar15;
  float fVar16;
  MAv4ref pos_00;
  MAv4ref pos_01;
  MAv4ref pos_02;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  MAv4 y;
  
  fVar14 = AP_F4(normal.m_Vector)[0];
  fVar15 = AP_F4(normal.m_Vector)[1];
  fVar16 = AP_F4(normal.m_Vector)[2];
  fVar20 = vu0_rsqrt(1.0f, fVar14 * fVar14 + fVar15 * fVar15 + fVar16 * fVar16);
  fVar14 = fVar14 * fVar20;
  fVar15 = fVar15 * fVar20;
  fVar16 = fVar16 * fVar20;
  fVar20 = AP_F4(normal.m_Vector)[3] * fVar20;
  if (ABS(fVar14) < ABS(fVar15)) {
    fVar17 = fVar15 * 0.0f - fVar16 * 0.0f;
    fVar18 = fVar16 * 1.0f - fVar14 * 0.0f;
    fVar19 = fVar14 * 0.0f - fVar15 * 1.0f;
    fVar21 = vu0_rsqrt(1.0f, fVar17 * fVar17 + fVar18 * fVar18 + fVar19 * fVar19);
    AP_F4(y.m_Vector)[0] = fVar17 * fVar21;
    AP_F4(y.m_Vector)[1] = fVar18 * fVar21;
    AP_F4(y.m_Vector)[2] = fVar19 * fVar21;
    AP_F4(y.m_Vector)[3] = fVar21 * 0.0f;
    fVar17 = AP_F4(y.m_Vector)[1] * fVar16 - fVar15 * AP_F4(y.m_Vector)[2];
    fVar18 = AP_F4(y.m_Vector)[2] * fVar14 - fVar16 * AP_F4(y.m_Vector)[0];
    fVar19 = AP_F4(y.m_Vector)[0] * fVar15 - fVar14 * AP_F4(y.m_Vector)[1];
    fVar21 = 0.0f;
  }
  else {
    fVar17 = fVar16 * 1.0f - fVar15 * 0.0f;
    fVar18 = fVar14 * 0.0f - fVar16 * 0.0f;
    fVar19 = fVar15 * 0.0f - fVar14 * 1.0f;
    fVar21 = vu0_rsqrt(1.0f, fVar17 * fVar17 + fVar18 * fVar18 + fVar19 * fVar19);
    fVar17 = fVar17 * fVar21;
    fVar18 = fVar18 * fVar21;
    fVar19 = fVar19 * fVar21;
    fVar21 = fVar21 * 0.0f;
    AP_F4(y.m_Vector)[0] = fVar15 * fVar19 - fVar18 * fVar16;
    AP_F4(y.m_Vector)[1] = fVar16 * fVar17 - fVar19 * fVar14;
    AP_F4(y.m_Vector)[2] = fVar14 * fVar18 - fVar17 * fVar15;
    AP_F4(y.m_Vector)[3] = 0.0f;
  }
  fVar12 = this->m_zbias;
  fVar1 = AP_F4(position.m_Vector)[0] + fVar14 * fVar12;
  fVar2 = AP_F4(position.m_Vector)[1] + fVar15 * fVar12;
  fVar4 = AP_F4(position.m_Vector)[2] + fVar16 * fVar12;
  fVar6 = AP_F4(position.m_Vector)[3] + fVar20 * fVar12;
  fVar13 = size * 0.5f;
  this->m_zbias = fVar12 + 0.0001f;
  fVar8 = AP_F4(y.m_Vector)[0] * fVar13;
  fVar9 = AP_F4(y.m_Vector)[1] * fVar13;
  fVar10 = AP_F4(y.m_Vector)[2] * fVar13;
  fVar11 = AP_F4(y.m_Vector)[3] * fVar13;
  if (0.009f < fVar12 + 0.0001f) {
    this->m_zbias = 0.008f;
  }
  fVar12 = fVar1 + fVar17 * fVar13;
  fVar3 = fVar2 + fVar18 * fVar13;
  fVar5 = fVar4 + fVar19 * fVar13;
  fVar7 = fVar6 + fVar21 * fVar13;
  u = 1.0f;
  AP_F4(pos_00.m_Vector)[1] = fVar3 + fVar9;
  AP_F4(pos_00.m_Vector)[0] = fVar12 + fVar8;
  AP_F4(pos_00.m_Vector)[2] = fVar5 + fVar10;
  AP_F4(pos_00.m_Vector)[3] = fVar7 + fVar11;
  AP_F4(norm.m_Vector)[1] = fVar15;
  AP_F4(norm.m_Vector)[0] = fVar14;
  AP_F4(norm.m_Vector)[2] = fVar16;
  AP_F4(norm.m_Vector)[3] = fVar20;
  this->SetVert(*(vb), pos_00, norm, 1.0f, 0.0f, colour);
  fVar1 = fVar1 - fVar17 * fVar13;
  fVar2 = fVar2 - fVar18 * fVar13;
  fVar4 = fVar4 - fVar19 * fVar13;
  fVar6 = fVar6 - fVar21 * fVar13;
  AP_F4(pos.m_Vector)[1] = fVar2 + fVar9;
  AP_F4(pos.m_Vector)[0] = fVar1 + fVar8;
  AP_F4(pos.m_Vector)[2] = fVar4 + fVar10;
  AP_F4(pos.m_Vector)[3] = fVar6 + fVar11;
  AP_F4(norm_00.m_Vector)[1] = fVar15;
  AP_F4(norm_00.m_Vector)[0] = fVar14;
  AP_F4(norm_00.m_Vector)[2] = fVar16;
  AP_F4(norm_00.m_Vector)[3] = fVar20;
  this->SetVert(*(vb + 1), pos, norm_00, 0.0f, 0.0f, colour);
  AP_F4(pos_02.m_Vector)[1] = fVar3 - fVar9;
  AP_F4(pos_02.m_Vector)[0] = fVar12 - fVar8;
  AP_F4(pos_02.m_Vector)[2] = fVar5 - fVar10;
  AP_F4(pos_02.m_Vector)[3] = fVar7 - fVar11;
  AP_F4(norm_01.m_Vector)[1] = fVar15;
  AP_F4(norm_01.m_Vector)[0] = fVar14;
  AP_F4(norm_01.m_Vector)[2] = fVar16;
  AP_F4(norm_01.m_Vector)[3] = fVar20;
  this->SetVert(*(vb + 2), pos_02, norm_01, u, u, colour);
  AP_F4(pos_01.m_Vector)[1] = fVar2 - fVar9;
  AP_F4(pos_01.m_Vector)[0] = fVar1 - fVar8;
  AP_F4(pos_01.m_Vector)[2] = fVar4 - fVar10;
  AP_F4(pos_01.m_Vector)[3] = fVar6 - fVar11;
  AP_F4(norm_02.m_Vector)[1] = fVar15;
  AP_F4(norm_02.m_Vector)[0] = fVar14;
  AP_F4(norm_02.m_Vector)[2] = fVar16;
  AP_F4(norm_02.m_Vector)[3] = fVar20;
  this->SetVert(*(vb + 3), pos_01, norm_02, 0.0f, u, colour);
  return;
}

// 0x2c4cb8 cRMMQuadDecalBucket::Step
void cRMMQuadDecalBucket::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 b;
	for (uint b = 0; b < 5; b++) {
		QuadBin &bin = this->m_quad_bin[b];
		if (bin.m_time_to_live != 0) {
			uint32 ttl = bin.m_time_to_live - 1;
			bin.m_time_to_live = ttl;
			if (ttl == 0) {
				if (bin.m_fade_step == 0) {
					bin.m_num_quads = 0;
				} else {
					bin.m_fade_step = (uint8)(bin.m_fade_step - 1);
					bin.m_time_to_live = 100;
					this->UpdateRTModel((uint8)b);
				}
			}
		}
	}}

// 0x2c5c90 cQuadDecalBucket::cQuadDecalBucket
cQuadDecalBucket::cQuadDecalBucket(uint nquads, PI_MODEL_HANDLE hModel, struct PI_MATERIAL_HANDLE hMat, struct CAutoPtr_IModelContainer_int_ piMC, struct SStripVertexPNTC *pBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// uint j;
	this->m_hModel = hModel;
	this->m_hMat = hMat;
	this->m_piMC = piMC;
	this->m_MaxQuads = nquads;
	this->m_Verts = pBuffer;
	this->m_selfallocatedbuffer = false;
	if (pBuffer == nullptr) {
		this->m_Verts = (SStripVertexPNTC *)operator_new___((nquads << 2) * 0x30u, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/cQuadDecalBucket.cpp", 0xf);
		this->m_selfallocatedbuffer = true;
	}
	this->m_Next = 0;
	this->m_nQuads = 0;
	if (this->m_MaxQuads != 0) {
		uint32_t i = 0;
		do {
			for (uint32_t j = 0; j < 4; j++) {
				SStripVertexPNTC *v = cqdb_vert_ptr(this->m_Verts, i, j);
				v->colour[0] = 1.0f;
				v->colour[1] = 1.0f;
				v->colour[2] = 1.0f;
				v->colour[3] = 1.0f;
			}
			i++;
		} while (i < this->m_MaxQuads);
	}}

// 0x2c5d88 cQuadDecalBucket::~cQuadDecalBucket
cQuadDecalBucket::~cQuadDecalBucket() {
  if (this->m_selfallocatedbuffer != false) {
    if (this->m_Verts == nullptr) {
      this->m_Verts = nullptr;
    }
    else {
      __builtin_vec_delete(this->m_Verts);
      this->m_Verts = nullptr;
    }
  }
  return;
}

// 0x2c5de8 cQuadDecalBucket::AddQuad
void cQuadDecalBucket::AddQuad(struct MAv4 &vert1, struct MAv4 &normal1, MAreal U1, MAreal V1, struct MAv4 &colour1, struct MAv4 &vert2, struct MAv4 &normal2, MAreal U2, MAreal V2, struct MAv4 &colour2, struct MAv4 &vert3, struct MAv4 &normal3, MAreal U3, MAreal V3, struct MAv4 &colour3, struct MAv4 &vert4, struct MAv4 &normal4, MAreal U4, MAreal V4, struct MAv4 &colour4) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &normal3;
	// struct MAv4 &colour3;
	// struct MAv4 &vert4;
	// struct MAv4 &normal4;
	// struct MAv4 &colour4;
	auto *vert1__p = &vert1;
	auto *normal1__p = &normal1;
	auto *colour1__p = &colour1;
	auto *vert2__p = &vert2;
	auto *normal2__p = &normal2;
	auto *colour2__p = &colour2;
	auto *vert3__p = &vert3;
	auto *normal3__p = &normal3;
	auto *colour3__p = &colour3;
	auto *vert4__p = &vert4;
	auto *normal4__p = &normal4;
	auto *colour4__p = &colour4;
  uint uVar1;
  
  this->AddQuadInternal(*(vert1__p), *(normal1__p), U1, V1, *(colour1__p), *(vert2__p), *(normal2__p), U2, V2, *(colour2__p), *(vert3__p), *(normal3__p), U3, V3, *(colour3__p), *(vert4__p), *(normal4__p), U4, V4, *(colour4__p));
  uVar1 = this->m_Next + 1;
  this->m_Next = uVar1;
  if (this->m_MaxQuads <= uVar1) {
    this->m_Next = 0;
  }
  uVar1 = this->m_nQuads + 1;
  this->m_nQuads = uVar1;
  if (this->m_MaxQuads < uVar1) {
    this->m_nQuads = this->m_MaxQuads;
  }
  this->Update();
  return;
}

// 0x2c5e78 cQuadDecalBucket::AddQuadNoUpdate
void cQuadDecalBucket::AddQuadNoUpdate(struct MAv4 &vert1, struct MAv4 &normal1, MAreal U1, MAreal V1, struct MAv4 &colour1, struct MAv4 &vert2, struct MAv4 &normal2, MAreal U2, MAreal V2, struct MAv4 &colour2, struct MAv4 &vert3, struct MAv4 &normal3, MAreal U3, MAreal V3, struct MAv4 &colour3, struct MAv4 &vert4, struct MAv4 &normal4, MAreal U4, MAreal V4, struct MAv4 &colour4) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &normal3;
	// struct MAv4 &colour3;
	// struct MAv4 &vert4;
	// struct MAv4 &normal4;
	// struct MAv4 &colour4;
	auto *vert1__p = &vert1;
	auto *normal1__p = &normal1;
	auto *colour1__p = &colour1;
	auto *vert2__p = &vert2;
	auto *normal2__p = &normal2;
	auto *colour2__p = &colour2;
	auto *vert3__p = &vert3;
	auto *normal3__p = &normal3;
	auto *colour3__p = &colour3;
	auto *vert4__p = &vert4;
	auto *normal4__p = &normal4;
	auto *colour4__p = &colour4;
  uint uVar1;
  
  this->AddQuadInternal(*(vert1__p), *(normal1__p), U1, V1, *(colour1__p), *(vert2__p), *(normal2__p), U2, V2, *(colour2__p), *(vert3__p), *(normal3__p), U3, V3, *(colour3__p), *(vert4__p), *(normal4__p), U4, V4, *(colour4__p));
  uVar1 = this->m_Next + 1;
  this->m_Next = uVar1;
  if (this->m_MaxQuads <= uVar1) {
    this->m_Next = 0;
  }
  uVar1 = this->m_nQuads + 1;
  this->m_nQuads = uVar1;
  if (this->m_MaxQuads < uVar1) {
    this->m_nQuads = this->m_MaxQuads;
  }
  return;
}

// 0x2c5f00 cQuadDecalBucket::Update
void cQuadDecalBucket::Update() {
  this->Update(CAutoPtr_IModelContainer_int_{(decltype(CAutoPtr_IModelContainer_int_::m_pPointer))((this->m_piMC).m_pPointer)});
  return;
}

// 0x2c5f20 cQuadDecalBucket::Update
void cQuadDecalBucket::Update(struct CAutoPtr_IModelContainer_int_ piToMC) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SUpdateModel updater;
	// unsigned int nContainerID;
	// unsigned int nId;
  SUpdateModel updater;
  
  updater.hModel.handle_m = (this->m_hModel).handle_m;
  updater.pVertices = this->m_Verts;
  updater.nNumVertices = this->m_nQuads << 2;
  ((piToMC.m_pPointer))->UpdateModel(&updater);
  return;
}

// 0x2c5f80 cRMMQuadDecalBucket::cRMMQuadDecalBucket
cRMMQuadDecalBucket::cRMMQuadDecalBucket() {
  QuadBin *pQVar1;
  int iVar2;
  
  (this->m_rtm_quads).m_pPointer = nullptr;
  iVar2 = 4;
  this->m_max_quad_size = 1.0f;
  pQVar1 = this->m_quad_bin;
  do {
    pQVar1->m_quads = nullptr;
    iVar2 = iVar2 + -1;
    pQVar1->m_rtm = '\0';
    pQVar1->m_max_quads = '\0';
    pQVar1->m_num_quads = '\0';
    pQVar1->m_fade_step = '\0';
    pQVar1->m_time_to_live = 0;
    pQVar1 = pQVar1 + 1;
  } while (iVar2 != -1);
  AP_SET4((this->m_identity).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_zbias = 0.008f;
  AP_SET4((this->m_identity).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  this->m_bin = '\0';
  AP_SET4((this->m_identity).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_identity).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
}

// 0x2c6018 cRMMQuadDecalBucket::~cRMMQuadDecalBucket
cRMMQuadDecalBucket::~cRMMQuadDecalBucket() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_rtm_quads);
	for (uint i = 0; i < 5; i++) {
		if (this->m_quad_bin[i].m_quads != nullptr) {
			__builtin_vec_delete(this->m_quad_bin[i].m_quads);
		}
	}}

// 0x2c60b0 cRMMQuadDecalBucket::Initialise
void cRMMQuadDecalBucket::Initialise(uint32 num_quads, MAreal max_quad_size, struct PI_MATERIAL_HANDLE material_handle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 quads_per_bin;
	// uint8 i;
	this->m_max_quad_size = max_quad_size;
	uint32 perBin = num_quads / 5;
	uint8 quads_per_bin = (uint8)perBin;
	this->m_rtm_quads = ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)4, 5, (int)((uint)quads_per_bin << 2), material_handle);
	for (uint8 i = 0; i < 5; i++) {
		this->m_quad_bin[i].m_rtm = i;
		this->m_quad_bin[i].m_max_quads = quads_per_bin;
		this->m_quad_bin[i].m_quads = (PackedQuad *)operator_new___((uint)quads_per_bin << 4, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/cQuadDecalBucket.cpp", 0xe9);
	}}

// 0x2c6190 cRMMQuadDecalBucket::SetVert
void cRMMQuadDecalBucket::SetVert(struct SStripVertexPNTC &vert, MAv4ref pos, MAv4ref norm, MAreal u, MAreal v, MAv4ref colour) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  vert.colour[3] = AP_F4(colour.m_Vector)[3];
  vert.pos[0] = AP_F4(pos.m_Vector)[0];
  vert.pos[1] = AP_F4(pos.m_Vector)[1];
  vert.pos[2] = AP_F4(pos.m_Vector)[2];
  vert.normal[0] = AP_F4(norm.m_Vector)[0];
  vert.normal[1] = AP_F4(norm.m_Vector)[1];
  vert.normal[2] = AP_F4(norm.m_Vector)[2];
  vert.uv[0] = u;
  vert.uv[1] = v;
  vert.colour[0] = AP_F4(colour.m_Vector)[0];
  vert.colour[1] = AP_F4(colour.m_Vector)[1];
  vert.colour[2] = AP_F4(colour.m_Vector)[2];
  return;
}

// 0x2c6250 cRMMQuadDecalBucket::Draw
void cRMMQuadDecalBucket::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 b;
	for (uint8 b = 0; b < 5; b++) {
		if (this->m_quad_bin[b].m_time_to_live != 0) {
			this->m_rtm_quads.m_pPointer->DrawModel((int)this->m_quad_bin[b].m_rtm, &this->m_identity, piViewport, 0);
		}
	}}

