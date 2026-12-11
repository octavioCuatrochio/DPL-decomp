// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Audio/CharacterSoundLoader.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/CharacterSoundLoader.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21b968 CharacterSoundLoader::CharacterSoundLoader
CharacterSoundLoader::CharacterSoundLoader() {
  this->m_eState = EState_Invalid;
}

// 0x21b978 CharacterSoundLoader::~CharacterSoundLoader
CharacterSoundLoader::~CharacterSoundLoader() {
  return;
}

// 0x21b9a0 CharacterSoundLoader::Initialise
void CharacterSoundLoader::Initialise(char *szFilename) {
  uint32 uiOffsetFromStart;
  bool bVar1;
  RI_HFILE iHandle;
  uint32 *puVar2;
  void *pvVar3;
  
  iHandle = fileOpen(szFilename,0);
  this->m_hFile = iHandle;
  fileRead(iHandle,this,0x800);
  do {
    bVar1 = fileIsBusy(this->m_hFile);
  } while (bVar1);
  puVar2 = (uint32 *)(memalign_dbg(0x40,(this->m_header).charLookupSize, (char *)"z:/Projects/Driver4/Simulation/Audio/CharacterSoundLoader.cpp",0x27));
  uiOffsetFromStart = (this->m_header).offsetCharLookup;
  this->m_pCharLookup = puVar2;
  fileSeek(this->m_hFile,uiOffsetFromStart);
  do {
    bVar1 = fileIsBusy(this->m_hFile);
  } while (bVar1);
  fileRead(this->m_hFile,this->m_pCharLookup,(this->m_header).charLookupSize);
  do {
    bVar1 = fileIsBusy(this->m_hFile);
  } while (bVar1);
  pvVar3 = memalign_dbg(0x40,(this->m_header).sampleDataSize, (char *)"z:/Projects/Driver4/Simulation/Audio/CharacterSoundLoader.cpp",0x33);
  this->m_pDataBuffer = pvVar3;
  this->m_eState = (EState__73_10338)(EState_Idle);
  return;
}

// 0x21ba80 CharacterSoundLoader::Release
void CharacterSoundLoader::Release() {
  fileClose(this->m_hFile);
  this->m_hFile = -1;
  free_dbg(this->m_pDataBuffer);
  free_dbg(this->m_pCharLookup);
  this->m_pDataBuffer = 0;
  this->m_eState = EState_Invalid;
  this->m_pCharLookup = nullptr;
  return;
}

// 0x21bad0 CharacterSoundLoader::Load
void CharacterSoundLoader::Load(uint charType, uint sample) {
	// PS2: seek to offsetSamples[group] + sample * sampleDataSize (32-bit wrap), then state = Seeking
	uint uVar1 = this->FindCharacterGroup(charType);
	fileSeek(this->m_hFile, this->m_header.offsetSamples[uVar1] + sample * this->m_header.sampleDataSize);
	this->m_eState = EState_Seeking;
}

// 0x21bb30 CharacterSoundLoader::AreYouDoneYet
bool CharacterSoundLoader::AreYouDoneYet() {
  bool bVar1;
  
  switch(this->m_eState) {
  case EState_Seeking:
    bVar1 = fileIsBusy(this->m_hFile);
    if (bVar1) {
      return false;
    }
    fileRead(this->m_hFile,this->m_pDataBuffer,(this->m_header).sampleDataSize);
    this->m_eState = EState__73_10338__EState_Loading;
    break;
  case EState__73_10338__EState_Loading:
    bVar1 = fileIsBusy(this->m_hFile);
    if (bVar1) {
      return false;
    }
    this->m_eState = EState_Loaded;
    break;
  case EState_Loaded:
    return true;
  }
  return false;
}

// 0x21bbd0 CharacterSoundLoader::IsBusy
bool CharacterSoundLoader::IsBusy() {
  long lVar1;
  
  if ((this->m_eState == EState_Idle) && (lVar1 = ((CFileSystemPS2 *)(_7hamster_g_aSingletons[ESingletonType_FileSystem]))->IsBusy(), lVar1 == 0)) {
    return false;
  }
  return true;
}

// 0x21bc28 CharacterSoundLoader::GetDataPointer
void *CharacterSoundLoader::GetDataPointer() {
  return this->m_pDataBuffer;
}

// 0x21bc30 CharacterSoundLoader::Finished
void CharacterSoundLoader::Finished() {
  this->m_eState = (EState__73_10338)(EState_Idle);
  return;
}

// 0x21bc38 CharacterSoundLoader::FindCharacterGroup
uint CharacterSoundLoader::FindCharacterGroup(uint type) {
  if (type < *this->m_pCharLookup) {
    return this->m_pCharLookup[type + 1];
  }
  return 0;
}

