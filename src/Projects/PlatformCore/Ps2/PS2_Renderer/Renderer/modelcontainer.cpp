// STATUS: PORTED (registerContainer/registerRuntimeContainer/endParticleModelContainer ported with ps2_data.h 32-bit slots)
// note (retest 2026-12-11, ticked per policy): resetLastFrame 1/40 = garbage model pointer not mappable back (port 0xffffffff)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/modelcontainer.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/modelcontainer.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3173b8 PS2ModelContainerData::registerRuntimeContainer
void PS2ModelContainerData::registerRuntimeContainer(struct SRTModel *setupData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Material *material;
	// struct RuntimeModel *runtimeModel;
	// unsigned int i;
	// struct Model *thisModel;
	// unsigned int id;
	// struct SubModel *subModel;
	// unsigned int j;
	_anon16.containerTypeUINT32_m = 1;
	containerID_m = (uint16)setupData->nModelContainerID;
	unsigned int numModels = (unsigned int)setupData->nNumRTModels;
	numModels_m = numModels;
	// the runtime models follow the header and its model-pointer array, 128-byte aligned
	unsigned int offset = ((numModels * 4 + 0x9f) >> 7) << 7;
	struct Material *material = findMaterial(setupData->hMaterial, nullptr);
	uint8 *p = (uint8 *)this + offset;
	for (unsigned int i = 0; i < numModels_m; i++) {
		_anon32.models_m[i] = dpl_word32(p);
		((struct RuntimeModel *)p)->create((unsigned int)setupData->nNumVerticesPerRTModel, material, setupData->eType);
		p += runtimeModelSize((unsigned int)setupData->nNumVerticesPerRTModel, setupData->eType);
	}
	privateData_m = dpl_word32(registerModelContainer(this));
	getNumSubModels();
	dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->subModelData = nullptr;
	for (unsigned int i = 0; i < numModels_m; i++) {
		PI_MODEL_HANDLE id;
		id.handle_m = ((uint32)containerID_m << 16) | i;
		struct Model *model = dpl_ptr32<struct Model>(_anon32.models_m[i]);
		if (model == nullptr) continue;
		uint8 *sub = (uint8 *)model->getFirstSubModel();
		for (unsigned int j = 0; j < model->numSubModels_m; j++) {
			((struct SubModel *)sub)->initPrivateData(id, (uint16)(i & 0xffff));
			sub += ((model->modelType_m >> 7) ^ 1) ? 0x30 : 0x14;
		}
	}
	dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->substanceData = nullptr;
}

// 0x317560 PS2ModelContainerData::registerContainer
void PS2ModelContainerData::registerContainer(bool override, unsigned int id) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numTextures;
	// unsigned int numSubstances;
	// struct Model *firstModel;
	// uint8 modelType;
	// uint8 *base;
	// unsigned int i;
	// struct Model *thisModel;
	// unsigned int id;
	// struct SubModel *subModel;
	// unsigned int j;
	// struct TexturePrivateData *textureData;
	// struct TexturePrivateData *data;
	// unsigned int textureIndex;
	// struct SubstancePrivateData *substanceData;
	// struct SubstancePrivateData *data;
	// unsigned int substanceIndex;
	if (numModels_m != 0) {
		// the container's type follows its first model's type
		struct Model *first = dpl_reloc<struct Model>(this, _anon32.modelsOffset_m[0]);
		uint8 type = first->modelType_m & 0x7f;
		if (type == 2 || type == 0xb) _anon16.containerTypeUINT32_m = 4;
		else if (type == 1 || type == 0xc) _anon16.containerTypeUINT32_m = 3;
		else _anon16.containerTypeUINT32_m = 0;
	}
	if (override) containerID_m = (uint16)id;
	struct ModelContainerPrivateData *privateData = registerModelContainer(this);
	beenRegistered_m = 1;
	struct Tsc *tsc = dpl_reloc<struct Tsc>(this, _anon24.tscOffset_m);
	privateData_m = dpl_word32(privateData);
	_anon24.tsc_m = dpl_word32(tsc);
	if (!tsc->resolvePointers((uint8 *)tsc, (uint8)containerID_m)) _anon24.tsc_m = 0;
	for (unsigned int i = 0; i < numModels_m; i++) {
		uint32 off = _anon32.modelsOffset_m[i];
		if (off != 0) {
			struct Model *model = dpl_reloc<struct Model>(this, off);
			_anon32.models_m[i] = dpl_word32(model);
			model->resolvePointers(this, (uint8 *)model);
		} else {
			_anon32.models_m[i] = 0;
		}
	}
	dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->subModelData = nullptr;
	for (unsigned int i = 0; i < numModels_m; i++) {
		PI_MODEL_HANDLE handle;
		handle.handle_m = ((uint32)containerID_m << 16) | i;
		struct Model *model = dpl_ptr32<struct Model>(_anon32.models_m[i]);
		if (model == nullptr) continue;
		uint8 *sub = (uint8 *)model->getFirstSubModel();
		for (unsigned int j = 0; j < model->numSubModels_m; j++) {
			((struct SubModel *)sub)->initPrivateData(handle, (uint16)(i & 0xffff));
			sub += ((model->modelType_m >> 7) ^ 1) ? 0x30 : 0x14;
		}
	}
	unsigned int numTextures = getNumTextures();
	dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->textureData = nullptr;
	for (unsigned int k = 0; k < numTextures; k++) {
		// next free TexturePrivateData slot (loadSize[0] == 0xffff), round-robin from the last one used
		unsigned int idx = lastUsedTextureData;
		unsigned int highest = highestUsedTextureData_g;
		while (texturePrivateData_g[idx].loadSize[0] != 0xffff) {
			idx++;
			if (!(idx < 0x44d)) idx = 0;
		}
		if (highest < idx) highest = idx;
		lastUsedTextureData = idx;
		highestUsedTextureData_g = highest;
		struct TexturePrivateData *data = &texturePrivateData_g[idx];
		dpl_ptr32<struct Texture>(dpl_ptr32<struct Tsc>(_anon24.tsc_m)->textureReferenceArray()[k]._anon0.texture_m)->privateData_m = dpl_word32(data);
		dpl_ptr32<struct Texture>(dpl_ptr32<struct Tsc>(_anon24.tsc_m)->textureReferenceArray()[k]._anon0.texture_m)->initPrivateData();
	}
	unsigned int numSubstances = getNumSubstances();
	dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->substanceData = nullptr;
	for (unsigned int k = 0; k < numSubstances; k++) {
		unsigned int highest = highestUsedSubstanceData_g;
		unsigned int idx = lastUsedSubstanceData;
		while (substancePrivateData_g[idx].vramSizeInQWords != 0xffff) {
			idx++;
			if (!(idx < 0x3e9)) idx = 0;
		}
		if (highest < idx) highest = idx;
		lastUsedSubstanceData = idx;
		highestUsedSubstanceData_g = highest;
		struct SubstancePrivateData *data = &substancePrivateData_g[idx];
		dpl_ptr32<struct Tsc>(_anon24.tsc_m)->substanceArray()[k].privateData_m = dpl_word32(data);
		dpl_ptr32<struct Tsc>(_anon24.tsc_m)->substanceArray()[k].initPrivateData();
	}
}

// 0x3178d0 PS2ModelContainerData::freePrivateData
void PS2ModelContainerData::freePrivateData() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numTextures;
	// unsigned int numSubstances;
	// unsigned int i;
	// unsigned int textureIndex;
	// unsigned int substanceIndex;
	uint32 type = _anon16.containerTypeUINT32_m;
	if (type == 0 || type == 3 || type == 4) {
		unsigned int numTextures = getNumTextures();
		for (unsigned int i = 0; i < numTextures; i++)
			dpl_ptr32<struct TexturePrivateData>(dpl_ptr32<struct Texture>(dpl_ptr32<struct Tsc>(_anon24.tsc_m)->textureReferenceArray()[i]._anon0.texture_m)->privateData_m)->loadSize[0] = 0xffff;
		unsigned int numSubstances = getNumSubstances();
		for (unsigned int i = 0; i < numSubstances; i++)
			dpl_ptr32<struct SubstancePrivateData>(dpl_ptr32<struct Tsc>(_anon24.tsc_m)->substanceArray()[i].privateData_m)->vramSizeInQWords = 0xffff;
	}
	if (dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->subModelData != nullptr) {
		HeapBigFree(dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->subModelData);
		dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->subModelData = nullptr;
	}
	if (dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->substanceData != nullptr) {
		HeapBigFree(dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->substanceData);
		dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->substanceData = nullptr;
	}
	if (dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->textureData != nullptr) {
		HeapBigFree(dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->textureData);
		dpl_ptr32<struct ModelContainerPrivateData>(privateData_m)->textureData = nullptr;
	}
}

// 0x317a20 PS2ModelContainer::areYouDoneYet
bool PS2ModelContainer::areYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// bool looping;
	// bool finished;
	// bool result;
	bool quitting = renderer_g->getRendererMode() == RM_QUIT;
	bool finished = false;
	bool done;
	do {
		done = !((int)renderer_m->frameNumber_m < unregisterTime_m + 2);
		if (done) {
			if (releasing_m && data_m != nullptr) {
				data_m->freePrivateData();
				uint32 type = data_m->_anon16.containerTypeUINT32_m;
				if (type == 1 || type == 2) HeapBigFree(data_m);
				data_m = nullptr;
			}
			finished = true;
		} else if (quitting) {
			renderer_g->drawIfReady(nullptr, nullptr);
		} else {
			finished = true;
		}
	} while (!finished);
	return done;
}

// 0x317b30 PS2ModelContainer::endParticleModelContainer
void PS2ModelContainer::endParticleModelContainer() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int dataSize;
	// unsigned int i;
	// unsigned int size;
	// void *result;
	// unsigned int id;
	// unsigned int numModels;
	// struct PS2ModelContainer *owner;
	// unsigned int modelOffset;
	// size: header + model-pointer array, then each of this container's particle models, 16-byte aligned
	unsigned int dataSize = numParticleModels_m * 4 + 0x20;
	for (unsigned int i = 0; i < 300; i++) {
		struct SParticleGroupInfo *info = &particleModelData_g[i];
		if (info->container != this) continue;
		dataSize = (((dataSize + 0xf) >> 4) << 4) + ParticleModel::getSize((unsigned int)info->groupData.nNumParticles, info->groupData.eType);
	}
	struct PS2ModelContainerData *data = (struct PS2ModelContainerData *)HeapBigMemAlign(rendererMemory_g, 0x10, (int)dataSize);
	unsigned int numModels = numParticleModels_m;
	unsigned int id = particleContainerID_m;
	data_m = data;
	data->numModels_m = numModels;
	data->containerID_m = (uint16)id;
	data->_anon16.containerTypeUINT32_m = 2;
	data->privateData_m = dpl_word32(registerModelContainer(data));
	unsigned int *slot = &data->_anon32.models_m[0];
	unsigned int offset = numModels * 4 + 0x20;
	for (unsigned int i = 0; i < 300; i++) {
		struct SParticleGroupInfo *info = &particleModelData_g[i];
		if (info->container != this) continue;
		offset = ((offset + 0xf) >> 4) << 4;
		*slot = dpl_word32((uint8 *)data + offset);
		struct Material *material = findMaterial(info->groupData.hMaterial, nullptr);
		dpl_ptr32<struct ParticleModel>(*slot)->create((unsigned int)info->groupData.nNumParticles, material, info->groupData.eType);
		slot++;
		unsigned int size = ParticleModel::getSize((unsigned int)info->groupData.nNumParticles, info->groupData.eType);
		info->container = nullptr;
		offset += size;
	}
	dpl_ptr32<struct ModelContainerPrivateData>(data->privateData_m)->subModelData = nullptr;
	dpl_ptr32<struct ModelContainerPrivateData>(data->privateData_m)->substanceData = nullptr;
	dpl_ptr32<struct ModelContainerPrivateData>(data->privateData_m)->textureData = nullptr;
	releasing_m = false;
	unregisterTime_m = (int)(renderer_m->frameNumber_m - 2);
}

// 0x317cd0 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x317d28 PS2ModelContainerData::getNumSubModels
unsigned int PS2ModelContainerData::getNumSubModels() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int result;
	// unsigned int i;
  unsigned int uVar1;
  PS2ModelContainerData *pPVar2;
  uint uVar3;
  
  uVar3 = 0;
  uVar1 = 0;
  if (this->numModels_m != 0) {
    pPVar2 = this + 1;
    do {
      uVar3 = uVar3 + 1;
      if (*(int *)pPVar2->ident_m != 0) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/model.h */
                    /* end of inlined section */
        uVar1 = uVar1 + *(byte *)(*(int *)pPVar2->ident_m + 5);
      }
      pPVar2 = (PS2ModelContainerData *)&pPVar2->containerID_m;
    } while (uVar3 < this->numModels_m);
  }
  return uVar1;
}

// 0x317d68 PS2ModelContainerData::getModel
struct Model *PS2ModelContainerData::getModel(PI_MODEL_HANDLE modelID) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 modelIndex;
  if ((modelID.handle_m & 0xffff) < this->numModels_m) {
    return *(Model **)(this[1].ident_m + (modelID.handle_m & 0xffff) * 4);
  }
  return nullptr;
}

// 0x317d90 PS2ModelContainerData::getNumTextures
unsigned int PS2ModelContainerData::getNumTextures() {
  if ((this->_anon24).tsc_m == 0) {
    return 0;
  }
  return (unsigned int)(ushort)dpl_ptr32<Tsc>((this->_anon24).tsc_m)->numTextures_m;
}

// 0x317db0 PS2ModelContainerData::getNumSubstances
unsigned int PS2ModelContainerData::getNumSubstances() {
  if ((this->_anon24).tsc_m == 0) {
    return 0;
  }
  return (unsigned int)(ushort)dpl_ptr32<Tsc>((this->_anon24).tsc_m)->numSubstances_m;
}

// 0x317dd8 PS2ModelContainerData::resetLastFrame
void PS2ModelContainerData::resetLastFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int modelIndex;
  uint uVar1;
  PS2ModelContainerData *pPVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (this->numModels_m != 0) {
    pPVar2 = this + 1;
    do {
      if (*(Model **)pPVar2->ident_m == nullptr) {
        uVar1 = this->numModels_m;
      }
      else {
        ((Model *)(*(Model **)pPVar2->ident_m))->resetLastFrame();
        uVar1 = this->numModels_m;
      }
      uVar3 = uVar3 + 1;
      pPVar2 = (PS2ModelContainerData *)&pPVar2->containerID_m;
    } while (uVar3 < uVar1);
  }
  return;
}

// 0x317e40 PS2ModelContainerData::resetRuntimeLastFrame
void PS2ModelContainerData::resetRuntimeLastFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int modelIndex;
  uint uVar1;
  PS2ModelContainerData *pPVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (this->numModels_m != 0) {
    pPVar2 = this + 1;
    do {
      if (*(RuntimeModel **)pPVar2->ident_m == nullptr) {
        uVar1 = this->numModels_m;
      }
      else {
        ((RuntimeModel *)(*(RuntimeModel **)pPVar2->ident_m))->resetLastFrame();
        uVar1 = this->numModels_m;
      }
      uVar3 = uVar3 + 1;
      pPVar2 = (PS2ModelContainerData *)&pPVar2->containerID_m;
    } while (uVar3 < uVar1);
  }
  return;
}

// 0x317ea8 PS2ModelContainer::PS2ModelContainer
PS2ModelContainer::PS2ModelContainer(struct PS2Renderer *renderer, unsigned int containerID) {
  this->renderer_m = renderer;
  this->unregisterTime_m = -1;
  this->particleContainerID_m = containerID;
  this->data_m = nullptr;
  this->releasing_m = false;
  this->drawFunction_m = (DrawFunction)0x0;
  this->drawFunctionData_m = 0;
  this->highestUsedVertex_m = 0;
  this->highestUsedModel_m = 0;
}

// 0x317ed8 PS2ModelContainer::registerRuntimeContainer
void PS2ModelContainer::registerRuntimeContainer(struct PS2ModelContainerData *data, struct SRTModel *setupData) {
  unsigned int frameNumber_m2;
  
  this->data_m = data;
  data->registerRuntimeContainer(setupData);
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
                    /* end of inlined section */
  dpl_ptr32<struct ModelContainerPrivateData>(data->privateData_m)->modelContainer = this;
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
  frameNumber_m2 = this->renderer_m->frameNumber_m;
                    /* end of inlined section */
  this->releasing_m = false;
  this->unregisterTime_m = frameNumber_m2 - 2;
  this->maxNumVertices_m = setupData->nNumVerticesPerRTModel;
  return;
}

// 0x317f48 PS2ModelContainer::registerContainer
void PS2ModelContainer::registerContainer(struct PS2ModelContainerData *data, bool override, unsigned int id) {
  unsigned int frameNumber_m2;
  
  this->data_m = data;
  data->registerContainer(override, id);
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
                    /* end of inlined section */
  dpl_ptr32<struct ModelContainerPrivateData>(data->privateData_m)->modelContainer = this;
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
  frameNumber_m2 = this->renderer_m->frameNumber_m;
                    /* end of inlined section */
  this->releasing_m = false;
  this->unregisterTime_m = frameNumber_m2 - 2;
  return;
}

// 0x317fa8 PS2ModelContainer::unregisterContainer
void PS2ModelContainer::unregisterContainer() {
  unsigned int frameNumber_m2;
  
  if (this->data_m != nullptr) {
    unregisterModelContainer(this->data_m);
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
    frameNumber_m2 = this->renderer_m->frameNumber_m;
                    /* end of inlined section */
    this->releasing_m = true;
    this->unregisterTime_m = frameNumber_m2;
  }
  return;
}

// 0x317ff0 PS2ModelContainer::beginParticleModelContainer
void PS2ModelContainer::beginParticleModelContainer() {
  this->numParticleModels_m = 0;
  return;
}

// 0x317ff8 PS2ModelContainer::addParticleModel
PI_MODEL_HANDLE PS2ModelContainer::addParticleModel(struct SParticleGroup *data) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// unsigned int containerId;
	// unsigned int id;
	// int a;
	// int b;
	// int result;
	unsigned int handle = particleContainerID_m << 16 | numParticleModels_m;
	int index = 0;
	while (particleModelData_g[index].container != nullptr) index++;
	particleModelData_g[index].container = this;
	particleModelData_g[index].groupData = *data;
	int highest = (int)highestUsedParticleData_g;
	highestUsedParticleData_g = (unsigned int)(highest > index ? highest : index); // pmaxw (signed)
	numParticleModels_m = numParticleModels_m + 1;
	PI_MODEL_HANDLE result;
	result.handle_m = handle;
	return result;
}

// 0x318098 PS2ModelContainer::updateParticleModel
void PS2ModelContainer::updateParticleModel(struct SUpdateParticle *data) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nId;
	// struct ParticleModel *model;
  uint numModels_m2;
  uint uVar2;
  ParticleModel *model;
  
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
  uVar2 = (uint)(ushort)(data->hParticleGroup).handle_m;
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
  numModels_m2 = this->data_m->numModels_m;
                    /* end of inlined section */
  if (uVar2 < numModels_m2) {
                    /* end of inlined section */
    if (uVar2 < numModels_m2) {
      model = *(ParticleModel **)(this->data_m[1].ident_m + uVar2 * 4);
    }
    else {
      model = nullptr;
    }
    model->updateModel(data);
  }
  return;
}

// 0x3180e8 PS2ModelContainer::updateParticleModel
void PS2ModelContainer::updateParticleModel(struct SUpdateLineParticle *data) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nId;
	// struct ParticleModel *model;
  uint numModels_m2;
  uint uVar2;
  ParticleModel *model;
  
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
  uVar2 = (uint)(ushort)(data->hParticleGroup).handle_m;
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
  numModels_m2 = this->data_m->numModels_m;
                    /* end of inlined section */
  if (uVar2 < numModels_m2) {
                    /* end of inlined section */
    if (uVar2 < numModels_m2) {
      model = *(ParticleModel **)(this->data_m[1].ident_m + uVar2 * 4);
    }
    else {
      model = nullptr;
    }
    model->updateModel(data);
  }
  return;
}

// 0x318138 PS2ModelContainer::updateModel
void PS2ModelContainer::updateModel(struct SUpdateModel *data) {
	// locals in the PS2 build (incl. inlined callees):
	// int a;
	// int b;
	// int result;
	// unsigned int nId;
	// struct SUpdateModel *data;
	int vertices = (int)highestUsedVertex_m;
	highestUsedVertex_m = (unsigned int)(vertices > data->nNumVertices ? vertices : data->nNumVertices); // pmaxw
	int models = (int)highestUsedModel_m;
	int model = (uint16)data->hModel.handle_m;
	highestUsedModel_m = (unsigned int)(models > model ? models : model);
	unsigned int index = (uint16)data->hModel.handle_m;
	if (index < data_m->numModels_m)
		((struct RuntimeModel *)data_m->_anon32.models_m[index])->update(data);
}

// 0x318198 PS2ModelContainer::setDrawFunction
void PS2ModelContainer::setDrawFunction(DrawFunction drawFunction, void *drawFunctionData) {
  this->drawFunctionData_m = drawFunctionData;
  this->drawFunction_m = drawFunction;
  return;
}

// 0x3181a8 PS2ModelContainer::draw
void PS2ModelContainer::draw() {
	if (drawFunction_m != nullptr) drawFunction_m(drawFunctionData_m);
}

// 0x3181d0 initModelContainers
void initModelContainers() {
	for (unsigned int i = 0; i < 1100; i++) texturePrivateData_g[i].loadSize[0] = 0xffff;
	for (unsigned int i = 0; i < 1000; i++) substancePrivateData_g[i].vramSizeInQWords = 0xffff;
}

// 0x318238 resetLastFrameArray
void resetLastFrameArray() {
	for (unsigned int i = 0; i < 1000; i++) substancePrivateData_g[i].lastFrame = 0xffff;
}

// 0x318270 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_modelcontainer.cppmjaaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_modelcontainer_cppmjaaaa() {
	// __static_initialization_and_destruction_0(1, 0xffff), inlined: the PI_MATERIAL_HANDLE
	// constructor of each particleModelData_g entry marks the handle invalid
	for (unsigned int i = 0; i < 300; i++) particleModelData_g[i].groupData.hMaterial.handle_m = 0xcccccccc;
}

