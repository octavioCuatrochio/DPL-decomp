// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/LifeEntityManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/LifeEntityManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a38b8 CLifeEntityManager::~CLifeEntityManager
CLifeEntityManager::~CLifeEntityManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t size2;
  int iVar3;
  
  size2 = (this->m_RemoveRendered).m_size;
  if (size2 == 0) {
    size2 = (this->m_RemoveUpdated).m_size;
  }
  else {
    iVar3 = size2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    size2 = (this->m_RemoveUpdated).m_size;
  }
  if (size2 != 0) {
    iVar3 = size2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }
  size2 = (this->m_RenderedEntities).m_size;
  if (size2 == 0) {
    size2 = (this->m_UpdatedEntities).m_size;
  }
  else {
    iVar3 = size2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    size2 = (this->m_UpdatedEntities).m_size;
  }
  if (size2 != 0) {
    for (iVar3 = size2 - 2; iVar3 != -1; iVar3 = iVar3 + -1) {
    }
  }
  return;
}

// 0x1a39e8 CLifeEntityManager::Render
void CLifeEntityManager::Render(struct CAutoPtr_IViewport_Draw_int_ viewport) {
	this->m_bRendering = true;
	if (this->m_RenderedEntities.m_size != 0) {
		size_t index = 0;
		do {
			ILifeEntity *entity = this->m_RenderedEntities.m_array[index].m_pPointer;
			index++;
			entity->Render(viewport);
		} while (index != this->m_RenderedEntities.m_size);
	}
	this->m_bRendering = false;
	if (this->m_RemoveRendered.m_size != 0) {
		size_t index = 0;
		do {
			CAutoPtr_ILifeEntity_int_ entity = this->m_RemoveRendered.m_array[index];
			index++;
			InternalUnregisterRender(entity);
		} while (index != this->m_RemoveRendered.m_size);
	}
	this->m_RemoveRendered.m_size = 0;
}

// 0x1a3b20 CLifeEntityManager::Update
void CLifeEntityManager::Update() {
	this->m_bUpdating = true;
	if (this->m_UpdatedEntities.m_size != 0) {
		size_t index = 0;
		do {
			ILifeEntity *entity = this->m_UpdatedEntities.m_array[index].m_pPointer;
			index++;
			entity->Update();
		} while (index != this->m_UpdatedEntities.m_size);
	}
	this->m_bUpdating = false;
	if (this->m_RemoveUpdated.m_size != 0) {
		size_t index = 0;
		do {
			CAutoPtr_ILifeEntity_int_ entity = this->m_RemoveUpdated.m_array[index];
			index++;
			UnregisterUpdate(entity);
		} while (index != this->m_RemoveUpdated.m_size);
	}
	this->m_RemoveUpdated.m_size = 0;
}

// 0x1a3c58 CLifeEntityManager::UnregisterUpdate
void CLifeEntityManager::UnregisterUpdate(struct CAutoPtr_ILifeEntity_int_ entity) {
	if (this->m_bUpdating) {
		this->m_RemoveUpdated.m_array[this->m_RemoveUpdated.m_size] = entity;
		this->m_RemoveUpdated.m_size = this->m_RemoveUpdated.m_size + 1;
		return;
	}
	for (size_t index = 0; index != this->m_UpdatedEntities.m_size; index++) {
		if (this->m_UpdatedEntities.m_array[index].m_pPointer == entity.m_pPointer) {
			for (size_t next = index + 1; next < this->m_UpdatedEntities.m_size; next++) {
				this->m_UpdatedEntities.m_array[next - 1] = this->m_UpdatedEntities.m_array[next];
			}
			this->m_UpdatedEntities.m_size = this->m_UpdatedEntities.m_size - 1;
			return;
		}
	}
}

// 0x1a3d40 CLifeEntityManager::InternalUnregisterRender
void CLifeEntityManager::InternalUnregisterRender(struct CAutoPtr_ILifeEntity_int_ entity) {
	if (this->m_bRendering) {
		this->m_RemoveRendered.m_array[this->m_RemoveRendered.m_size] = entity;
		this->m_RemoveRendered.m_size = this->m_RemoveRendered.m_size + 1;
		return;
	}
	for (size_t index = 0; index != this->m_RenderedEntities.m_size; index++) {
		if (this->m_RenderedEntities.m_array[index].m_pPointer == entity.m_pPointer) {
			for (size_t next = index + 1; next < this->m_RenderedEntities.m_size; next++) {
				this->m_RenderedEntities.m_array[next - 1] = this->m_RenderedEntities.m_array[next];
			}
			this->m_RenderedEntities.m_size = this->m_RenderedEntities.m_size - 1;
			return;
		}
	}
}

// 0x1a3e58 CLifeEntityManager::Flush
void CLifeEntityManager::Flush() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  int iVar3;
  
  sVar2 = (this->m_UpdatedEntities).m_size;
  if (sVar2 == 0) {
    (this->m_UpdatedEntities).m_size = 0;
  }
  else {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    (this->m_UpdatedEntities).m_size = 0;
  }
  sVar2 = (this->m_RenderedEntities).m_size;
  iVar3 = sVar2 - 2;
  if (sVar2 != 0) {
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }
  (this->m_RenderedEntities).m_size = 0;
  return;
}

// 0x1a3ee0 CLifeEntityManager::RegisterUpdate
void CLifeEntityManager::RegisterUpdate(struct CAutoPtr_ILifeEntity_int_ entity) {
	this->m_UpdatedEntities.m_array[this->m_UpdatedEntities.m_size] = entity;
	this->m_UpdatedEntities.m_size = this->m_UpdatedEntities.m_size + 1;
}

// 0x1a3f08 CLifeEntityManager::RegisterRender
void CLifeEntityManager::RegisterRender(struct CAutoPtr_ILifeEntity_int_ entity) {
  this->InternalRegisterRender(entity);
  return;
}

// 0x1a3f28 CLifeEntityManager::UnregisterRender
void CLifeEntityManager::UnregisterRender(struct CAutoPtr_ILifeEntity_int_ entity) {
  this->InternalUnregisterRender(entity);
  return;
}

// 0x1a3f48 CLifeEntityManager::InternalRegisterRender
void CLifeEntityManager::InternalRegisterRender(struct CAutoPtr_ILifeEntity_int_ entity) {
	this->m_RenderedEntities.m_array[this->m_RenderedEntities.m_size] = entity;
	this->m_RenderedEntities.m_size = this->m_RenderedEntities.m_size + 1;
}

