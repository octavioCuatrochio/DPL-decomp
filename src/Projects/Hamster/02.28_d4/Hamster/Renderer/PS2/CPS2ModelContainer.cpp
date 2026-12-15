// STATUS: PORTED untested: 0x2c6530(PS2 crashes on random self) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2ModelContainer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2ModelContainer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c6300 CPS2ModelContainer::~CPS2ModelContainer
CPS2ModelContainer::~CPS2ModelContainer() {

  return;
}

// 0x2c6330 CPS2ModelContainer::RegisterData
void CPS2ModelContainer::RegisterData(uint32 nOverride, struct CFileChunker *pChunker, uint32 nChunk) {
  PS2ModelContainerData *data;
  
  data = (PS2ModelContainerData *)(((CFileChunker *)(pChunker))->CFileChunker::GetChunkData(nChunk));
  ((PS2ModelContainer *)(this->actualModelContainer_m))->PS2ModelContainer::registerContainer(data, true, nOverride);
  return;
}

// 0x2c6380 CPS2ModelContainer::RegisterData
void CPS2ModelContainer::RegisterData(struct CFileChunker *pChunk, uint32 nChunk) {
  PS2ModelContainerData *data;
  
  data = (PS2ModelContainerData *)(((CFileChunker *)(pChunk))->CFileChunker::GetChunkData(nChunk));
  ((PS2ModelContainer *)(this->actualModelContainer_m))->PS2ModelContainer::registerContainer(data, false, 0);
  return;
}

// 0x2c63c0 CPS2ModelContainer::UnRegisterData
void CPS2ModelContainer::UnRegisterData() {
  ((PS2ModelContainer *)(this->actualModelContainer_m))->unregisterContainer();
  return;
}

// 0x2c63e0 CPS2ModelContainer::AreYouDoneYet
bool CPS2ModelContainer::AreYouDoneYet() {
  bool areYouDoneYet2;
  
  areYouDoneYet2 = ((PS2ModelContainer *)(this->actualModelContainer_m))->areYouDoneYet();
  return areYouDoneYet2;
}

// 0x2c6400 CPS2ModelContainer::GetChunkID
uint32 CPS2ModelContainer::GetChunkID() {
  return 0x32434d47;
}

// 0x2c6410 CPS2ModelContainer::Initialise
void CPS2ModelContainer::Initialise(EModelContainer type, void *data) {
  this->type_m = type;
  return;
}

// 0x2c6418 CPS2ModelContainer::Release
void CPS2ModelContainer::Release() {
  return;
}

// 0x2c6420 CPS2ModelContainer::UpdateModel
bool CPS2ModelContainer::UpdateModel(struct SUpdateModel *data) {
  ((PS2ModelContainer *)(this->actualModelContainer_m))->updateModel(data);
  return false;
}

// 0x2c6440 CPS2ModelContainer::SetActualModelContainer
void CPS2ModelContainer::SetActualModelContainer(struct PS2ModelContainer *modelContainer) {
	this->actualModelContainer_m = modelContainer;
	modelContainer->setDrawFunction(&CPS2ModelContainer::Draw, this);
}

// 0x2c6478 CPS2ModelContainer::GetActualModelContainer
struct PS2ModelContainer *CPS2ModelContainer::GetActualModelContainer() {
  return this->actualModelContainer_m;
}

// 0x2c6480 CPS2ModelContainer::BeginParticleGroupCreation
void CPS2ModelContainer::BeginParticleGroupCreation() {
  ((PS2ModelContainer *)(this->actualModelContainer_m))->beginParticleModelContainer();
  return;
}

// 0x2c64a0 CPS2ModelContainer::AddParticleGroup
PI_MODEL_HANDLE CPS2ModelContainer::AddParticleGroup(struct SParticleGroup *data) {
	return this->actualModelContainer_m->addParticleModel(data);
}

// 0x2c64c0 CPS2ModelContainer::EndParticleGroupCreation
void CPS2ModelContainer::EndParticleGroupCreation() {
  ((PS2ModelContainer *)(this->actualModelContainer_m))->endParticleModelContainer();
  return;
}

// 0x2c64e0 CPS2ModelContainer::UpdateParticles
void CPS2ModelContainer::UpdateParticles(struct SUpdateParticle *data) {
  ((PS2ModelContainer *)(this->actualModelContainer_m))->updateParticleModel(data);
  return;
}

// 0x2c6500 CPS2ModelContainer::UpdateParticles
void CPS2ModelContainer::UpdateParticles(struct SUpdateLineParticle *data) {
  ((PS2ModelContainer *)(this->actualModelContainer_m))->updateParticleModel(data);
  return;
}

// 0x2c6520 CPS2ModelContainer::SetDrawInterface
void CPS2ModelContainer::SetDrawInterface(struct CAutoPtr_IDrawToModelContainer_int_ piDrawToModelContainer) {
  (this->drawToModelContainer_m).m_pPointer = piDrawToModelContainer.m_pPointer;
  return;
}

// 0x2c6528 CPS2ModelContainer::Draw
void CPS2ModelContainer::Draw() {
  return;
}

// 0x2c6530 CPS2ModelContainer::Draw
void CPS2ModelContainer::Draw(void *self) {
	CPS2ModelContainer *container = (CPS2ModelContainer *)self;
	IDrawToModelContainer *draw = container->drawToModelContainer_m.m_pPointer;
	if (draw != nullptr) {
		// vtable[2] Draw(CAutoPtr<IModelContainer>): the PS2 passes the container itself ($5 = self)
		CAutoPtr_IModelContainer_int_ mc;
		mc.m_pPointer = static_cast<IModelContainer *>(container);
		draw->Draw(mc);
	}
}

