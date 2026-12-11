// STATUS: PORTED untested: 0x2a78c8 RegisterData (PS2 crashes on random input; reviewed)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAnimClipsModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAnimClipsModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a5ef0 CAnimClipsModule::UnRegisterData
void CAnimClipsModule::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// size_t index;
	// size_t size;
	uint32 i = 0;
	this->m_bDataRegistered = false;
	CAnimIndexManager *indexManager = (CAnimIndexManager *)_7hamster_g_aSingletons[0x19];
	if (this->m_kcPointers.m_size != 0) {
		do {
			AnimLib__CAnimClip *clip = this->m_kcPointers.m_array[i].m_clip;
			i = i + 1;
			indexManager->UnRegisterClipWithIndex(clip);
		} while (i < this->m_kcPointers.m_size);
	}
	for (size_t n = 0; n < this->m_kcPointers.m_size; n++) {
		this->m_kcPointers.m_array[n].m_clip = nullptr;
	}
	this->m_kcPointers.m_size = 0;
	this->m_uiEntryID = 0xffff;
}

// 0x2a5fb8 CAnimClipsModule::LoadAnimationFileFromMemory
bool CAnimClipsModule::LoadAnimationFileFromMemory(void *clipMemory) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimClip *loadedClip;
	// uint32 iAnimation;
	// struct AnimLib__CAnimClip *pClip;
	// size_t index;
	// struct CClipArrayElement *__first;
	// int __n;
	// int __k;
	CBinaryKeyFrameAnimationLoader *loader = (CBinaryKeyFrameAnimationLoader *)_7hamster_g_aSingletons[0x17];
	uint32 iAnimation = 0;
	while (true) {
		uint32 nClips = 0;
		if (loader->m_animation_data_buffer != nullptr) {
			nClips = loader->m_nClipsToLoad;
		}
		if (nClips <= iAnimation) {
			return true;
		}
		AnimLib__CAnimClip *loadedClip = nullptr;
		if (loader->m_iNextClip < loader->m_nClipsToLoad) {
			loadedClip = new (loader->m_pClipMem) AnimLib__CAnimClip();
			size_t clipSize = loadedClip->GetClipSize();
			loader->m_pClipMem = loader->m_pClipMem + clipSize;
			loader->m_iNextClip = loader->m_iNextClip + 1;
		}
		if (loadedClip == nullptr) {
			return false;
		}
		this->AddClip(loadedClip);
		iAnimation = iAnimation + 1;
		// std::sort(m_kcPointers.begin(), m_kcPointers.end())
		CClipArrayElement *first = this->m_kcPointers.m_array;
		CClipArrayElement *last = first + this->m_kcPointers.m_size;
		if (first != last) {
			int n = (int)(last - first);
			int k = 0;
			if (n != 1) {
				do {
					n = n >> 1;
					k = k + 1;
				} while (n != 1);
			}
			__introsort_loop_CAnimClipsModule__CClipArrayElement____CAnimClipsModule__CClipArrayElement__int_(first, last, nullptr, k << 1);   // dpl.h names: (first, last, value_type* tag, depth) in PS2 register order
			__final_insertion_sort_CAnimClipsModule__CClipArrayElement___(first, last);
		}
	}
}

// 0x2a6100 CAnimClipsModule::AddClip
bool CAnimClipsModule::AddClip(struct AnimLib__CAnimClip *Clip) {
	// PS2: the clip goes into m_kcPointers[size] (always: the compare against a stack local is never equal),
	// size++, then the clip is registered with the anim index manager
	this->m_kcPointers.m_array[this->m_kcPointers.m_size].m_clip = Clip;
	this->m_kcPointers.m_size = this->m_kcPointers.m_size + 1;
	((CAnimIndexManager *)(_7hamster_g_aSingletons[ESingletonType_AnimIndexManager]))->RegisterClipWithIndex(Clip);
	return true;
}

// 0x2a7850 CAnimClipsModule::~CAnimClipsModule
CAnimClipsModule::~CAnimClipsModule() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
	// vtable store has no PC equivalent; the deleting-destructor "delete this" is C++'s job
	for (size_t n = 0; n < this->m_kcPointers.m_size; n++) {
		this->m_kcPointers.m_array[n].m_clip = nullptr;
	}
}

// 0x2a78c8 CAnimClipsModule::RegisterData
void CAnimClipsModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// int iSize;
	// void *p_vData;
	// t_AnimationFileHeader *data_buffer;
	// int iBufferSize;
	// uint8 *pClipMem;
	this->m_bDataRegistered = true;
	uintptr chunkSize = pFileChunker->GetChunkSize(nChunk);
	void *clipMemory = pFileChunker->GetChunkData(nChunk);
	CBinaryKeyFrameAnimationLoader *loader = (CBinaryKeyFrameAnimationLoader *)_7hamster_g_aSingletons[0x17];
	loader->m_animation_data_buffer_size = (uint32)chunkSize;
	loader->m_nClipsToLoad = 0;
	loader->m_iNextClip = 0;
	loader->m_animation_data_buffer = clipMemory;
	t_AnimationFileHeader *header = (t_AnimationFileHeader *)clipMemory;
	uint16 entryID = header->uiEntryID;
	loader->m_uiEntryID = entryID;
	loader->m_pClipMem = (uint8 *)clipMemory + 0x10;
	loader->m_nClipsToLoad = header->nClips;
	this->m_uiEntryID = entryID;
	this->LoadAnimationFileFromMemory(clipMemory);
}

