// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Sfx/sfxSkidmarks.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxSkidmarks.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x210c20 CVSkidmark::Step
void CVSkidmark::Step(struct MAv4 unused0, MAv4ref position, MAv4ref ground_normal, struct MAv4 tangent) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal segment_length;
	// bool add_quads;
	// MAreal result;
	// MAreal dummy;
	// MAreal max_distance;
	// struct VertPair *degen;
  EState__482_9958 skid_state;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAv4ref tangent_00;
  MAv4ref tangent_01;
  MAv4ref tangent_02;
  MAv4ref position_00;
  bool add_quads;
  uint16_t x;
  uint16_t y;
  uint16_t z;
  uint8_t u;
  uint8_t alpha;
  uint32_t uVar12;
  VertPair *degen;
  MAv4ref position_01;
  float fVar13;
  MAreal segment_length;
  float fVar14;
  float fVar15;
  float current_direction_y;
  float fVar17;
  float current_direction_z;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  
  if (this->m_is_available_delay != 0) {
    this->m_is_available_delay = this->m_is_available_delay - 1;
  }
  skid_state = this->m_skid_state;
  if (skid_state == EState_NotSkidding) {
    return;
  }
  fVar14 = AP_F4(tangent.m_Vector)[0];
  fVar15 = AP_F4(tangent.m_Vector)[1];
  fVar17 = AP_F4(tangent.m_Vector)[2];
  if (fVar14 * fVar14 + fVar15 * fVar15 + fVar17 * fVar17 + AP_F4(tangent.m_Vector)[3] * AP_F4(tangent.m_Vector)[3] < 9.9999994e-11f) {
    return;
  }
  fVar22 = 1.0f / SQRT(fVar14 * fVar14 + fVar15 * fVar15 + fVar17 * fVar17);
  fVar14 = fVar14 * fVar22;
  fVar15 = fVar15 * fVar22;
  fVar17 = fVar17 * fVar22;
  fVar20 = AP_F4(position.m_Vector)[1];
  fVar21 = AP_F4(position.m_Vector)[2];
  fVar19 = AP_F4(position.m_Vector)[0];
  fVar22 = fVar20 * fVar17 - fVar15 * fVar21;
  fVar2 = fVar21 * fVar14 - fVar17 * fVar19;
  fVar3 = fVar19 * fVar15 - fVar14 * fVar20;
  if (fVar22 * fVar22 + fVar2 * fVar2 + fVar3 * fVar3 + 0.0f < 9.9999994e-11f) {
    return;
  }
  segment_length = 0.0f;
  add_quads = true;
  fVar22 = AP_F4(unused0.m_Vector)[0] + fVar19 * 0.1f;
  fVar2 = AP_F4(unused0.m_Vector)[1] + fVar20 * 0.1f;
  fVar3 = AP_F4(unused0.m_Vector)[2] + fVar21 * 0.1f;
  fVar19 = AP_F4(unused0.m_Vector)[3] + AP_F4(position.m_Vector)[3] * 0.1f;
  AP_SET4(position_01.m_Vector, fVar22, fVar2, fVar3, fVar19);
  if (skid_state != EState_SkidStart) {
    fVar21 = fVar22 - AP_F4((this->m_previous_position).m_Vector)[0];
    fVar4 = fVar2 - AP_F4((this->m_previous_position).m_Vector)[1];
    fVar5 = fVar3 - AP_F4((this->m_previous_position).m_Vector)[2];
    fVar20 = fVar21 * fVar21 + fVar4 * fVar4 + fVar5 * fVar5;
    if (fVar20 < 0.040000003f) {
      return;
    }
    fVar13 = 15.9f - this->m_previous_texture_U;
    if (fVar20 <= fVar13 * fVar13) {
      fVar13 = AP_F4((this->m_current_direction).m_Vector)[0];
      current_direction_y = AP_F4((this->m_current_direction).m_Vector)[1];
      current_direction_z = AP_F4((this->m_current_direction).m_Vector)[2];
      if ((0.0f <= fVar13 * fVar14 + current_direction_y * fVar15 + current_direction_z * fVar17) && (fVar21 = fVar13 * fVar21 + current_direction_y * fVar4 + current_direction_z * fVar5, ABS(fVar20 - fVar21 * fVar21) <= 0.0009f)) {
        segment_length = SQRT(fVar20);
        add_quads = false;
      }
    }
    if (skid_state != EState_SkidStart) {
      if (add_quads) {
        AP_SET4(tangent_02.m_Vector, fVar14, fVar15, fVar17, 0.0f);
        this->AddNewQuads(position_01, position, tangent_02);
        uVar12 = this->m_num_vert_pairs;
      }
      else {
        AP_SET4(position_00.m_Vector, fVar22, fVar2, fVar3, fVar19);
        AP_SET4(tangent_01.m_Vector, fVar14, fVar15, fVar17, 0.0f);
        this->ModifyLastQuad(position_00, position, tangent_01, segment_length);
        uVar12 = this->m_num_vert_pairs;
      }
      goto LAB_00210e68;
    }
  }
  AP_SET4(tangent_00.m_Vector, fVar14, fVar15, fVar17, 0.0f);
  this->AddInitialQuad(position_01, position, tangent_00);
  uVar12 = this->m_num_vert_pairs;
LAB_00210e68:
  if (uVar12 == 300) {
    degen = this->m_vertices + this->m_next_vert_pair_index;
    if (this->m_next_vert_pair_index == 299) {
      x = degen[-0xffffffff00000001].m_v1.m_x;
      y = degen[-0xffffffff00000001].m_v1.m_y;
      z = degen[-0xffffffff00000001].m_v1.m_z;
      u = degen[-0xffffffff00000001].m_u;
      alpha = degen[-0xffffffff00000001].m_alpha;
      degen->m_v0 = degen[-0xffffffff00000001].m_v0;
      (degen->m_v1).m_x = x;
      (degen->m_v1).m_y = y;
      (degen->m_v1).m_z = z;
      degen->m_u = u;
      degen->m_alpha = alpha;
    }
    else {
      this->FillInDegenerate(degen);
    }
  }
  this->UpdateSkidModel();
  return;
}

// 0x210ed8 CVSkidmark::SetVertPair
void CVSkidmark::SetVertPair(uint32_t index, MAv4ref Lpos, MAv4ref Rpos, MAv4ref normal, MAreal U, MAv4ref colour) {
	// locals in the PS2 build (incl. inlined callees):
	// int z;
	// int y;
	// int x;
	// MAreal result;
  VertPair *pVVar1;
  int iVar2;
  int iVar3;
  int z2;
  int x2;
  
  iVar3 = (int)(AP_F4(Lpos.m_Vector)[2] * 22.7554f) + 0x1ffff;
  x2 = (int)(AP_F4(Lpos.m_Vector)[0] * 22.7554f) + 0x1ffff;
  pVVar1 = this->m_vertices + index;
  z2 = (int)(AP_F4(Rpos.m_Vector)[2] * 22.7554f) + 0x1ffff;
  iVar2 = (int)(AP_F4(Rpos.m_Vector)[0] * 22.7554f) + 0x1ffff;
  pVVar1->m_alpha = (uint8_t)(int)(AP_F4(colour.m_Vector)[3] * 255.0f);
  (pVVar1->m_v0).m_y =
       (short)(int)(AP_F4(Lpos.m_Vector)[1] * 27.3f) + 0x555U & 0xfff | (ushort)(iVar3 >> 2) & 0xc000
       | (ushort)(x2 >> 4) & 0x3000;
  (pVVar1->m_v0).m_z = (uint16_t)iVar3;
  (pVVar1->m_v1).m_y =
       (short)(int)(AP_F4(Rpos.m_Vector)[1] * 27.3f) + 0x555U & 0xfff | (ushort)(z2 >> 2) & 0xc000
       | (ushort)(iVar2 >> 4) & 0x3000;
  (pVVar1->m_v1).m_z = (uint16_t)z2;
  pVVar1->m_u = (uint8_t)(int)(U * 16.0f);
  (pVVar1->m_v0).m_x = (uint16_t)x2;
  (pVVar1->m_v1).m_x = (uint16_t)iVar2;
  return;
}

// 0x211050 CVSkidmark::AddInitialQuad
void CVSkidmark::AddInitialQuad(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent) {
	float posX = AP_F4(position.m_Vector)[0];
	float posY = AP_F4(position.m_Vector)[1];
	struct VertPair *degen = nullptr;
	uint32_t index = this->m_next_vert_pair_index;
	float tangentX = AP_F4(tangent.m_Vector)[0];
	float tangentY = AP_F4(tangent.m_Vector)[1];
	float tangentZ = AP_F4(tangent.m_Vector)[2];
	if (index - 1 < 0x128) {
		degen = this->m_vertices + index;
		if (this->m_num_vert_pairs != 300) {
			this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
		}
		this->m_next_vert_pair_index = (this->m_next_vert_pair_index + 1) % 300;
	} else {
		while (index != 0) {
			this->m_vertices[this->m_next_vert_pair_index] = this->m_vertices[this->m_next_vert_pair_index - 1];
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			index = (this->m_next_vert_pair_index + 1) % 300;
			this->m_next_vert_pair_index = index;
		}
	}
	float sideX = AP_F4(ground_normal.m_Vector)[1] * tangentZ - tangentY * AP_F4(ground_normal.m_Vector)[2];
	float sideY = AP_F4(ground_normal.m_Vector)[2] * tangentX - tangentZ * AP_F4(ground_normal.m_Vector)[0];
	float sideZ = AP_F4(ground_normal.m_Vector)[0] * tangentY - tangentX * AP_F4(ground_normal.m_Vector)[1];
	float width = this->m_skid_width;
	float sideScale = 1.0f / SQRT(sideX * sideX + sideY * sideY + sideZ * sideZ);
	sideX = sideX * sideScale * width;
	sideY = sideY * sideScale * width;
	sideZ = sideZ * sideScale * width;
	float posZ = AP_F4(position.m_Vector)[2];
	float posW = AP_F4(position.m_Vector)[3];
	MAv4 Rpos;
	AP_SET4(Rpos.m_Vector, posX - sideX, posY - sideY, posZ - sideZ, posW - 0.0f);
	MAv4 Lpos;
	AP_SET4(Lpos.m_Vector, posX + sideX, posY + sideY, posZ + sideZ, posW + 0.0f);
	MAv4 colour;
	AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_skid_alpha * this->m_alpha_ramp * 0.5f);
	this->SetVertPair(this->m_next_vert_pair_index, Lpos, Rpos, ground_normal, 0.0f, colour);
	if (this->m_num_vert_pairs != 300) {
		this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
	}
	index = (this->m_next_vert_pair_index + 1) % 300;
	this->m_next_vert_pair_index = index;
	if (index != 0) {
		// The PS2 code copies vertex index - 1 unconditionally; at index 0 that reads memory before the array.
		this->m_vertices[index] = this->m_vertices[index - 1];
	}
	if (this->m_num_vert_pairs != 300) {
		this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
	}
	index = this->m_next_vert_pair_index;
	AP_SET4((this->m_current_position).m_Vector, posX, posY, posZ, posW);
	this->m_current_texture_U = 0.0f;
	AP_SET4((this->m_current_direction).m_Vector, tangentX, tangentY, tangentZ, AP_F4(tangent.m_Vector)[3]);
	AP_SET4((this->m_previous_position).m_Vector, posX, posY, posZ, posW);
	this->m_previous_texture_U = 0.0f;
	this->m_next_vert_pair_index = (index + 1) % 300;
	if (degen != nullptr) {
		this->FillInDegenerate(degen);
	}
	this->FadeTrailingEdge();
	this->m_skid_state = EState_Skidding;
	return;
}

// 0x2112a0 CVSkidmark::ModifyLastQuad
void CVSkidmark::ModifyLastQuad(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent, MAreal segment_length) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal s;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
  uint32_t next_vert_pair_index;
  float fVar2;
  float fVar3;
  MAv4ref Rpos;
  MAv4ref Lpos;
  ulong uVar4;
  MAv4ref colour;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar2 = AP_F4(ground_normal.m_Vector)[1] * AP_F4(tangent.m_Vector)[2] -
          AP_F4(tangent.m_Vector)[1] * AP_F4(ground_normal.m_Vector)[2];
  fVar3 = AP_F4(ground_normal.m_Vector)[2] * AP_F4(tangent.m_Vector)[0] -
          AP_F4(tangent.m_Vector)[2] * AP_F4(ground_normal.m_Vector)[0];
  fVar5 = AP_F4(ground_normal.m_Vector)[0] * AP_F4(tangent.m_Vector)[1] -
          AP_F4(tangent.m_Vector)[0] * AP_F4(ground_normal.m_Vector)[1];
  fVar6 = this->m_skid_width;
  fVar7 = 1.0f / SQRT(fVar2 * fVar2 + fVar3 * fVar3 + fVar5 * fVar5);
  fVar2 = fVar2 * fVar7 * fVar6;
  fVar3 = fVar3 * fVar7 * fVar6;
  fVar6 = fVar5 * fVar7 * fVar6;
  next_vert_pair_index = this->m_next_vert_pair_index;
  uVar4 = (ulong)BITCAST(uint,this->m_skid_alpha * this->m_alpha_ramp * 0.5f) << 0x20 |
          SUB168(ZEXT416(0x3f800000),0);
  fVar5 = this->m_previous_texture_U + segment_length;
  AP_LNSET<0,8>(colour.m_Vector, SUB168(ZEXT416(0x3f800000),0) << 0x20 | SUB168(ZEXT416(0x3f800000),0));
  AP_SET4(Rpos.m_Vector, AP_F4(position.m_Vector)[0] - fVar2, AP_F4(position.m_Vector)[1] - fVar3, AP_F4(position.m_Vector)[2] - fVar6, AP_F4(position.m_Vector)[3] - 0.0f);
  AP_F4(colour.m_Vector)[2] = BITCAST(float,(int)uVar4);
  AP_F4(colour.m_Vector)[3] = BITCAST(float,(int)(uVar4 >> 0x20));
  *&(this->m_current_position).m_Vector = position.m_Vector;
  AP_SET4(Lpos.m_Vector, AP_F4(position.m_Vector)[0] + fVar2, AP_F4(position.m_Vector)[1] + fVar3, AP_F4(position.m_Vector)[2] + fVar6, AP_F4(position.m_Vector)[3] + 0.0f);
  this->m_current_texture_U = fVar5;
  this->SetVertPair(next_vert_pair_index - 1, Lpos, Rpos, ground_normal, fVar5, colour);
  return;
}

// 0x211368 CVSkidmark::AddNewQuads
void CVSkidmark::AddNewQuads(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent) {
	float posX = AP_F4(position.m_Vector)[0];
	float posY = AP_F4(position.m_Vector)[1];
	float posZ = AP_F4(position.m_Vector)[2];
	float posW = AP_F4(position.m_Vector)[3];
	float deltaX = posX - AP_F4((this->m_current_position).m_Vector)[0];
	float deltaY = posY - AP_F4((this->m_current_position).m_Vector)[1];
	float deltaZ = posZ - AP_F4((this->m_current_position).m_Vector)[2];
	float distance = SQRT(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ + 0.0f);
	if (20.0f < distance) {
		this->m_alpha_ramp = 0.0f;
		this->m_skid_state = EState_SkidStart;
		this->AddInitialQuad(position, ground_normal, tangent);
		return;
	}
	float tangentX = AP_F4(tangent.m_Vector)[0];
	float tangentY = AP_F4(tangent.m_Vector)[1];
	float tangentZ = AP_F4(tangent.m_Vector)[2];
	bool direction_change = AP_F4((this->m_current_direction).m_Vector)[0] * tangentX +
	                        AP_F4((this->m_current_direction).m_Vector)[1] * tangentY +
	                        AP_F4((this->m_current_direction).m_Vector)[2] * tangentZ < 0.0f;
	if (!(1e-05f < distance)) {
		return;
	}
	float sideX = AP_F4(ground_normal.m_Vector)[1] * tangentZ - tangentY * AP_F4(ground_normal.m_Vector)[2];
	float sideY = AP_F4(ground_normal.m_Vector)[2] * tangentX - tangentZ * AP_F4(ground_normal.m_Vector)[0];
	float sideZ = AP_F4(ground_normal.m_Vector)[0] * tangentY - tangentX * AP_F4(ground_normal.m_Vector)[1];
	uint32_t index = this->m_next_vert_pair_index;
	while (true) {
		float *current_u = &this->m_current_texture_U;
		if (0x129 < index) {
			struct VertPair *lastPair = this->m_vertices + (index - 1);
			while (index != 0) {
				this->m_vertices[this->m_next_vert_pair_index] = *lastPair;
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				index = (this->m_next_vert_pair_index + 1) % 300;
				this->m_next_vert_pair_index = index;
			}
			this->m_vertices[0] = *lastPair;
			this->NormaliseU(*current_u, this->m_vertices[0]);
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			this->m_next_vert_pair_index = (this->m_next_vert_pair_index + 1) % 300;
		}
		if (direction_change) {
			uint32_t flipIndex = this->m_next_vert_pair_index;
			struct VertPair *previousPair = this->m_vertices + (flipIndex - 1);
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			uint32_t newIndex = (this->m_next_vert_pair_index + 1) % 300;
			this->m_next_vert_pair_index = newIndex;
			struct VertPair *newPair = this->m_vertices + newIndex;
			newPair->m_v0.m_x = previousPair->m_v1.m_x;
			newPair->m_v0.m_y = previousPair->m_v1.m_y;
			newPair->m_v0.m_z = previousPair->m_v1.m_z;
			newIndex = this->m_next_vert_pair_index;
			this->m_vertices[newIndex].m_v1.m_x = previousPair->m_v0.m_x;
			this->m_vertices[newIndex].m_v1.m_y = previousPair->m_v0.m_y;
			this->m_vertices[newIndex].m_v1.m_z = previousPair->m_v0.m_z;
			this->NormaliseU(*current_u, this->m_vertices[this->m_next_vert_pair_index]);
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			direction_change = false;
			this->m_next_vert_pair_index = (this->m_next_vert_pair_index + 1) % 300;
			this->FillInDegenerate(this->m_vertices + flipIndex);
		} else {
			float textureU = this->m_current_texture_U;
			float endU = textureU + distance;
			float tangentW = AP_F4(tangent.m_Vector)[3];
			uint32_t quadIndex;
			if (endU < 15.9f) {
				MAv4 colour;
				AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_skid_alpha * this->m_alpha_ramp * 0.5f);
				float oldX = AP_F4((this->m_current_position).m_Vector)[0];
				float oldY = AP_F4((this->m_current_position).m_Vector)[1];
				float oldZ = AP_F4((this->m_current_position).m_Vector)[2];
				float oldW = AP_F4((this->m_current_position).m_Vector)[3];
				float width = this->m_skid_width;
				AP_SET4((this->m_current_position).m_Vector, posX, posY, posZ, posW);
				AP_SET4((this->m_current_direction).m_Vector, tangentX, tangentY, tangentZ, tangentW);
				float sideScale = 1.0f / SQRT(sideX * sideX + sideY * sideY + sideZ * sideZ);
				quadIndex = this->m_next_vert_pair_index;
				float offsetX = sideX * sideScale * width;
				float offsetY = sideY * sideScale * width;
				float offsetZ = sideZ * sideScale * width;
				AP_SET4((this->m_previous_position).m_Vector, oldX, oldY, oldZ, oldW);
				this->m_previous_texture_U = textureU;
				MAv4 Rpos;
				AP_SET4(Rpos.m_Vector, posX - offsetX, posY - offsetY, posZ - offsetZ, posW - 0.0f);
				MAv4 Lpos;
				AP_SET4(Lpos.m_Vector, posX + offsetX, posY + offsetY, posZ + offsetZ, posW + 0.0f);
				this->m_current_texture_U = endU;
				this->SetVertPair(quadIndex, Lpos, Rpos, ground_normal, endU, colour);
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				quadIndex = this->m_next_vert_pair_index;
				distance = 0.0f;
			} else {
				float splitLength = 15.9f - textureU;
				float alphaRamp = this->m_alpha_ramp;
				MAv4 colour;
				AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_skid_alpha * alphaRamp * 0.5f);
				float oldX = AP_F4((this->m_current_position).m_Vector)[0];
				float oldY = AP_F4((this->m_current_position).m_Vector)[1];
				float oldZ = AP_F4((this->m_current_position).m_Vector)[2];
				float oldW = AP_F4((this->m_current_position).m_Vector)[3];
				float fraction = splitLength / distance;
				float width = this->m_skid_width;
				AP_SET4((this->m_previous_position).m_Vector, oldX, oldY, oldZ, oldW);
				AP_SET4((this->m_current_direction).m_Vector, tangentX, tangentY, tangentZ, tangentW);
				float sideScale = 1.0f / SQRT(sideX * sideX + sideY * sideY + sideZ * sideZ);
				quadIndex = this->m_next_vert_pair_index;
				float splitX = oldX + (posX - oldX) * fraction;
				float splitY = oldY + (posY - oldY) * fraction;
				float splitZ = oldZ + (posZ - oldZ) * fraction;
				float splitW = oldW + (posW - oldW) * fraction;
				float offsetX = sideX * sideScale * width;
				float offsetY = sideY * sideScale * width;
				float offsetZ = sideZ * sideScale * width;
				AP_SET4((this->m_current_position).m_Vector, splitX, splitY, splitZ, splitW);
				MAv4 Rpos;
				AP_SET4(Rpos.m_Vector, splitX - offsetX, splitY - offsetY, splitZ - offsetZ, splitW - 0.0f);
				this->m_previous_texture_U = textureU;
				MAv4 Lpos;
				AP_SET4(Lpos.m_Vector, splitX + offsetX, splitY + offsetY, splitZ + offsetZ, splitW + 0.0f);
				this->m_current_texture_U = textureU + splitLength;
				this->SetVertPair(quadIndex, Lpos, Rpos, ground_normal, textureU + splitLength, colour);
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				quadIndex = (this->m_next_vert_pair_index + 1) % 300;
				this->m_next_vert_pair_index = quadIndex;
				struct VertPair *nextPair = this->m_vertices + quadIndex;
				*nextPair = nextPair[-1];
				this->NormaliseU(*current_u, *nextPair);
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				quadIndex = this->m_next_vert_pair_index;
				distance = distance - splitLength;
			}
			this->m_next_vert_pair_index = (quadIndex + 1) % 300;
		}
		this->FadeTrailingEdge();
		if (distance <= 1e-05f) {
			break;
		}
		index = this->m_next_vert_pair_index;
	}
	return;
}

// 0x2118e8 CVSkidmark::UpdateSkidModel
void CVSkidmark::UpdateSkidModel() {
	struct SStripVertexPNTC vertices[600];
	struct SUpdateModel updater;
	auto decodeX = [](uint16_t x, uint16_t y) { return (float)(int)(((uint32_t)(y & 0x3000) << 4 | (uint32_t)x) - 0x1ffff) * 0.043945614f; };
	auto decodeY = [](uint16_t y) { return (float)(int)((uint32_t)(y & 0xfff) - 0x555) * 0.03663004f; };
	auto decodeZ = [](uint16_t y, uint16_t z) { return (float)(int)(((uint32_t)(y & 0xc000) << 2 | (uint32_t)z) - 0x1ffff) * 0.043945614f; };
	updater.pVertices = vertices;
	uint32_t numVertPairs = this->m_num_vert_pairs;
	uint32_t numVertices = 0;
	if (numVertPairs != 0) {
		struct SStripVertexPNTC *vertex = vertices;
		for (uint32_t i = 0; i < numVertPairs; i++) {
			const struct VertPair &pair = this->m_vertices[i];
			vertex[0].pos[0] = decodeX(pair.m_v0.m_x, pair.m_v0.m_y);
			vertex[0].pos[1] = decodeY(pair.m_v0.m_y);
			vertex[0].pos[2] = decodeZ(pair.m_v0.m_y, pair.m_v0.m_z);
			vertex[0].normal[0] = 0.0f;
			vertex[0].normal[1] = 1.0f;
			vertex[0].normal[2] = 0.0f;
			vertex[0].uv[0] = (float)pair.m_u * 0.0625f;
			vertex[0].uv[1] = 0.0f;
			vertex[0].colour[0] = 1.0f;
			vertex[0].colour[1] = 1.0f;
			vertex[0].colour[2] = 1.0f;
			vertex[0].colour[3] = (float)pair.m_alpha * 0.003921569f;
			vertex[1].pos[0] = decodeX(pair.m_v1.m_x, pair.m_v1.m_y);
			vertex[1].pos[1] = decodeY(pair.m_v1.m_y);
			vertex[1].pos[2] = decodeZ(pair.m_v1.m_y, pair.m_v1.m_z);
			vertex[1].normal[0] = 0.0f;
			vertex[1].normal[1] = 1.0f;
			vertex[1].normal[2] = 0.0f;
			vertex[1].uv[0] = (float)pair.m_u * 0.0625f;
			vertex[1].uv[1] = 1.0f;
			vertex[1].colour[0] = 1.0f;
			vertex[1].colour[1] = 1.0f;
			vertex[1].colour[2] = 1.0f;
			vertex[1].colour[3] = (float)pair.m_alpha * 0.003921569f;
			vertex = vertex + 2;
		}
		numVertices = this->m_num_vert_pairs;
	}
	updater.hModel = this->m_model_handle;
	updater.nNumVertices = numVertices << 1;
	this->m_model_container.m_pPointer->UpdateModel(&updater);
}

// 0x211bd8 CVSkidmark::CVSkidmark
CVSkidmark::CVSkidmark(struct PI_MATERIAL_HANDLE unused0, PI_MODEL_HANDLE model_handle, struct CAutoPtr_IModelContainer_int_ model_container) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  (this->m_model_handle).handle_m = unused0.handle_m;
  this->m_skid_state = EState_NotSkidding;
  this->m_num_vert_pairs = 0;
  this->m_next_vert_pair_index = 0;
  this->m_is_available_delay = 0;
  AP_SET4((this->m_current_direction).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_model_container).m_pPointer = model_container.m_pPointer;
  this->m_skid_width = 0.2f;
  this->m_previous_texture_U = 0.0f;
  AP_SET4((this->m_current_position).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_previous_position).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_skid_alpha = 0.0f;
  this->m_alpha_ramp = 0.0f;
  this->m_current_texture_U = 0.0f;
  this->Reset(false);
}

// 0x211c68 CVSkidmark::Reset
void CVSkidmark::Reset(bool clear_old_skids) {
  AP_SET4(_12sfx_skidmark_g_instance.mtxWorldTransform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4(_12sfx_skidmark_g_instance.mtxWorldTransform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4(_12sfx_skidmark_g_instance.mtxWorldTransform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4(_12sfx_skidmark_g_instance.mtxWorldTransform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  this->StopMarking(false);
  if (clear_old_skids) {
    this->m_num_vert_pairs = 0;
    this->m_next_vert_pair_index = 0;
  }
  this->m_is_available_delay = 10;
  return;
}

// 0x211ce8 CVSkidmark::IsAvailable
bool CVSkidmark::IsAvailable() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_is_available_delay == 0) {
    bVar1 = this->m_skid_state == EState_NotSkidding;
  }
  return bVar1;
}

// 0x211d08 CVSkidmark::StartMarking
void CVSkidmark::StartMarking() {
  if (this->m_skid_state != EState_Skidding) {
    this->m_skid_state = EState_SkidStart;
  }
  return;
}

// 0x211d28 CVSkidmark::StopMarking
void CVSkidmark::StopMarking(bool fade_out) {
  if (fade_out) {
    if (this->m_skid_state == EState_Skidding) {
      this->m_skid_state = EState_SkidFadeOut;
      return;
    }
    this->m_alpha_ramp = 0.0f;
  }
  else {
    this->m_alpha_ramp = 0.0f;
  }
  this->m_skid_state = EState_NotSkidding;
  return;
}

// 0x211d58 CVSkidmark::Draw
void CVSkidmark::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
  if (this->m_num_vert_pairs != 0) {
    _12sfx_skidmark_g_instance.hModel.handle_m = (this->m_model_handle).handle_m;
    _12sfx_skidmark_g_instance.nNumVerticesUsed = this->m_num_vert_pairs << 1;
    ((CPS2Viewport *)(piViewport.m_pPointer))->AddRunTimeModelInstance(&_12sfx_skidmark_g_instance);
  }
  return;
}

// 0x211da0 CVSkidmark::SimulationStep
void CVSkidmark::SimulationStep(MAreal time) {
  float fVar1;
  
  if (this->m_skid_state == EState_Skidding) {
    fVar1 = this->m_alpha_ramp + time + time;
    fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000);
    this->m_alpha_ramp = BITCAST(MAreal,BITCAST(int,fVar1) * (uint)(0.0f < fVar1));
    return;
  }
  if ((this->m_skid_state == EState_SkidFadeOut) && (fVar1 = this->m_alpha_ramp - (time + time), fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000), fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1)), this->m_alpha_ramp = fVar1, fVar1 <= 1e-05f)) {
    this->m_alpha_ramp = 0.0f;
    this->m_skid_state = EState_NotSkidding;
  }
  return;
}

// 0x211e40 CVSkidmark::FillInDegenerate
void CVSkidmark::FillInDegenerate(struct VertPair *degen) {
  uint16_t uVar1;
  uint16_t uVar2;
  
  uVar2 = degen[-0xffffffff00000001].m_v1.m_y;
  uVar1 = degen[-1].m_v1.m_z;
  (degen->m_v0).m_x = degen[-0xffffffff00000001].m_v1.m_x;
  (degen->m_v0).m_y = uVar2;
  (degen->m_v0).m_z = uVar1;
  uVar2 = degen[1].m_v0.m_y;
  uVar1 = degen[1].m_v0.m_z;
  (degen->m_v1).m_x = degen[1].m_v0.m_x;
  (degen->m_v1).m_y = uVar2;
  (degen->m_v1).m_z = uVar1;
  return;
}

// 0x211e78 CVSkidmark::NormaliseU
void CVSkidmark::NormaliseU(MAreal &current_u, struct VertPair &vert_pair) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal vert_u;
	auto *current_u__p = &current_u;
	auto *vert_pair__p = &vert_pair;
  float vert_u;
  
  vert_u = floorf(*current_u__p);
  *current_u__p = *current_u__p - vert_u;
  vert_pair__p->m_u = (uint8_t)(int)(((float)vert_pair__p->m_u * 0.0625f - vert_u) * 16.0f);
  return;
}

// 0x211ef0 CVSkidmark::FadeTrailingEdge
void CVSkidmark::FadeTrailingEdge() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if (this->m_num_vert_pairs == 300) {
    do {
      iVar2 = iVar3 + 1;
      iVar1 = (int)(this->m_next_vert_pair_index + iVar2) % 300;
      this->m_vertices[iVar1].m_alpha =
           (uint8_t)(int)((float)(int)(((int)((float)(int)((uint)this->m_vertices[iVar1] .m_alpha * iVar3) * 0.2f) & 0xffU) * iVar3) * 0.2f);
      iVar3 = iVar2;
    } while (iVar2 != 5);
  }
  return;
}

