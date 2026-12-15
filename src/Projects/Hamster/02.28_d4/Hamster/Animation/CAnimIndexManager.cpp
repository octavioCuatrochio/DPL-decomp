// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAnimIndexManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAnimIndexManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a7970 CAnimIndexManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CAnimIndexManager::CreateModule() {
	// the IChunkDataModule sub-object of this manager (null stays null)
	struct CAutoPtr_IChunkDataModule_int_ module;
	module.m_pPointer = this ? static_cast<IChunkDataModule *>(this) : nullptr;
	return module;
}

// 0x2a7980 CAnimIndexManager::DeleteModule
void CAnimIndexManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
  return;
}

// 0x2a7988 CAnimIndexManager::RegisterData
void CAnimIndexManager::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
  void *p_vData;
  
  p_vData = pFileChunker->GetChunkData(nChunk);
  this->LoadAnimationIndex(p_vData);
  return;
}

// 0x2a79c0 CAnimIndexManager::UnRegisterData
void CAnimIndexManager::UnRegisterData() {
  this->m_lNumIndecesRegistered = 0;
  this->m_p_ClipIndex = nullptr;
  this->m_p_vIndexMemory = 0;
  this->m_lNumIndexEntries = 0;
  return;
}

// 0x2a79d8 CAnimIndexManager::LoadAnimationIndex
bool CAnimIndexManager::LoadAnimationIndex(void *p_vData) {
	// locals in the PS2 build (incl. inlined callees):
	// short sNumAnims;
	// int i;
	// uint32 *p_uiHack;
	// data blob: [?, ?, short numAnims at +2, then the index entries from +4]
	this->m_p_vIndexMemory = p_vData;
	this->m_p_ClipIndex = (AnimLib__CAnimClipIndex *)((char *)p_vData + 4);
	short sNumAnims = *(short *)((char *)p_vData + 2);
	if (sNumAnims > 0) {
		int i = 0;
		int count = sNumAnims;
		do {
			this->m_p_ClipIndex[i].m_p_Clip = 0;
			i = i + 1;
			count = count - 1;
		} while (count != 0);
	}
	this->m_lNumIndexEntries = sNumAnims;
	return true;
}

// 0x2a7a20 CAnimIndexManager::RegisterClipWithIndex
void CAnimIndexManager::RegisterClipWithIndex(struct AnimLib__CAnimClip *p_clip) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	int i = 0;
	if (this->m_lNumIndexEntries > 0) {
		do {
			AnimLib__Id &indexId = this->m_p_ClipIndex[i].GetClipId();
			AnimLib__Id &clipId = p_clip->GetClipId();
			if (indexId == clipId) {
				if (!this->m_p_ClipIndex[i].IsValid()) {
					this->m_p_ClipIndex[i].SetClip(p_clip);
					this->m_lNumIndecesRegistered = this->m_lNumIndecesRegistered + 1;
				}
				return;
			}
			i = i + 1;
		} while ((long long)i < this->m_lNumIndexEntries);
	}
}

// 0x2a7ae8 CAnimIndexManager::UnRegisterClipWithIndex
void CAnimIndexManager::UnRegisterClipWithIndex(struct AnimLib__CAnimClip *p_clip) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	int i = 0;
	if (this->m_lNumIndexEntries > 0) {
		do {
			AnimLib__Id &indexId = this->m_p_ClipIndex[i].GetClipId();
			AnimLib__Id &clipId = p_clip->GetClipId();
			if (indexId == clipId) {
				if (this->m_p_ClipIndex[i].IsValid()) {
					this->m_p_ClipIndex[i].Release();
					this->m_lNumIndecesRegistered = this->m_lNumIndecesRegistered - 1;
				}
				return;
			}
			i = i + 1;
		} while ((long long)i < this->m_lNumIndexEntries);
	}
}

// 0x2a7bb0 CAnimIndexManager::GetClipIndexEntry
struct AnimLib__CAnimClipIndex *CAnimIndexManager::GetClipIndexEntry(struct AnimLib__Id &id) {
	// locals in the PS2 build (incl. inlined callees):
	// int first;
	// int last;
	// int mid;
	int first = 0;
	int last = (int)(this->m_lNumIndexEntries - 1);
	int mid = 0;
	if (last >= 0) {
		while (true) {
			int sum = first + last;
			mid = (sum + (int)((uint32_t)sum >> 31)) >> 1;
			AnimLib__Id &midId = this->m_p_ClipIndex[mid].GetClipId();
			if (midId > id) {
				last = mid - 1;
			} else {
				AnimLib__Id &midId2 = this->m_p_ClipIndex[mid].GetClipId();
				if (!(midId2 < id)) {
					break;
				}
				first = mid + 1;
			}
			if (last < first) {
				break;
			}
		}
	}
	AnimLib__Id &entryId = this->m_p_ClipIndex[mid].GetClipId();
	if (entryId == id) {
		return &this->m_p_ClipIndex[mid];
	}
	return nullptr;
}

