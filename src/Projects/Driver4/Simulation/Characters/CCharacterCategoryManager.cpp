// STATUS: PORTED untested: 0x232068 SetEra (PS2 crashes on random input; reviewed). rand = newlib ps2_rand
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Characters/CCharacterCategoryManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacterCategoryManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_libc.h"
#include "fuz_inline.h"
#include "vu0_math.h"
#include <string.h>

// 0x230e78 CCharacterCategoryManager::CCharacterCategoryManager
CCharacterCategoryManager::CCharacterCategoryManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int seed;
	// int i;
	// uint32 i;
	// struct SCharacterSelectionItem itemTemp;
	// uint32 j;
	m_categoryMap.m_size = 0;
	m_selectionMap.m_size = 0;
	// PS2 vtable store: no PC equivalent
	m_randomGenerator.seed(0x1e22b);
	m_bCategoryMapValid = false;
	// inlined HamsterRandomClass reseed from rand()
	uint32 seed = (uint32)ps2_rand() | 1u;
	m_randomGenerator.m_index = 0;
	for (int i = 0; i <= 16; i++) {
		m_randomGenerator.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3u + 0x23ec4eu;
	}
	for (int i = 0x13; i >= 0; i--) {
		m_randomGenerator.asInt32();
	}
	m_eCharacterPlayer = (ECharacterType)0x1d;
	m_eCCMEra = ECCMEra_Undefined;
	m_uiNumSkinsLoaded = 0;
	m_uiNumInstancesActive = 0;
	m_uiIdleCounter = 0;
	m_uiNumCopsLoaded = 0;
	m_uiNumPreferredLoaded = 0;
	m_bAvatarSet = false;
	m_bPreferredRequested = false;
	m_bCopRequested = false;
	m_bPolicePresence = false;
	m_eDefaultPed = (ECharacterType)0;
	g_uiNumCharactersDefined = 0xce;
	// sort g_a_Characters so that entry i describes character type i
	for (uint32 i = 0; i < g_uiNumCharactersDefined; i++) {
		SCharacterSelectionItem itemTemp = g_a_Characters[i];
		for (uint32 j = 0; j < g_uiNumCharactersDefined; j++) {
			if ((uint32)g_a_Characters[j].m_eCharacter == i) {
				g_a_Characters[i] = g_a_Characters[j];
				g_a_Characters[j] = itemTemp;
				break;
			}
		}
	}
}

// 0x2310b0 CCharacterCategoryManager::~CCharacterCategoryManager
CCharacterCategoryManager::~CCharacterCategoryManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// size_t size;
  bool bVar1;
  size_t sVar2;
  uint32 uVar3;
  uint8 *puVar4;
  int iVar5;
  uint uVar6;
  
  uVar3 = g_uiNumCharactersDefined;

  uVar6 = 0;
  if (uVar3 != 0) {
    puVar4 = &g_a_Characters[0].m_ucFlags;
    do {
      puVar4[2] = '\0';
      uVar6 = uVar6 + 1;
      *puVar4 = '\0';
      puVar4 = puVar4 + 0x20;
    } while (uVar6 < uVar3);
  }
  sVar2 = (this->m_selectionMap).m_size;
  if (sVar2 != 0) {
    iVar5 = sVar2 - 2;
    do {
      bVar1 = iVar5 != -1;
      iVar5 = iVar5 + -1;
    } while (bVar1);
  }
  sVar2 = (this->m_categoryMap).m_size;
  if (sVar2 != 0) {
    for (iVar5 = sVar2 - 2; iVar5 != -1; iVar5 = iVar5 + -1) {
    }
  }
  return;
}

// 0x231198 CCharacterCategoryManager::BuildCharacterCategoryMap
void CCharacterCategoryManager::BuildCharacterCategoryMap() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// uint32 i;
	// struct SCharacterCategoryPair newMap;
	// size_t index;
	m_categoryMap.m_size = 0;
	for (uint32 i = 0; i < g_uiNumCharactersDefined; i++) {
		SCharacterSelectionItem &item = g_a_Characters[i];
		uint8 flags = item.m_ucFlags;
		if ((flags & 0x20) != 0 && ((flags & 1) != 0 || (flags & 2) != 0)) {
			SCharacterCategoryPair newMap;
			newMap.m_eCharacter = item.m_eCharacter;
			newMap.m_uiCategories = item.m_uiCategories;
			newMap.m_eProbability = EProbability_Normal;
			m_categoryMap.m_array[m_categoryMap.m_size] = newMap;
			m_categoryMap.m_size = m_categoryMap.m_size + 1;
		}
	}
	m_bCategoryMapValid = true;
}

// 0x231298 CCharacterCategoryManager::BuildSelectionMap
uint32 CCharacterCategoryManager::BuildSelectionMap(uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowEmptySelection, bool bIgnoreProbabilities) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiCloseMatch;
	// uint32 uiMatchValue;
	// uint32 uiProbabilityTotal;
	// size_t size;
	// uint32 uiCount;
	// struct SCharacterCategoryPair curr;
	// size_t index;
	uint32 uiProbabilityTotal = 0;
	uint32 uiCloseMatch = 0;
	uint32 closeIndex = 0;
	m_selectionMap.m_size = 0;
	for (uint32 index = 0; index < m_categoryMap.m_size; index++) {
		SCharacterCategoryPair curr = m_categoryMap.m_array[index];
		if (bIgnoreProbabilities) {
			curr.m_eProbability = EProbability_Low;
		}
		if ((curr.m_uiCategories & uiExcludeCategories) == 0) {
			uint32 uiMatchValue = curr.m_uiCategories & uiIncludeCategories;
			if (uiMatchValue == uiIncludeCategories) {
				uiProbabilityTotal += (uint32)curr.m_eProbability;
				m_selectionMap.m_array[m_selectionMap.m_size] = curr;
				m_selectionMap.m_size = m_selectionMap.m_size + 1;
			} else if (uiCloseMatch < uiMatchValue) {
				uiCloseMatch = uiMatchValue;
				closeIndex = index;
			}
		}
	}
	if (m_selectionMap.m_size != 0) {
		return uiProbabilityTotal;
	}
	SCharacterCategoryPair curr;
	if (uiCloseMatch == 0) {
		if (bAllowEmptySelection) {
			return 0;
		}
		curr = m_categoryMap.m_array[0];
	} else {
		curr = m_categoryMap.m_array[closeIndex];
	}
	if (bIgnoreProbabilities) {
		curr.m_eProbability = EProbability_Low;
	}
	uiProbabilityTotal += (uint32)curr.m_eProbability;
	m_selectionMap.m_array[m_selectionMap.m_size] = curr;
	m_selectionMap.m_size = m_selectionMap.m_size + 1;
	return uiProbabilityTotal;
}

// 0x2314d0 CCharacterCategoryManager::GetCharacterFromSelection
ECharacterType CCharacterCategoryManager::GetCharacterFromSelection(uint32 uiSeed, uint32 uiProbabilityTotal) {
	// locals in the PS2 build (incl. inlined callees):
	// int iProbabilityCount;
	// uint uiCount;
	// size_t index;
	if (m_selectionMap.m_size == 0) {
		return DefaultPed();
	}
	if (uiSeed == 0) {
		// inlined HamsterRandomClass::asUint32
		uiSeed = fuz_inline::hamster_uint32(m_randomGenerator);
	}
	uint32 size = (uint32)m_selectionMap.m_size;
	uint32 start = uiSeed % size;  // divu
	if (uiProbabilityTotal == 0) {
		return m_selectionMap.m_array[start].m_eCharacter;
	}
	int iProbabilityCount = (int)(uiSeed % uiProbabilityTotal);  // divu
	uint32 index = start;
	do {
		iProbabilityCount = iProbabilityCount - (int)m_selectionMap.m_array[index].m_eProbability;
		if (iProbabilityCount <= 0) {
			return m_selectionMap.m_array[index].m_eCharacter;
		}
		index = index + 1;
		if (index >= size) {
			index = 0;
		}
	} while (index != start);
	return m_selectionMap.m_array[index].m_eCharacter;
}

// 0x2315e0 CCharacterCategoryManager::Step
void CCharacterCategoryManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IPlayer *piPlayer;
	// uint32 uiSeed;
	// uint32 uiIndex;
	// int32 iCounter;
	// ECharacterType etypeNextCop;
	// uint32 uiNumCops;
	// bool *p_bLoadedArray;
	// ECharacterType *p_CopsArray;
	// bool bCharacterReleased;
	// bool bNominateCops;
	// bool bNominatePeds;
	// uint32 i;
	// uint32 uiLowestRefCount;
  short sVar1;
  void *pvVar2;
  bool bCharacterReleased;
  byte bVar4;
  IPlayer *piPlayer;
  CAutoPtr_IPlayerDriverBehaviour_int_ CVar6;
  CAutoPtr_ICharacter_int_ CVar7;
  ECCMEra EVar8;
  bool *pbVar9;
  uint32 uVar10;
  uint uVar11;
  int iVar12;
  int *piVar13;
  uint8 *puVar14;
  ulong uVar15;
  ulong uVar16;
  int iVar17;
  ECharacterType *pEVar18;
  int iVar19;
  int iVar20;
  ECharacterType EVar21;
  bool *pbVar22;
  float fVar23;
  bool bNominateCops;
  bool bNominatePeds;
  ECharacterType *p_CopsArray;
  bool *pbStack_58;
  
  piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
  if (piPlayer == (IPlayer *)0x0) {
    AP_LNSET<0,1>(sVar1, this->m_bPreferredRequested);
    AP_LNSET<1,1>(sVar1, this->m_bCopRequested);
  }
  else {
    CVar6 = (piPlayer)->GetDriverBehaviour();
    CVar7 = ((CVar6.m_pPointer))->GetCharacter();
    fVar23 = BITCAST(float,((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->GetFelonyLevel(CAutoPtr_const_ICharacter_int_{(decltype(CAutoPtr_const_ICharacter_int_::m_pPointer))(CVar7.m_pPointer)}, (AIFelonySystemPatrolCarTypeEnum)(0)));
    if (0.0f < fVar23) {
      this->m_bPolicePresence = true;
    }
    else {
      this->m_bPolicePresence = false;
    }
    AP_LNSET<0,1>(sVar1, this->m_bPreferredRequested);
    AP_LNSET<1,1>(sVar1, this->m_bCopRequested);
  }
  if (sVar1 != 0) {
    uVar10 = this->m_uiIdleCounter;
    goto LAB_00231a68;
  }
  if (this->m_bPolicePresence == false) {
    uVar11 = this->m_uiIdleCounter;
LAB_002318a0:
    if (uVar11 < 0x4b1) {
      uVar10 = this->m_uiIdleCounter;
      goto LAB_00231a68;
    }
    bCharacterReleased = false;
    if (2 < this->m_uiNumPreferredLoaded) {
      this->WhatToNominate(bNominateCops, bNominatePeds);
      pvVar2 = _7hamster_g_aSingletons[0x4c];
      uVar11 = 0;
      if (g_uiNumCharactersDefined != 0) {
        puVar14 = &g_a_Characters[0].m_ucFlags;
        do {
          if ((((*puVar14 & 0x20) != 0) && ((*puVar14 & 6) == 0)) && (puVar14[2] == 0)) {
            if ((*(uint *)(puVar14 + -6) & 4) == 0) {
              if (bNominatePeds != false) {
                bVar4 = *puVar14;
                goto LAB_0023194c;
              }
            }
            else if (bNominateCops != false) {
              bVar4 = *puVar14;
LAB_0023194c:
              bCharacterReleased = true;
              *puVar14 = bVar4 & 0xfe;
              ((SpoolableResourceManager *)(pvVar2))->SpoolableResourceManager::RequestPreferredReadyForLoad(SpooledPackageType_CharacterSkins);
              this->m_bCategoryMapValid = false;
              this->m_bPreferredRequested = true;
              break;
            }
          }
          uVar11 = uVar11 + 1;
          puVar14 = puVar14 + 0x20;
        } while (uVar11 < g_uiNumCharactersDefined);
      }
      if (bCharacterReleased) {
        this->m_uiIdleCounter = 0;
        goto LAB_00231a64;
      }
      uVar15 = 0xffffffffffffffff;
      uVar11 = 0;
      iVar12 = 0;
      if (g_uiNumCharactersDefined != 0) {
        puVar14 = &g_a_Characters[0].m_uiReferenceCount;
        iVar17 = 0;
        uVar16 = uVar15;
        iVar20 = iVar12;
        do {
          uVar15 = uVar16;
          iVar12 = iVar20;
          if (((puVar14[-2] & 0x20) != 0) && ((puVar14[-2] & 6) == 0)) {
            if ((*(uint *)(puVar14 + -8) & 4) == 0) {
              if (bNominatePeds != false) {
                bVar4 = *puVar14;
                goto LAB_00231a0c;
              }
            }
            else if (bNominateCops != false) {
              bVar4 = *puVar14;
LAB_00231a0c:
              uVar15 = (ulong)bVar4;
              iVar12 = iVar17;
              if (uVar16 <= bVar4) {
                uVar15 = uVar16;
                iVar12 = iVar20;
              }
            }
          }
          uVar11 = uVar11 + 1;
          iVar17 = iVar17 + 1;
          puVar14 = puVar14 + 0x20;
          uVar16 = uVar15;
          iVar20 = iVar12;
        } while (uVar11 < g_uiNumCharactersDefined);
      }
      if (uVar15 != 0xffffffffffffffff) {
        g_a_Characters[iVar12].m_ucFlags = g_a_Characters[iVar12].m_ucFlags & 0xfe;
        this->m_bCategoryMapValid = false;
      }
    }
    this->m_uiIdleCounter = 0;
  }
  else {
    if ((this->m_uiNumPreferredLoaded >> 1 <= this->m_uiNumCopsLoaded) || (2 < this->m_uiNumCopsLoaded)) {
      uVar11 = this->m_uiIdleCounter;
      goto LAB_002318a0;
    }
    if (this->m_uiNumPreferredLoaded < 3) {
      uVar10 = this->m_uiIdleCounter;
      goto LAB_00231a68;
    }
    iVar12 = (this->m_randomGenerator).m_index;
    if (iVar12 == 0) {
      iVar12 = 0x10;
    }
    else {
      iVar12 = iVar12 + -1;
    }
    (this->m_randomGenerator).m_index = iVar12;
    uVar10 = _25CCharacterCategoryManager_m_uiNumNowCops;
    piVar13 = (this->m_randomGenerator).m_state + iVar12;
    p_CopsArray = _25CCharacterCategoryManager_m_a_NowCops;
    pbVar22 = _25CCharacterCategoryManager_m_a_bNowCopsLoaded;
    iVar20 = 0;
    EVar21 = (ECharacterType)(0);
    *piVar13 = *piVar13 + (this->m_randomGenerator).m_state[(iVar12 + 5) % 0x11];
    iVar12 = (this->m_randomGenerator).m_state[(this->m_randomGenerator).m_index];
    EVar8 = this->GetEra();
    pvVar2 = _7hamster_g_aSingletons[0x4c];
    if (EVar8 == ECCMEra_Then) {
      p_CopsArray = _25CCharacterCategoryManager_m_a_ThenCops;
      pbVar22 = _25CCharacterCategoryManager_m_a_bThenCopsLoaded;
      uVar10 = _25CCharacterCategoryManager_m_uiNumThenCops;
    }
    iVar17 = uVar10 - 1;
    if (iVar17 != 0) {
      iVar12 = iVar12 % iVar17;
      pbStack_58 = pbVar22 + iVar17;
      iVar19 = iVar17 * 2;
      if (-1 < iVar19) {
        pbVar9 = pbVar22;
        do {
          if (*pbVar9 == false) {
            pEVar18 = p_CopsArray + iVar20;
            bCharacterReleased = ((SpoolableResourceManager *)(pvVar2))->SpoolableResourceManager::IsAScheduledRequest(SpooledPackageType_CharacterSkins, (short)*pEVar18);
            if (((!bCharacterReleased) && (bCharacterReleased = ((SpoolableResourceManager *)(pvVar2))->SpoolableResourceManager::IsEntityLoaded(SpooledPackageType_CharacterSkins, (short)*pEVar18), !bCharacterReleased)) && (bCharacterReleased = iVar12 == 0, iVar12 = iVar12 + -1, bCharacterReleased)) {
              EVar21 = *pEVar18;
              break;
            }
          }
          iVar19 = iVar19 + -1;
          iVar20 = (iVar20 + 1) % iVar17;
          pbVar9 = pbVar22 + iVar20;
        } while (-1 < iVar19);
      }
      if (*pbStack_58 == false) {
        pEVar18 = p_CopsArray + iVar17;
        bCharacterReleased = ((SpoolableResourceManager *)(pvVar2))->SpoolableResourceManager::IsAScheduledRequest(SpooledPackageType_CharacterSkins, (short)*pEVar18);
        if ((!bCharacterReleased) && (bCharacterReleased = ((SpoolableResourceManager *)(pvVar2))->SpoolableResourceManager::IsEntityLoaded(SpooledPackageType_CharacterSkins, (short)*pEVar18), !bCharacterReleased)) {
          EVar21 = *pEVar18;
        }
      }
      if (EVar21 != 0) {
        ((SpoolableResourceManager *)(pvVar2))->SpoolableResourceManager::RequestEntity(SpooledPackageType_CharacterSkins, (SpooledEntryID)EVar21, (MAv2 *)0x0, ESpoolPriority_Preferred);
        this->m_bCopRequested = true;
      }
    }
  }
LAB_00231a64:
  uVar10 = this->m_uiIdleCounter;
LAB_00231a68:
  this->m_uiIdleCounter = uVar10 + 1;
  return;
}

// SetEra helper: look up a generic animation clip by name (Id built on the stack, destroyed after the copy)
static void CCMSetGenericClip(int slot, const char *name) {
	HAnimSystem *animSystem = (HAnimSystem *)_7hamster_g_aSingletons[ESingletonType_HAnimSystem];
	AnimLib__Id id((char *)name);
	HAnimClip clip = animSystem->GetClip(id);
	_25CCharacterCategoryManager_m_a_animGeneric[slot] = clip;
}

// 0x231aa0 CCharacterCategoryManager::NominateReleaseEntryID
uint16_t CCharacterCategoryManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool unused2) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16_t selectedEntryIDToRelease;
	// uint32 uiRelease;
	// float fMinSignificance;
	// unsigned char ucSlot;
	// bool bNominateCops;
	// bool bNominatePeds;
	// struct fuz__fixed_map_d4__assets__character__type__float__16__less_d4__assets__character__type___ri__fuz_container_failure_policy_ cTypeScoreMap;
	// uint32 uiNumPeds;
	// uint32 uiNumPreferredCops;
	// uint32 i;
	// float fScore;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_d4__assets__character__type_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_d4__assets__character__type_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct IPlayer *piPlayer;
	// struct CAutoPtr_ICharacter_int_ player;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_d4__assets__character__type_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	float fMinSignificance = 3.4028235e38f;  // PS2 loads the initial value from .rodata 0x440594 (value not visible: FLT_MAX assumed)
	SCharacterSelectionItem *pendingItem = GetCharacter((ECharacterType)(uint32)pendingLoadEntryID);
	uint8 ucSlot = pendingItem->m_ucSlotHack;
	uint32 selectedEntryIDToRelease = 0xffff;
	if (ucSlot == 0) {
		return (uint16_t)selectedEntryIDToRelease;
	}
	// inlined WhatToNominate
	bool bNominateCops;
	bool bNominatePeds;
	if (!m_bPolicePresence) {
		bNominateCops = true;
		bNominatePeds = true;
	} else if (m_uiNumPreferredLoaded - (m_uiNumCopsLoaded - 1) == 1) {
		bNominateCops = true;
		bNominatePeds = false;
	} else {
		bNominateCops = false;
		bNominatePeds = true;
	}
	fuz__fixed_map_d4__assets__character__type__float__16__less_d4__assets__character__type___ri__fuz_container_failure_policy_ cTypeScoreMap;
	fuz_inline::init(cTypeScoreMap.m_list);
	((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->PedestrianManagerCharacterTypeSignificance(cTypeScoreMap);
	typedef struct fixed_list_node_pair_const_d4__assets__character__type_float__ ScoreNode;
	struct fixed_list_node_pointers *mapEnd = &cTypeScoreMap.m_list.m_end;
	uint32 selected = 0xffffffffu;
	for (uint32 i = 0; i < g_uiNumCharactersDefined; i++) {
		SCharacterSelectionItem &item = g_a_Characters[i];
		uint8 flags = item.m_ucFlags;
		if ((flags & 0x20) == 0) {
			continue;
		}
		if ((flags & 2) != 0 || item.m_ucSlotHack != ucSlot || (flags & 4) != 0) {
			continue;
		}
		ECharacterType key = (ECharacterType)i;
		auto er = cTypeScoreMap.equal_range(key);
		struct fixed_list_node_pointers *node = (struct fixed_list_node_pointers *)er.first.debug.ptr;
		if (er.first.debug.ptr == er.second.debug.ptr) {
			node = mapEnd;
		}
		float fScore = 0.0f;
		if (node != mapEnd) {
			fScore = ((ScoreNode *)node)->value.second;
		}
		if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatActive(eCheat_BodySnatchers)) {
			IPlayer *piPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
			CAutoPtr_IPlayerDriverBehaviour_int_ driver = piPlayer->GetDriverBehaviour();
			CAutoPtr_ICharacter_int_ player = driver.m_pPointer->GetCharacter();
			if (player.m_pPointer->GetCharacterType() == (ECharacterType)i) {
				fScore = fScore + 12800.0f;
			}
		}
		if (fScore < fMinSignificance) {
			if ((item.m_uiCategories & 4) != 0) {
				if (bNominateCops) {
					fMinSignificance = fScore;
					selected = i;
				}
			} else if (bNominatePeds) {
				fMinSignificance = fScore;
				selected = i;
			}
		}
	}
	if (selected != 0xffffffffu) {
		SCharacterSelectionItem &item = g_a_Characters[selected];
		selectedEntryIDToRelease = (uint32)(item.m_eCharacter & 0xffff);
		item.m_ucFlags = (uint8)((item.m_ucFlags | 4) & 0xfe);
		m_bCategoryMapValid = false;
	}
	return (uint16_t)selectedEntryIDToRelease;
}

// 0x231d80 CCharacterCategoryManager::NowUnregisteringData
void CCharacterCategoryManager::NowUnregisteringData(uint16_t entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
	// uint32 i;
	SCharacterSelectionItem *p_characterItem = GetCharacter((ECharacterType)(uint32)entryID);
	p_characterItem->m_ucPriority = 0;
	p_characterItem->m_ucFlags = p_characterItem->m_ucFlags & 0x10;
	m_bCategoryMapValid = false;
	m_uiNumSkinsLoaded = m_uiNumSkinsLoaded - 1;
	if ((p_characterItem->m_uiCategories & 4) != 0) {
		m_uiNumCopsLoaded = m_uiNumCopsLoaded - 1;
		if (GetEra() == ECCMEra_Now) {
			uint32 count = _25CCharacterCategoryManager_m_uiNumNowCops;
			for (uint32 i = 0; i < count; i++) {
				if ((uint32)_25CCharacterCategoryManager_m_a_NowCops[i] == (uint32)entryID) {
					_25CCharacterCategoryManager_m_a_bNowCopsLoaded[i] = false;
				}
			}
		} else if (GetEra() == ECCMEra_Then) {
			uint32 count = _25CCharacterCategoryManager_m_uiNumThenCops;
			for (uint32 i = 0; i < count; i++) {
				if ((uint32)_25CCharacterCategoryManager_m_a_ThenCops[i] == (uint32)entryID) {
					_25CCharacterCategoryManager_m_a_bThenCopsLoaded[i] = false;
				}
			}
		}
	}
	if ((p_characterItem->m_ucFlags & 2) == 0) {
		m_uiNumPreferredLoaded = m_uiNumPreferredLoaded - 1;
	}
}

// 0x231ed0 CCharacterCategoryManager::RegistrationCompleted
void CCharacterCategoryManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
	// uint32 i;
	SCharacterSelectionItem *p_characterItem = GetCharacter((ECharacterType)(uint32)entryID);
	p_characterItem->m_ucFlags = p_characterItem->m_ucFlags | 0x21;
	if (priority == ESpoolPriority_Required) {
		p_characterItem->m_ucFlags = p_characterItem->m_ucFlags | 2;
	} else {
		m_uiNumPreferredLoaded = m_uiNumPreferredLoaded + 1;
	}
	m_bCategoryMapValid = false;
	m_uiNumSkinsLoaded = m_uiNumSkinsLoaded + 1;
	if ((p_characterItem->m_uiCategories & 4) == 0) {
		return;
	}
	m_bCopRequested = false;
	m_uiNumCopsLoaded = m_uiNumCopsLoaded + 1;
	if (GetEra() == ECCMEra_Now) {
		for (uint32 i = 0; i < _25CCharacterCategoryManager_m_uiNumNowCops; i++) {
			if ((uint32)_25CCharacterCategoryManager_m_a_NowCops[i] == (uint32)entryID) {
				_25CCharacterCategoryManager_m_a_bNowCopsLoaded[i] = true;
				return;
			}
		}
	} else if (GetEra() == ECCMEra_Then) {
		for (uint32 i = 0; i < _25CCharacterCategoryManager_m_uiNumThenCops; i++) {
			if ((uint32)_25CCharacterCategoryManager_m_a_ThenCops[i] == (uint32)entryID) {
				_25CCharacterCategoryManager_m_a_bThenCopsLoaded[i] = true;
				return;
			}
		}
	}
}

// 0x232068 CCharacterCategoryManager::SetEra
void CCharacterCategoryManager::SetEra(ECCMEra eEra) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	m_eCCMEra = eEra;
	if (eEra == ECCMEra_Then) {
		CCMSetGenericClip(1, "ThenGenericCharacterWalk");
		CCMSetGenericClip(2, "ThenGenericCharacterDash");
		CCMSetGenericClip(0, "ThenGenericCharacterBreathing");
		CCMSetGenericClip(3, "ThenGenericVehicleFrontRightStandardPose");
		CCMSetGenericClip(4, "ThenSportsBikeSteerSlow");
		CCMSetGenericClip(5, "ThenMotocrossSteerSlow");
		CCMSetGenericClip(6, "ThenChopperSteerSlow");
	} else if (eEra == ECCMEra_Now) {
		CCMSetGenericClip(1, "NowGenericCharacterWalk");
		CCMSetGenericClip(2, "NowGenericCharacterDash");
		CCMSetGenericClip(0, "NowGenericCharacterBreathing");
		CCMSetGenericClip(3, "NowGenericVehicleFrontRightStandardPose");
		CCMSetGenericClip(4, "NowSportsBikeSteerSlow");
		CCMSetGenericClip(5, "NowMotocrossSteerSlow");
		CCMSetGenericClip(6, "NowChopperSteerSlow");
	}
	for (int i = 0; i < 7; i++) {
		HAnimClip &clip = _25CCharacterCategoryManager_m_a_animGeneric[i];
		_25CCharacterCategoryManager_m_a_fAnimDuration[i] = clip.GetDuration();
		MAv4 translation = clip.GetRootTranslation();
		float *v = AP_F4(translation.m_Vector);
		float sum = v[0] * v[0] + v[1] * v[1];
		sum = sum + v[2] * v[2];
		sum = sum + v[3] * v[3];
		float length = sqrtf(sum);
		float duration = clip.GetDuration();
		// PS2 FPU: division by zero clamps to FLT_MAX
		_25CCharacterCategoryManager_m_a_fAnimSpeed[i] = duration == 0.0f ? 3.4028235e38f : length / duration;
	}
}

// 0x232538 CCharacterCategoryManager::GetClosestLoadedCharacter
uint32 CCharacterCategoryManager::GetClosestLoadedCharacter(ECharacterType eCharacterType, uint32 uiCharacterSubstance, ECharacterType &eClosestTypeRef, uint32 &uiClosestSubstanceRef) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_item;
	// uint32 uiSex;
	// CCMColours colTop;
	// CCMColours colBot;
	// uint32 uiMinDistance;
	// uint32 uiBestCharacter;
	// uint32 uiBestMunge;
	// ECharacterType eCharacter;
	// uint32 i;
	// uint32 uiDistance;
	// CCMColours iTop1;
	// CCMColours iBot1;
	// uint32 iBotDistance;
	// uint32 iTopDistance;
	SCharacterSelectionItem &requested = g_a_Characters[eCharacterType];
	uint32 uiSex = requested.m_uiCategories & 3;
	uint32 numMunges = requested.m_ucNumMunges;
	// PS2 divu: division by zero gives quotient 0xffffffff, no trap
	uint32 quotient = numMunges == 0 ? 0xffffffffu : uiCharacterSubstance / numMunges;
	uint32 colTop;
	uint32 colBot;
	if (uiCharacterSubstance == quotient * numMunges) {
		colTop = requested.m_ucTopColour1;
		colBot = requested.m_ucBotColour1;
	} else {
		colTop = requested.m_ucTopColour2;
		colBot = requested.m_ucBotColour2;
	}
	uint32 uiMinDistance = 0xffff;
	uint32 uiBestCharacter = 0xffff;
	uint32 uiBestMunge = 0;
	const uint8 *distances = &g_aa_ucColorDistances[0][0];
	for (uint32 i = 0; i < g_uiNumCharactersDefined; i++) {
		SCharacterSelectionItem &item = g_a_Characters[i];
		if ((item.m_ucFlags & 0x20) == 0 || (item.m_ucFlags & 1) == 0 || (item.m_uiCategories & 0x800) == 0) {
			continue;
		}
		if (i == (uint32)eCharacterType || uiSex != (item.m_uiCategories & 3)) {
			continue;
		}
		for (int munge = 0; munge < 2; munge++) {
			uint32 iTop1 = munge == 0 ? item.m_ucTopColour1 : item.m_ucTopColour2;
			uint32 iBot1 = munge == 0 ? item.m_ucBotColour1 : item.m_ucBotColour2;
			uint32 iTopIndex = iTop1 >= colTop ? iTop1 + colTop * 16 : colTop + iTop1 * 16;
			uint32 iBotIndex = iBot1 >= colBot ? iBot1 + colBot * 16 : colBot + iBot1 * 16;
			uint32 iTopDistance = distances[iTopIndex];
			uint32 iBotDistance = distances[iBotIndex];
			uint32 uiDistance = iTopDistance * iTopDistance + iBotDistance * iBotDistance;
			if (uiDistance < uiMinDistance) {
				uiMinDistance = uiDistance;
				uiBestMunge = (uint32)munge;
				uiBestCharacter = i;
			}
		}
	}
	if (uiMinDistance < 0xffff) {
		eClosestTypeRef = (ECharacterType)uiBestCharacter;
		uiClosestSubstanceRef = uiBestMunge;
	}
	return uiMinDistance;
}

// 0x232748 CCharacterCategoryManager::DefaultPed
ECharacterType CCharacterCategoryManager::DefaultPed() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	ECharacterType current = m_eDefaultPed;
	if (current != 0 && (g_a_Characters[current].m_ucFlags & 0x21) == 0x21) {
		return current;
	}
	m_eDefaultPed = (ECharacterType)0;
	uint32 count = g_uiNumCharactersDefined;
	for (uint32 i = 0; i < count; i++) {
		SCharacterSelectionItem &item = g_a_Characters[i];
		if ((item.m_ucFlags & 0x20) != 0 && (item.m_ucFlags & 1) != 0 && (item.m_uiCategories & 0x800) != 0) {
			m_eDefaultPed = (ECharacterType)i;
			if ((item.m_uiCategories & 1) != 0) {
				return (ECharacterType)i;
			}
		}
	}
	if (m_eDefaultPed == 0) {
		return m_eCharacterPlayer;
	}
	return m_eDefaultPed;
}

// 0x232988 CCharacterCategoryManager::CharacterPackageReady
void CCharacterCategoryManager::CharacterPackageReady() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  void *this_00;
  bool isEntityPresent;
  SCharacterSelectionItem *pSVar2;
  uint i;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
                    /* end of inlined section */
  i = 0;
  if (g_uiNumCharactersDefined != 0) {
    pSVar2 = g_a_Characters;
    do {
      isEntityPresent = ((SpoolableResourceManager *)(this_00))->IsEntityPresent(SpooledPackageType_CharacterSkins, (short)pSVar2->m_eCharacter);
      if (isEntityPresent) {
        pSVar2->m_ucFlags = pSVar2->m_ucFlags | 0x10;
      }
      i = i + 1;
      pSVar2 = pSVar2 + 1;
    } while (i < g_uiNumCharactersDefined);
  }
  return;
}

// 0x232a20 CCharacterCategoryManager::GetCharacterAnimationType
eCharAnimType CCharacterCategoryManager::GetCharacterAnimationType(ECharacterType eCharacter) {
  SCharacterSelectionItem *character;
  
  character = this->GetCharacter(eCharacter);
  return character->m_eCharAnimType;
}

// 0x232a40 CCharacterCategoryManager::GetSkinGenericAnimationType
eCharAnimType CCharacterCategoryManager::GetSkinGenericAnimationType(ECharacterType eCharacter) {
  SCharacterSelectionItem *character;
  
  character = this->GetCharacter(eCharacter);
  return character->m_eSkinGenericAnimType;
}

// 0x232a60 CCharacterCategoryManager::GetCharacterIdleFlags
uint16 CCharacterCategoryManager::GetCharacterIdleFlags(ECharacterType eCharacter) {
  SCharacterSelectionItem *character;
  
  character = this->GetCharacter(eCharacter);
  return character->m_idleAnimFlags;
}

// 0x232a80 CCharacterCategoryManager::IsCharacterValidForCreation
bool CCharacterCategoryManager::IsCharacterValidForCreation(ECharacterType eCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
	SCharacterSelectionItem *p_characterItem = GetCharacter(eCharacter);
	if ((p_characterItem->m_ucFlags & 0x20) == 0) {
		return false;
	}
	// the 32-bit word at +0x18 is {m_idleAnimFlags, m_ucFlags, m_ucPriority}: mask 0x30000 = m_ucFlags bits 0 and 1
	return (p_characterItem->m_ucFlags & 3) != 0;
}

// 0x232ac8 CCharacterCategoryManager::IsCharacterLoaded
bool CCharacterCategoryManager::IsCharacterLoaded(ECharacterType eCharacter) {
  SCharacterSelectionItem *character;
  
  character = this->GetCharacter(eCharacter);
  return (character->m_ucFlags & 0x20) != 0;
}

// 0x232af0 CCharacterCategoryManager::GetCharacterFromCategories
ECharacterType CCharacterCategoryManager::GetCharacterFromCategories(uint32 uiSeed, uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowNullReturn, bool bIgnoreProbabilities) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiProbabilityTotal;
  uint32 uiProbabilityTotal;
  ECharacterType EVar1;
  
  if (this->m_bCategoryMapValid == false) {
    this->BuildCharacterCategoryMap();
  }
  uiProbabilityTotal =
       this->BuildSelectionMap(uiIncludeCategories, uiExcludeCategories, bAllowNullReturn, bIgnoreProbabilities);
  if ((uiProbabilityTotal == 0) && (bAllowNullReturn)) {
    EVar1 = this->DefaultPed();
  }
  else {
    EVar1 = this->GetCharacterFromSelection(uiSeed, uiProbabilityTotal);
  }
  return EVar1;
}

// 0x232ba0 CCharacterCategoryManager::InstanceCreated
void CCharacterCategoryManager::InstanceCreated(ECharacterType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
  SCharacterSelectionItem *p_characterItem;
  
  p_characterItem = this->GetCharacter(eType);
  p_characterItem->m_uiReferenceCount = p_characterItem->m_uiReferenceCount + '\x01';
  this->m_uiNumInstancesActive = this->m_uiNumInstancesActive + 1;
  return;
}

// 0x232be0 CCharacterCategoryManager::InstanceDestroyed
void CCharacterCategoryManager::InstanceDestroyed(ECharacterType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
  SCharacterSelectionItem *p_characterItem;
  
  p_characterItem = this->GetCharacter(eType);
  p_characterItem->m_uiReferenceCount = p_characterItem->m_uiReferenceCount + 0xff;
  this->m_uiNumInstancesActive = this->m_uiNumInstancesActive - 1;
  return;
}

// 0x232c20 CCharacterCategoryManager::ApplyPriorityList
void CCharacterCategoryManager::ApplyPriorityList(uint16 *p_usEntryIDList, uint8 *p_ucPriorityList, uint32 uiNumEntries) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// uint32 j;
  byte ucFlags;
  uint16 *puVar2;
  uint8 *puVar3;
  uint32 uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar5 = 0;
  if (g_uiNumCharactersDefined != 0) {
    do {
      uVar4 = 0;
      uVar6 = uVar5 + 1;
      if (uiNumEntries != 0) {
        puVar3 = p_ucPriorityList;
        puVar2 = p_usEntryIDList;
        do {
          if (*puVar2 == (short)g_a_Characters[uVar5].m_eCharacter) {
            this->GetEra();
            g_a_Characters[uVar5].m_ucPriority = *puVar3;
            break;
          }
          uVar4 = uVar4 + 1;
          puVar3 = puVar3 + 1;
          puVar2 = puVar2 + 1;
        } while (uVar4 < uiNumEntries);
      }
      if (uVar4 == uiNumEntries) {
        ucFlags = g_a_Characters[uVar5].m_ucFlags;
        if ((ucFlags & 0x20) == 0) {
          g_a_Characters[uVar5].m_ucPriority = '\0';
          g_a_Characters[uVar5].m_ucFlags = ucFlags & 0xfe;
        }
      }
      uVar5 = uVar6;
    } while (uVar6 < g_uiNumCharactersDefined);
  }
  this->m_bCategoryMapValid = false;
  return;
}

// 0x232d48 CCharacterCategoryManager::SetPlayerAvatar
void CCharacterCategoryManager::SetPlayerAvatar(ECharacterType ePlayer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
  SCharacterSelectionItem *p_characterItem;
  
  this->m_bAvatarSet = true;
  this->m_eCharacterPlayer = ePlayer;
  p_characterItem = this->GetCharacter(ePlayer);
  p_characterItem->m_ucFlags = p_characterItem->m_ucFlags | 2;
  return;
}

// 0x232d80 CCharacterCategoryManager::GetPlayerAvatar
ECharacterType CCharacterCategoryManager::GetPlayerAvatar() {
  return this->m_eCharacterPlayer;
}

// 0x232d88 CCharacterCategoryManager::WhatToNominate
void CCharacterCategoryManager::WhatToNominate(bool &bNominateCopsRef, bool &bNominatePedsRef) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumPreferredCops;
	// uint32 uiNumPeds;
  if (this->m_bPolicePresence == false) {
    bNominatePedsRef = true;
    bNominateCopsRef = true;
    return;
  }
  if (this->m_uiNumPreferredLoaded - (this->m_uiNumCopsLoaded - 1) == 1) {
    bNominateCopsRef = true;
    bNominatePedsRef = false;
    return;
  }
  bNominateCopsRef = false;
  bNominatePedsRef = true;
  return;
}

// 0x232dd8 CCharacterCategoryManager::NowUnregisteringData
void CCharacterCategoryManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
                    /* end of inlined section */
  (this)->NowUnregisteringData(nominatedEntryID);
  return;
}

// 0x232e08 CCharacterCategoryManager::CancelNominatedRelease
void CCharacterCategoryManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
	SCharacterSelectionItem *p_characterItem = GetCharacter((ECharacterType)(uint32)nominatedEntryID);
	if (p_characterItem != nullptr) {
		p_characterItem->m_ucFlags = (p_characterItem->m_ucFlags & 0xfb) | 1;
		m_bCategoryMapValid = false;
	}
}

// 0x232e50 CCharacterCategoryManager::SetEntityPriority
void CCharacterCategoryManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_characterItem;
	SCharacterSelectionItem *p_characterItem = GetCharacter((ECharacterType)(uint32)entryID);
	if (priority == ESpoolPriority_Required) {
		if ((p_characterItem->m_ucFlags & 2) == 0) {
			m_uiNumPreferredLoaded = m_uiNumPreferredLoaded - 1;
		}
		p_characterItem->m_ucFlags = p_characterItem->m_ucFlags | 2;
	} else {
		if ((p_characterItem->m_ucFlags & 2) != 0) {
			m_uiNumPreferredLoaded = m_uiNumPreferredLoaded + 1;
		}
		p_characterItem->m_ucFlags = p_characterItem->m_ucFlags & 0xfd;
	}
}

// 0x232ee0 CCharacterCategoryManager::ResetPreferredCycle
void CCharacterCategoryManager::ResetPreferredCycle() {
  this->m_bPreferredRequested = false;
  return;
}

// 0x232ee8 CCharacterCategoryManager::GetEra
ECCMEra CCharacterCategoryManager::GetEra() {
  return this->m_eCCMEra;
}

// 0x232ef0 CCharacterCategoryManager::GetCharacter
struct SCharacterSelectionItem *CCharacterCategoryManager::GetCharacter(ECharacterType eCharacter) {
  return g_a_Characters + eCharacter;
}

// 0x232f08 CCharacterCategoryManager::GetCharacterCategoryFlags
uint32 CCharacterCategoryManager::GetCharacterCategoryFlags(ECharacterType eCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterSelectionItem *p_item;
  if (eCharacter * 0x20 == -0x408d98) {
    return 0;
  }
  return g_a_Characters[eCharacter].m_uiCategories;
}

// 0x232f38 CCharacterCategoryManager::GetScale
float CCharacterCategoryManager::GetScale(ECharacterType eCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// float fMin;
	// float fMax;
	// float fScale;
  byte ucMaxScale;
  MAreal maRand2;
  float fVar3;
  
  ucMaxScale = g_a_Characters[eCharacter].m_ucMaxScale;
  fVar3 = (float)g_a_Characters[eCharacter].m_ucMinScale;
  maRand2 = maRand();
  return (fVar3 + ((float)ucMaxScale - fVar3) * maRand2) * 0.01f;
}

