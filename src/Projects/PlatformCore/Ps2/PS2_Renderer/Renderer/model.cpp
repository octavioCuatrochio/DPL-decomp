// STATUS: PORTED (offset unions handled with ps2_data.h 32-bit slots)
// note (retest 2026-12-11, ticked per policy): initRuntimeModel FAIL = writes into the next Model of the blob with the PS2 stride; tester lays the array out with PC sizes
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// cvt.w.s: truncates, saturates out of range (PS2 FPU)
static int32_t mdlCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000;
	return (int32_t)f;
}

// 0x323048 SubModel::resolvePointers
void SubModel::resolvePointers(struct PS2ModelContainerData *thisContainer, uint8 *base) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Substance *substance;
	// unsigned int numSubstances;
	// unsigned int i;
	// unsigned int which;
	struct PI_MATERIAL_HANDLE handle;
	handle.handle_m = _anon0.materialID_m;
	struct Material *material = findMaterial(handle, thisContainer);
	_anon0.material_m = dpl_word32(material);
	_anon12.rawGeometry_m = dpl_word32(base + (int)_anon12.rawGeometryOffset_m);
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)->_anon0.substance_m);
	if (substance->isPortal()) flags_m = (uint8)((flags_m & 1) | 4);
	if (geometryType_m != 0) {
		unsigned int count = dpl_ptr32<struct Material>(_anon0.material_m)->numSubstances_m;
		for (unsigned int i = 0; i < count; i++) {
			struct Material *m = dpl_ptr32<struct Material>(_anon0.material_m);
			struct Substance *sub;
			if (m->materialType_m == 1) sub = m->getAnimatedSubstance();
			else {
				unsigned int n = m->numSubstances_m;
				unsigned int index = n != 0 ? i % n : i; // divu: HI = rs when dividing by 0
				sub = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(m->_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
			}
			sub->removeSpecular();
		}
	}
	if (geometryType_m == 10 && substance->bin_m == 0x1a) substance->bin_m = 0x1b;
}

// 0x323188 LodInstance::addModel
void LodInstance::addModel(struct DisplayList *displayList, void *instance, struct MAv4 positionAndStScale, unsigned int viewport, bool localLights, uint8 numBones, int alpha, ELodType lodMask, ELodType requestedLod) {
	// locals in the PS2 build (incl. inlined callees):
	// ELodType lodMask;
	// ELodType requestedLod;
	// struct MAm4 subModelToInstance;
	// int geom_type;
	// ELodType lhs;
  float *pfVar1;
  StaticSubModel *this_00;
  bool fadeTest;
  MAm4 subModelToInstance;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
                    /* end of inlined section */
  if (((this->_anon8).subModel_m != 0) && (((dpl_ptr32<struct SubModel>((this->_anon8).subModel_m)->flags_m >> 2 & 1) == 0 || (0x7f < alpha)))) {
                    /* end of inlined section */
    pfVar1 = dpl_ptr32<float>((this->_anon0).instanceRotation_m);
    if (pfVar1 == nullptr) {
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
      AP_SET4(subModelToInstance.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
      AP_SET4(subModelToInstance.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
      AP_SET4(subModelToInstance.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
                    /* end of inlined section */
    }
    else {
      AP_SET4(subModelToInstance.m_Matrix.col[2], pfVar1[8], pfVar1[9], pfVar1[10], pfVar1[0xb]);
      AP_SET4(subModelToInstance.m_Matrix.col[0], *pfVar1, pfVar1[1], pfVar1[2], pfVar1[3]);
      AP_SET4(subModelToInstance.m_Matrix.col[1], pfVar1[4], pfVar1[5], pfVar1[6], pfVar1[7]);
    }
    pfVar1 = dpl_ptr32<float>((this->_anon4).instanceTranslation_m);
    if (pfVar1 == nullptr) {
      AP_SET4(subModelToInstance.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
    }
    else {
      AP_SET4(subModelToInstance.m_Matrix.col[3], *pfVar1, pfVar1[1], pfVar1[2], pfVar1[3]);
    }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
    this_00 = (StaticSubModel *)(this->_anon8).subModel_m;
                    /* end of inlined section */
    switch(this_00->geometryType_m) {
    default:
                    /* inlined from z:/projects/Shared-All/Include/ELodType.h */
                    /* end of inlined section */
      fadeTest = false;
                    /* inlined from z:/projects/Shared-All/Include/ELodType.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/Shared-All/Include/ELodType.h */
                    /* end of inlined section */
      if (((lodMask & (LT_HIGH|LT_LOW)) != LT_NOSHADOW) && (fadeTest = true, (requestedLod & LT_CROSSFADE) != LT_NOSHADOW)) {
        fadeTest = false;
      }
                    /* end of inlined section */
      this_00->addModel(displayList, &subModelToInstance, instance, positionAndStScale, viewport, localLights, alpha, fadeTest);
      break;
    case '\x01':
    case '\f':
      (((CarSubModel *)this_00))->CarSubModel::addModel(displayList, instance, positionAndStScale, viewport, localLights, alpha);
      break;
    case '\x02':
    case '\v':
      (((PedSubModel *)this_00))->PedSubModel::addModel(displayList, instance, positionAndStScale, viewport, (uint)numBones, localLights);
    }
  }
  return;
}

// 0x3232f8 Lod::addModel
void Lod::addModel(struct DisplayList *displayList, void *instance, unsigned int viewport, bool localLights, uint8 numBones, int alpha, ELodType requestedLod, bool oldSubModelFormat) {
	// locals in the PS2 build (incl. inlined callees):
	// bool oldSubModelFormat;
	// unsigned int numLodInstances;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int i;
	// struct SubModel *subModel;
	// struct MAm4 subModelToInstance;
	// int geometryType;
	// bool fadeTest;
	// ELodType lhs;
	unsigned int numLodInstances = numLodInstances_m;
	struct MAv4 positionAndStScale;
	AP_SET4(positionAndStScale.m_Vector, positionScale_m[0], positionScale_m[1], positionScale_m[2], stScale_m);
	if ((flags_m & 1) == 0) {
		// instanced LOD: one LodInstance per placement of a sub-model
		for (unsigned int i = 0; i < numLodInstances; i++) {
			struct LodInstance *li = dpl_ptr32<struct LodInstance>(_anon20.lodInstances_m) + i;
			li->addModel(displayList, instance, positionAndStScale, viewport, localLights, numBones, alpha, (ELodType)lodMask_m, requestedLod);
		}
		return;
	}
	// the sub-models are drawn directly, at the instance's own transform (identity, VU0 vf0 shuffles)
	struct MAm4 subModelToInstance;
	float *m = (float *)&subModelToInstance;
	for (int k = 0; k < 16; k++) m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
	uint8 *sub = (uint8 *)dpl_ptr32<struct SubModel>(_anon20.subModels_m);
	for (unsigned int i = 0; i < numLodInstances; i++) {
		struct SubModel *subModel = (struct SubModel *)sub;
		// a fading (alpha != 0x80) model skips its sub-models flagged opaque-only (flags_m bit 2)
		if (((subModel->flags_m >> 2) & 1) == 0 || alpha == 0x80) {
			uint8 geometryType = subModel->geometryType_m;
			int kind = 0;                                    // jump table 0x44d920: 0 static, 1 car, 2 ped
			if (geometryType == 1 || geometryType == 12) kind = 1;
			else if (geometryType == 2 || geometryType == 11) kind = 2;
			if (kind == 1) {
				((struct CarSubModel *)subModel)->addModel(displayList, instance, positionAndStScale, viewport, localLights, alpha);
			} else if (kind == 2) {
				((struct PedSubModel *)subModel)->addModel(displayList, instance, positionAndStScale, viewport, numBones, localLights);
			} else {
				bool fadeTest = false;
				if ((lodMask_m & 3) != 0) fadeTest = ((unsigned int)requestedLod & 0x200) == 0;
				((struct StaticSubModel *)subModel)->addModel(displayList, &subModelToInstance, instance, positionAndStScale, viewport, localLights, alpha, fadeTest);
			}
		}
		sub += oldSubModelFormat ? 0x30 : 0x14;
	}
}

// 0x323570 Model::resolvePointers
void Model::resolvePointers(struct PS2ModelContainerData *thisContainer, uint8 *base) {
	// locals in the PS2 build (incl. inlined callees):
	// struct LodInstance *lodInstances;
	// struct SubModel *subModel;
	// bool d3Model;
	// unsigned int i;
	// uint8 *base;
	// uint32 rawGeometryOffset;
	// uint32 materialID;
	if (_anon44.shadowModelOffset_m != 0) {
		struct ShadowModel *shadow = dpl_reloc<struct ShadowModel>(base, _anon44.shadowModelOffset_m);
		_anon44.shadowModel_m = dpl_word32(shadow);
		shadow->resolvePointers();
	} else {
		_anon44.shadowModel_m = 0;
	}
	if (numSubModels_m == 0) {                         // empty model: a default 2x4x2 box
		boundingBoxCorner_m[1] = -2.0f;
		boundingBoxCorner_m[2] = -1.0f;
		boundingBoxSize_m[1] = 4.0f;
		boundingBoxSize_m[2] = 2.0f;
		boundingBoxCorner_m[0] = -1.0f;
		boundingBoxSize_m[0] = 2.0f;
	}
	if (_anon48.bonePreTransformsOffset_m != 0) _anon48.bonePreTransforms_m = dpl_reloc32(base, _anon48.bonePreTransformsOffset_m);
	presentLods_m = 0;
	if (numLod_m != 0) {
		bool noLodMasks = lod_m[0].lodMask_m == 0;     // old cars / peds: the mask is the LOD's own bit
		for (unsigned int i = 0; i < numLod_m; i++) {
			uint8 type = modelType_m & 0x7f;
			if ((type == 1 || type == 2) && noLodMasks) {
				unsigned int i16 = i & 0xffff;
				lod_m[i].lodMask_m = (uint16)(i16 < 5 ? 1u << i16 : 0);
			} else {
				lod_m[i].lodMask_m = lod_m[i].lodMask_m;
			}
			if (lod_m[i].numLodInstances_m != 0) presentLods_m = presentLods_m | (uint8)lod_m[i].lodMask_m;
		}
	}
	struct LodInstance *lodInstance = getFirstLodInstance();
	for (unsigned int i = 0; i < numLodInstances_m; i++, lodInstance++) {
		uint32 rot = lodInstance->_anon0.rotationOffset_m;
		lodInstance->_anon0.instanceRotation_m = rot != 0 ? dpl_reloc32(base, rot) : 0;
		uint32 trans = lodInstance->_anon4.translationOffset_m;
		lodInstance->_anon4.instanceTranslation_m = trans != 0 ? dpl_reloc32(base, trans) : 0;
		lodInstance->_anon8.subModel_m = dpl_reloc32(base, lodInstance->_anon8.subModelOffset_m);
	}
	for (unsigned int i = 0; i < numLod_m; i++) {
		struct Lod *lod = &lod_m[i];
		float x = lod->positionScale_m[0];
		float z = lod->positionScale_m[2];
		float dx = x * 3.0517578125e-05f;              // 2^-15
		lod->_anon20.lodInstances_m = dpl_reloc32(base, lod->_anon20.lodInstancesOffset_m);
		float dz = z * 3.0517578125e-05f;
		lod->positionScale_m[0] = x + dx;
		lod->positionScale_m[2] = z + dz;
	}
	uint8 *sub = (uint8 *)getFirstSubModel();
	for (unsigned int i = 0; i < numSubModels_m; i++) {
		if ((modelType_m >> 7) == 0) {
			// old 0x30-byte sub-model: converted in place to the SubModel layout, then resolved
			uint32 material, rawGeometry;
			uint16 size;
			memcpy(&material, sub + 0xc, 4);
			memcpy(&size, sub + 0x20, 2);
			uint8 geometryType = sub[0x22], flags = sub[0x23];
			memcpy(&rawGeometry, sub + 0x24, 4);
			struct SubModel *m = (struct SubModel *)sub;
			m->firstInstance_m = 0;
			m->vuInstanceAddress_m = 0;
			m->numInstances_m = 0;
			m->lastFrame_m = 0;
			m->_anon0.materialID_m = material;
			m->rawGeometrySizeInQW_m = size;
			m->geometryType_m = geometryType;
			m->flags_m = flags;
			m->_anon12.rawGeometryOffset_m = rawGeometry;
			m->resolvePointers(thisContainer, base);
			sub += 0x30;
		} else {
			((struct SubModel *)sub)->resolvePointers(thisContainer, base);
			sub += 0x14;
		}
	}
	if ((modelType_m & 0x7f) == 2) {                   // peds: taller box, centred
		float h = boundingBoxSize_m[1];
		float half = h * 0.5f;
		boundingBoxSize_m[1] = h * 1.4f;               // 0x3fb33333
		boundingBoxCorner_m[1] = boundingBoxCorner_m[1] - half;
	}
	emptyRuntimeModel_m = 0;
}

// 0x3238e0 Model::addModel
bool Model::addModel(struct DisplayList *displayList, void *instance, unsigned int viewport, bool localLights, ELodType instanceLod) {
	// locals in the PS2 build (incl. inlined callees):
	// int lodFade;
	// uint16 originalLod;
	// uint16 highestLod;
	// uint16 lod;
	// bool result;
	// unsigned int bit;
	// unsigned int i;
	unsigned int lod = (unsigned int)instanceLod & 0xffff;
	if ((lod & 0x41f) == 0) return false;
	if (emptyRuntimeModel_m != 0) return false;
	int lodFade;
	if ((lod & 0x80) == 0) {
		lodFade = 0x80;
	} else {
		// the instance's alpha (float at +0x64 of the PS2 instance structs: SLinearMorphInstance::fAlpha...)
		float alpha;
		memcpy(&alpha, (const uint8 *)instance + 0x64, 4);
		lodFade = mdlCvtW(alpha * 128.0f);
	}
	unsigned int present = lod & 0x41f;                 // non-zero here
	unsigned int highestLod = (1u << (31 - __builtin_clz(present))) & 0xffff;   // plzcw: its top bit
	unsigned int originalLod = lod;
	if ((presentLods_m & 3) == 3) lod = lod | 0x200;
	if (((unsigned int)instanceLod & 0x41f) == 1) lod = lod & 0xfdff;
	bool result = false;
	for (unsigned int i = 0; i < numLod_m; i++) {
		struct Lod *l = &lod_m[i];
		unsigned int mask = l->lodMask_m;
		if ((mask & originalLod) == 0) continue;
		if (l->numLodInstances_m != 0) result = true;
		bool oldSubModelFormat = ((modelType_m >> 7) ^ 1) != 0;
		if ((((0u - mask) & mask) & highestLod) != 0)
			l->addModel(displayList, instance, viewport, localLights, numBones_m, lodFade, (ELodType)lod, oldSubModelFormat);
		else
			l->addModel(displayList, instance, viewport, localLights, numBones_m, 0x80, (ELodType)lod, oldSubModelFormat);
	}
	return result;
}

// 0x323ab0 Model::getShadowExtrusionLength
float Model::getShadowExtrusionLength(struct MAv4 shadowDirection, struct MAv4 instancePosition) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
  byte bVar1;
  float fVar2;
  float fVar3;
  float y2;
  float fVar5;
  
  y2 = AP_F4(shadowDirection.m_Vector)[1];
  bVar1 = this->shadowGeometryType_m;
  if (bVar1 == 1) {
LAB_00323ba0:
    y2 = ABS(3.0f / y2);
  }
  else {
    if (bVar1 < 2) {
      if (bVar1 == 0) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
        bVar1 = this->modelType_m & 0x7f;
                    /* end of inlined section */
                    /* end of inlined section */
        if ((bVar1 == 1) || (bVar1 == 0xc)) {
                    /* inlined from z:/projects/maths/mascalar.h */
          fVar5 = this->boundingBoxSize_m[1];
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
          fVar3 = this->boundingBoxSize_m[2];
          fVar2 = this->boundingBoxSize_m[0];
          fVar3 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar5 < fVar3) | BITCAST(int,fVar5) * (uint)(fVar5 >= fVar3));
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
          fVar3 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar2 < fVar3) | BITCAST(int,fVar2) * (uint)(fVar2 >= fVar3));
          fVar2 = carShadowExtrusionLength_g;
                    /* end of inlined section */
                    /* end of inlined section */
        }
        else {
                    /* end of inlined section */
          if (AP_F4(instancePosition.m_Vector)[1] != 0.0f) {
                    /* inlined from z:/projects/maths/mascalar.h */
            fVar2 = this->boundingBoxSize_m[1];
            fVar3 = this->boundingBoxSize_m[2];
            fVar5 = this->boundingBoxSize_m[0];
            fVar2 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar2 < fVar3) | BITCAST(int,fVar2) * (uint)(fVar2 >= fVar3));
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* end of inlined section */
            return ABS(BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar5 < fVar2) | BITCAST(int,fVar5) * (uint)(fVar5 >= fVar2)) / y2) + 2.0f;
          }
                    /* end of inlined section */
          fVar3 = this->boundingBoxSize_m[1];
          fVar2 = 20.0f;
        }
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* end of inlined section */
        return ABS(fVar3 / y2) + fVar2;
      }
    }
    else if (bVar1 == 2) goto LAB_00323ba0;
    y2 = 0.0f;
  }
  return y2;
}

// 0x323bc8 Model::setBoundingBox
void Model::setBoundingBox(struct MAv4 minPosition, struct MAv4 maxPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 size;
  
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  this->boundingBoxSize_m[2] = AP_F4(maxPosition.m_Vector)[2] - AP_F4(minPosition.m_Vector)[2];
  this->boundingBoxCorner_m[0] = AP_F4(minPosition.m_Vector)[0];
  this->boundingBoxCorner_m[1] = AP_F4(minPosition.m_Vector)[1];
  this->boundingBoxCorner_m[2] = AP_F4(minPosition.m_Vector)[2];
  this->boundingBoxSize_m[0] = AP_F4(maxPosition.m_Vector)[0] - AP_F4(minPosition.m_Vector)[0];
  this->boundingBoxSize_m[1] = AP_F4(maxPosition.m_Vector)[1] - AP_F4(minPosition.m_Vector)[1];
  return;
}

// 0x323c20 Model::pointInBoundingBox
bool Model::pointInBoundingBox(struct MAv4 position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v;
  bool bVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  bVar2 = false;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  if ((this->boundingBoxCorner_m[0] < AP_F4(position.m_Vector)[0]) && (AP_F4(position.m_Vector)[0] < this->boundingBoxCorner_m[0] + this->boundingBoxSize_m[0])) {
    bVar2 = true;
  }
  bVar1 = false;
  if ((this->boundingBoxCorner_m[1] < AP_F4(position.m_Vector)[1]) && (AP_F4(position.m_Vector)[1] < this->boundingBoxCorner_m[1] + this->boundingBoxSize_m[1])) {
    bVar1 = true;
  }
  bVar4 = false;
  if ((this->boundingBoxCorner_m[2] < AP_F4(position.m_Vector)[2]) && (AP_F4(position.m_Vector)[2] < this->boundingBoxCorner_m[2] + this->boundingBoxSize_m[2])) {
    bVar4 = true;
  }
  bVar3 = false;
  if ((bVar2) && (bVar1)) {
    bVar3 = bVar4;
  }
  return bVar3;
}

// 0x323cf8 SubModel::initPrivateData
void SubModel::initPrivateData(PI_MODEL_HANDLE modelHandle, uint16 subModelIndex) {
  this->lastFrame_m = 0xff;
  this->vuInstanceAddress_m = 0xb3;
  this->numInstances_m = '\0';
  return;
}

// 0x323d18 SubModel::initRuntimeModel
void SubModel::initRuntimeModel(struct Material *material, unsigned int rawGeometrySize, uint8 *rawGeometry, bool linePrimitive) {
  (this->_anon0).material_m = dpl_word32(material);
  this->vuInstanceAddress_m = 0xb3;
  this->lastFrame_m = 0xff;
  this->rawGeometrySizeInQW_m = (uint16)rawGeometrySize;
  this->geometryType_m = '\x06';
  (this->_anon12).rawGeometry_m = dpl_word32(rawGeometry);
  this->numInstances_m = '\0';
  this->firstInstance_m = 0;
  if (linePrimitive) {
    this->flags_m = '\x02';
    return;
  }
  this->flags_m = '\0';
  return;
}

// 0x323d68 LodInstance::initRuntimeModel
void LodInstance::initRuntimeModel(struct SubModel *subModel) {
  (this->_anon8).subModel_m = dpl_word32(subModel);
  (this->_anon0).instanceRotation_m = 0;
  (this->_anon4).instanceTranslation_m = 0;
  return;
}

// 0x323d80 Model::getLightingMode
unsigned int Model::getLightingMode() {
  SubModel *firstSubModel;
  
  firstSubModel = this->getFirstSubModel();
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
                    /* end of inlined section */
  return (firstSubModel->flags_m & 0x38) >> 3;
}

// 0x323da8 Model::setLightingMode
void Model::setLightingMode(unsigned int mode) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SubModel *subModel;
	// unsigned int i;
	// unsigned int mode;
  uint8 uVar1;
  byte bVar2;
  SubModel *subModel;
  uint8 *puVar4;
  uint i;
  
  subModel = this->getFirstSubModel();
  i = 0;
  if (this->numSubModels_m != '\0') {
    puVar4 = &subModel->flags_m;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
    uVar1 = this->modelType_m;
    while( true ) {
                    /* end of inlined section */
      bVar2 = (byte)(mode << 3);
      if ((char)uVar1 < '\0') {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
        *puVar4 = *puVar4 & 199 | bVar2;
                    /* end of inlined section */
        puVar4 = puVar4 + 0x14;
      }
      else {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
        *puVar4 = *puVar4 & 199 | bVar2;
                    /* end of inlined section */
        puVar4 = puVar4 + 0x30;
      }
      i = i + 1;
      if (this->numSubModels_m <= i) break;
      uVar1 = this->modelType_m;
    }
  }
  return;
}

// 0x323e40 Model::getFirstLodInstance
struct LodInstance *Model::getFirstLodInstance() {
  return (LodInstance *)(this[1].identifier_m + (uint)this->numLod_m * 0x20);
}

// 0x323e58 Model::getFirstSubModel
struct SubModel *Model::getFirstSubModel() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 sub_model_qw;
	// the sub-models follow the Lod array and the LodInstance array, 16-byte aligned (PS2 blob layout)
	uintptr_t p = (uintptr_t)this + 0x40 + (uintptr_t)numLod_m * 0x20 + (uintptr_t)numLodInstances_m * 0xc;
	return (struct SubModel *)(((p + 0xf) >> 4) << 4);
}

// 0x323e88 Model::getBoundingBox
void Model::getBoundingBox(struct MAv4 *boundingBox) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 size;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar1 = this->boundingBoxCorner_m[0];
  fVar2 = this->boundingBoxCorner_m[1];
  fVar3 = this->boundingBoxCorner_m[2];
  fVar4 = this->boundingBoxSize_m[0];
  fVar5 = this->boundingBoxSize_m[1];
  fVar6 = this->boundingBoxSize_m[2];
  AP_SET4(boundingBox->m_Vector, fVar1, fVar2, fVar3, 1.0f);
  AP_SET4(boundingBox[1].m_Vector, fVar1, fVar2, fVar3 + fVar6, 1.0f);
  AP_SET4(boundingBox[7].m_Vector, fVar1 + fVar4, fVar2 + fVar5, fVar3 + fVar6, 1.0f);
  AP_SET4(boundingBox[2].m_Vector, fVar1, fVar2 + fVar5, fVar3, 1.0f);
  AP_SET4(boundingBox[3].m_Vector, fVar1, fVar2 + fVar5, fVar3 + fVar6, 1.0f);
  AP_SET4(boundingBox[4].m_Vector, fVar1 + fVar4, fVar2, fVar3, 1.0f);
  AP_SET4(boundingBox[5].m_Vector, fVar1 + fVar4, fVar2, fVar3 + fVar6, 1.0f);
  AP_SET4(boundingBox[6].m_Vector, fVar1 + fVar4, fVar2 + fVar5, fVar3, 1.0f);
  return;
}

// 0x323ef0 Model::addShadow
void Model::addShadow(struct DisplayList *displayList, void *parent_instance, unsigned int viewport, unsigned int which, float extrusionLength) {
	// locals in the PS2 build (incl. inlined callees):
	// float pushAmount;
	// float offsetAmount;
  byte bVar1;
  float offsetAmount;
  float pushAmount;
  
  if ((this->_anon44).shadowModelOffset_m != 0) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
                    /* end of inlined section */
    bVar1 = this->modelType_m & 0x7f;
    if (bVar1 == 1) {
      offsetAmount = carShadowOffsetAmount_g;
      pushAmount = carShadowPushAmount_g;
    }
    else if ((bVar1 < 2) || (bVar1 != 2)) {
      offsetAmount = 0.0f;
      pushAmount = 1.00002f;
    }
    else {
      offsetAmount = pedShadowOffsetAmount_g;
      pushAmount = pedShadowPushAmount_g;
    }
    if (this->shadowGeometryType_m < 2) {
      ((ShadowModel *)((this->_anon44).shadowModel_m))->addModel(displayList, parent_instance, 0, viewport, which, pushAmount, offsetAmount, extrusionLength);
    }
    else if (this->shadowGeometryType_m == 2) {
      ((ShadowModel *)((this->_anon44).shadowModel_m))->addModel(displayList, parent_instance, 0, viewport, which, pedShadowPushAmount_g, pedShadowOffsetAmount_g, extrusionLength);
    }
  }
  return;
}

// 0x323fc8 Model::initRuntimeModel
void Model::initRuntimeModel(struct LodInstance *lodInstance) {
	lod_m[0]._anon20.lodInstances_m = dpl_word32(lodInstance);
	identifier_m[0] = 'G';
	identifier_m[1] = 'E';
	identifier_m[2] = 'O';
	identifier_m[3] = '2';
	uid_m = (uint64)-1;
	boundingBoxCorner_m[2] = -5000.0f;
	boundingBoxSize_m[2] = 10000.0f;
	modelType_m = 0x80;
	lod_m[0].positionScale_m[2] = 1.52587890625e-05f;   // 2^-16
	lod_m[0].stScale_m = 0.000244140625f;               // 2^-12
	lod_m[0].numLodInstances_m = 1;
	lod_m[0].lodMask_m = 0x1f;
	numLod_m = 1;
	numSubModels_m = 1;
	boundingBoxCorner_m[0] = -5000.0f;
	boundingBoxCorner_m[1] = -5000.0f;
	boundingBoxSize_m[0] = 10000.0f;
	boundingBoxSize_m[1] = 10000.0f;
	numLodInstances_m = 1;
	_anon44.shadowModelOffset_m = 0;
	private_m = 0;
	lod_m[0].positionScale_m[0] = 1.52587890625e-05f;
	lod_m[0].positionScale_m[1] = 1.52587890625e-05f;
	lod_m[0].flags_m = 0;
}

// 0x324078 Model::resetLastFrame
void Model::resetLastFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 sub_model_qw;
	// unsigned int i;
	uintptr_t p = (uintptr_t)this + 0x40 + (uintptr_t)numLod_m * 0x20 + (uintptr_t)numLodInstances_m * 0xc;
	p = ((p + 0xf) >> 4) << 4;
	if (numSubModels_m == 0) return;
	uint8 *lastFrame = (uint8 *)(p | 7);              // SubModel::lastFrame_m of the first sub-model
	*lastFrame = 0xff;
	for (unsigned int i = 0;;) {
		// new-format models (modelType_m bit 7) use 0x14-byte SubModels, the old format 0x30-byte ones
		if ((modelType_m >> 7) == 0) lastFrame += 0x30;
		else lastFrame += 0x14;
		i++;
		if (!(i < numSubModels_m)) break;
		*lastFrame = 0xff;
	}
}

// 0x3240f8 Model::whichShadow
unsigned int Model::whichShadow(ELodType lod, bool modelVisible, ELodType thresholdLod) {
  ShadowModel *pSVar1;
  uint uVar2;
  
                    /* inlined from z:/projects/Shared-All/Include/ELodType.h */
                    /* end of inlined section */
  pSVar1 = dpl_ptr32<ShadowModel>((this->_anon44).shadowModel_m);
  if (((lod & thresholdLod) != LT_NOSHADOW) && (!modelVisible)) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
    if (pSVar1 == nullptr) {
                    /* end of inlined section */
      return 0;
    }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/shadowmodel.h
                        */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
    return (unsigned int)(pSVar1->shadowModels_m[1].rawGeometry.rawGeometryOffset_m != 0);
  }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
  if (pSVar1 == nullptr) {
    uVar2 = 0;
  }
  else {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/shadowmodel.h
                        */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
    uVar2 = (uint)(pSVar1->shadowModels_m[0].rawGeometry.rawGeometryOffset_m != 0);
  }
                    /* end of inlined section */
  return uVar2 ^ 1;
}

