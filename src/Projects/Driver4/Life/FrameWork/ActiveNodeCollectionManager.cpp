// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/ActiveNodeCollectionManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ActiveNodeCollectionManager.cpp
#include "dpl.h"
#include <stdio.h>
#include <string.h>
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a2de0 CActiveNodeCollectionManager::Apply
void CActiveNodeCollectionManager::Apply() {
	for (uint32 i = 0; i < m_ActionList.m_size; i++) {
		ENTRY &entry = m_ActionList.m_array[i];
		if (entry.action == kAddNode) {
			m_pActiveCollection.m_pPointer->AddNode(entry.node);
		} else if (entry.action == kRemoveNode) {
			m_pActiveCollection.m_pPointer->Remove(entry.node);
		}
	}
	// inlined fixed_vector::clear(): element destructors are empty
	m_ActionList.m_size = 0;
}

// 0x1a2ed8 CActiveNodeCollectionManager::PushAction
void CActiveNodeCollectionManager::PushAction(kAction action, struct CAutoPtr_ILifeNode_int_ node) {
	if (0x43 < m_ActionList.m_size) {
		SLifeEventDebugging *pSVar2 = &ri__singleton_SLifeEventDebugging___get();
		char *pcVar1 = pSVar2->p;
		if (pcVar1 != (char *)0) {
			int ownerId = node.m_pPointer->GetOwnerID();
			int64 uid1 = node.m_pPointer->GetUID();
			int64 uid2 = node.m_pPointer->GetUID();
			snprintf(pSVar2->p, (size_t)(int)((intptr_t)pSVar2 - (intptr_t)(pcVar1 - 0xff)),
			         "Script Problem: \n Too many nodes are being activated at once. The maximum in 68\n Mission ID : %d \nLast Node UID to cause this :\n 0x%08x%08x",
			         ownerId, (int)(uid1 >> 32), (int)uid2);
			if (pSVar2->p != (char *)0) {
				pSVar2->p = pSVar2->p + strlen(pSVar2->p);
			}
		}
		pSVar2 = &ri__singleton_SLifeEventDebugging___get();
		if (pSVar2->p != (char *)0) {
			unsigned short utfBuffer[260];
			unsigned short *dest = utfBuffer;
			const char *src = pSVar2->buffer;
			while (*src != '\0') {
				*dest++ = (unsigned short)(short)*src++;
			}
			*dest = 0;
			((IFramework *)_7hamster_g_aSingletons[0xc])->Abort((UTF16 *)utfBuffer);
		} else {
			pSVar2->buffer[0] = '\0';
			pSVar2->p = pSVar2->buffer;
		}
	}
	ENTRY &e = m_ActionList.m_array[m_ActionList.m_size];
	e.action = action;
	e.node = node;
	m_ActionList.m_size = m_ActionList.m_size + 1;
}

// 0x1a30c8 CActiveNodeCollectionManager::~CActiveNodeCollectionManager
CActiveNodeCollectionManager::~CActiveNodeCollectionManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// size_t size;
  size_t sVar1;
  int iVar2;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();
  (&d)->operator()((this->m_pActiveCollection).m_pPointer);
  sVar1 = (this->m_ActionList).m_size;
  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }
  return;
}

// 0x1a3158 CActiveNodeCollectionManager::BroadcastUpdate
void CActiveNodeCollectionManager::BroadcastUpdate() {
  ILifeNodeCollection *pIVar1;
  
  pIVar1 = (this->m_pActiveCollection).m_pPointer;
  (pIVar1)->BroadcastUpdate();
  return;
}

// 0x1a3188 CActiveNodeCollectionManager::DisableActiveNodes
void CActiveNodeCollectionManager::DisableActiveNodes() {
	LifeNodeIterator iterator(m_pActiveCollection);
	while (!iterator.IsDone()) {
		iterator.Remove();
	}
	if (m_ActionList.m_size != 0) {
		// inlined fixed_vector::clear(): element destructors are empty
		m_ActionList.m_size = 0;
	}
}

