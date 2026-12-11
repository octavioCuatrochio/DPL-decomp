// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Spooling/CitySpoolBufferHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/CitySpoolBufferHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x28b2b8 SpoolManagerBufferHandler::ContainsAnInteriorInt
bool SpoolManagerBufferHandler::ContainsAnInteriorInt() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_ownedBy != nullptr) {
    bVar1 = ((SpoolableEntity *)(this->m_ownedBy))->IsAnInteriorInt();
  }
  return bVar1;
}

// 0x28b2e8 SpoolManagerBufferHandler::Initialise
void SpoolManagerBufferHandler::Initialise(ESpoolType eSpoolType, int nSize) {
  CAutoPtr_CitySpoolBuffer_int_ createBuffer;
  
  this->m_size = nSize;
  this->m_ownedBy = nullptr;
  createBuffer = ((CitySpoolLoader *)(_7hamster_g_aSingletons[ESingletonType_CitySpoolLoader]))->CreateBuffer(eSpoolType, nSize);
  (this->m_piBuffer).m_pPointer = createBuffer.m_pPointer;
  this->m_active = false;
  this->m_ditching = false;
  return;
}

// 0x28b328 SpoolManagerBufferHandler::Release
void SpoolManagerBufferHandler::Release() {
  char cVar1;
  
  if (this->m_ownedBy == (SpoolableEntity *)0x0) {
    cVar1 = this->m_ditching;
  }
  else {
    this->DitchContents();
    cVar1 = this->m_ditching;
  }
  if (cVar1 != '\0') {
    ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->CitySpoolBuffer::AreYouDoneYet();
    this->m_ditching = false;
  }
  ((CitySpoolLoader *)(_7hamster_g_aSingletons[0x4d]))->CitySpoolLoader::DeleteBuffer(this->m_piBuffer);
  return;
}

// 0x28b388 SpoolManagerBufferHandler::IsFree
bool SpoolManagerBufferHandler::IsFree() {
  bool areYouDoneYet;
  SpoolableEntity *pSVar2;
  
  if (this->m_ditching == false) {
    pSVar2 = this->m_ownedBy;
  }
  else {
    areYouDoneYet = ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->AreYouDoneYet();
    if (areYouDoneYet) {
      this->m_ditching = false;
    }
    pSVar2 = (SpoolableEntity *)(uint)this->m_ditching;
  }
  return pSVar2 == nullptr;
}

// 0x28b3d0 SpoolManagerBufferHandler::TTN
float SpoolManagerBufferHandler::TTN() {
  float tTN;
  
  tTN = ((SpoolableEntity *)(this->m_ownedBy))->TTN();
  return tTN;
}

// 0x28b3f0 SpoolManagerBufferHandler::UpdateActivationState
void SpoolManagerBufferHandler::UpdateActivationState() {
  char cVar1;
  ESrStatus status;
  bool bVar3;
  float tTN;
  
  bVar3 = false;
  if (this->m_ownedBy != nullptr) {
    tTN = ((SpoolableEntity *)(this->m_ownedBy))->TTN();
    if (tTN != 0.0f) {
      cVar1 = this->m_active;
      goto LAB_0028b444;
    }
    status = ((SpoolableEntity *)(this->m_ownedBy))->GetStatus();
    bVar3 = status == ESrStatusResident;
  }
  cVar1 = this->m_active;
LAB_0028b444:
  if (bVar3 != (bool)cVar1) {
    this->m_active = bVar3;
    if (bVar3 == false) {
      ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->Deactivate();
    }
    else {
      ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->Activate();
    }
  }
  return;
}

// 0x28b480 SpoolManagerBufferHandler::StartLoading
void SpoolManagerBufferHandler::StartLoading(struct SpoolableEntity *pThingToLoad) {
  bool registerData;
  int nIndex;
  
  this->m_ownedBy = pThingToLoad;
  pThingToLoad->SetStatus(ESrStatusLoading);
  nIndex = pThingToLoad->GetChunkID();
  registerData = ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->RegisterData(nIndex);
  if (registerData) {
    this->m_loadFailed = false;
  }
  else {
    this->m_loadFailed = true;
  }
  _registerunregistercount = _registerunregistercount + 1;
  return;
}

// 0x28b4f0 SpoolManagerBufferHandler::DitchContents
void SpoolManagerBufferHandler::DitchContents() {
  ((SpoolableEntity *)(this->m_ownedBy))->SetStatus(ESrStatusAbsent);
  this->m_ownedBy = nullptr;
  if (this->m_active != false) {
    this->m_active = false;
    ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->Deactivate();
  }
  if (this->m_loadFailed == false) {
    ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->UnregisterData();
  }
  this->m_ditching = true;
  _registerunregistercount = _registerunregistercount + -1;
  return;
}

// 0x28b560 SpoolManagerBufferHandler::LockBuffer
int SpoolManagerBufferHandler::LockBuffer() {
  int lockBuffer;
  
  lockBuffer = ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->LockBuffer();
  return lockBuffer;
}

// 0x28b580 SpoolManagerBufferHandler::UnlockBuffer
int SpoolManagerBufferHandler::UnlockBuffer() {
  int unlockBuffer;
  
  unlockBuffer = ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->UnlockBuffer();
  return unlockBuffer;
}

// 0x28b5a0 SpoolManagerBufferHandler::IsBufferLocked
bool SpoolManagerBufferHandler::IsBufferLocked() {
  bool isBufferLocked;
  
  isBufferLocked = ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->IsBufferLocked();
  return isBufferLocked;
}

// 0x28b5c0 SpoolManagerBufferHandler::GetData
void *SpoolManagerBufferHandler::GetData() {
  void *data;
  
  data = ((CitySpoolBuffer *)((this->m_piBuffer).m_pPointer))->GetData();
  return data;
}

