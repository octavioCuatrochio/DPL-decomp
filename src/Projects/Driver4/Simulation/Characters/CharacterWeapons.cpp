// STATUS: PORTED untested: 0x23a248(PS2 crashes on random input, reviewed vs asm) 0x23a4e0(PS2 hang) ; 0x239ea8 only 1 trial
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Characters/CharacterWeapons.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CharacterWeapons.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x239d00 CCharacterWeapons::CCharacterWeapons
CCharacterWeapons::CCharacterWeapons() {
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = &(this->m_weapons_list).m_end;
  (this->m_weapons_list).m_allocator.m_num_freed = 0;
  (this->m_weapons_list).m_end.prev = pfVar1;
  (this->m_weapons_list).m_allocator.m_size = 0;
  (this->m_weapons_list).m_allocator.m_next_free = (fixed_list_node_pointers *)this;
  (this->m_weapons_list).m_end.next = pfVar1;
  (this->m_piCurrentWeapon).m_pPointer = nullptr;
  (this->m_piReadyToSelectWeapon).m_pPointer = nullptr;
  this->m_SelectionRestrictions = 6;
}

// 0x239d30 CCharacterWeapons::~CCharacterWeapons
CCharacterWeapons::~CCharacterWeapons() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ weapon_it;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  void_hamster__SHamsterDelete d;
  
  pfVar1 = (this->m_weapons_list).m_end.next;
  (this->m_piCurrentWeapon).m_pPointer = nullptr;
  (this->m_piReadyToSelectWeapon).m_pPointer = nullptr;
  for (; pfVar1 != &(this->m_weapons_list).m_end; pfVar1 = pfVar1->next) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((IWeapon *)pfVar1[1].prev);
  }
  pfVar1 = (this->m_weapons_list).m_end.next;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  pfVar2 = &(this->m_weapons_list).m_end;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }
                    /* end of inlined section */
  return;
}

// 0x239de0 CCharacterWeapons::ClearAllWeapons
void CCharacterWeapons::ClearAllWeapons() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ weapon_it;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct void_hamster__SHamsterDelete d;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *prev2;
  size_t sVar3;
  int iVar4;
  void_hamster__SHamsterDelete d;
  
  pfVar1 = (this->m_weapons_list).m_end.next;
  (this->m_piCurrentWeapon).m_pPointer = nullptr;
  (this->m_piReadyToSelectWeapon).m_pPointer = nullptr;
  for (; pfVar1 != &(this->m_weapons_list).m_end; pfVar1 = pfVar1->next) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((IWeapon *)pfVar1[1].prev);
  }
  iVar4 = (this->m_weapons_list).m_allocator.m_size - 1;
  if (iVar4 != -1) {
    do {
      pfVar1 = (this->m_weapons_list).m_end.prev;
      iVar4 = iVar4 + -1;
      prev2 = pfVar1->prev;
      pfVar1->prev = (this->m_weapons_list).m_allocator.m_next_free;
      (this->m_weapons_list).m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_weapons_list).m_allocator.m_size;
      (this->m_weapons_list).m_allocator.m_num_freed =
           (this->m_weapons_list).m_allocator.m_num_freed + 1;
      (this->m_weapons_list).m_allocator.m_size = sVar3 - 1;
      prev2->next = &(this->m_weapons_list).m_end;
      (this->m_weapons_list).m_end.prev = prev2;
    } while (iVar4 != -1);
  }
  return;
}

typedef fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ TObjectIterator_Weapon;

// 0x239ea8 CCharacterWeapons::AddWeapon
bool CCharacterWeapons::AddWeapon(EWeapons eWeapon, uint32 numClips, bool infiniteAmmo) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IWeapon *pWeapon;
	// bool bHaveWeapon;
	// struct CAutoPtr_IWeapon_int_ piWeapon;
	// struct fixed_list_node_pointers *at_prev;
	// struct fixed_node_hamster__CAutoPtr_IWeapon_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_hamster__CAutoPtr_IWeapon_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	using List = decltype(m_weapons_list);
	using Node = fuz_inline::node_t<List>;
	bool bHaveWeapon = false;
	IWeapon *pWeapon = HaveWeapon(eWeapon);
	IWeapon *pCurrent;
	if (pWeapon == nullptr) {
		CAutoPtr_IWeapon_int_ piWeapon = ((IWeaponsStore *)_7hamster_g_aSingletons[0x6a])->GetWeapon(eWeapon);
		piWeapon.m_pPointer->AddClip(numClips);
		piWeapon.m_pPointer->SetInfiniteAmmo(infiniteAmmo);
		if (m_weapons_list.m_allocator.m_size == 0) {
			m_piReadyToSelectWeapon.m_pPointer = piWeapon.m_pPointer;
		}
		TObjectIterator_Weapon first;
		first.debug.ptr = m_weapons_list.m_end.next;
		TObjectIterator_Weapon last;
		last.debug.ptr = &m_weapons_list.m_end;
		SWeaponPriority comp;
		TObjectIterator_Weapon pos = __upper_bound_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon__int___12__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____hamster__CAutoPtr_IWeapon__int___SWeaponPriority__int_(first, last, piWeapon, comp, nullptr);
		// fixed_list::insert(pos, piWeapon) inlined: take a node from the allocator, link it before pos
		fixed_list_node_pointers *nodeLinks = m_weapons_list.m_allocator.m_next_free;
		Node *node = fuz_inline::node_of<Node>(nodeLinks);
		if (m_weapons_list.m_allocator.m_num_freed == 0) {
			node->value.m_pPointer = piWeapon.m_pPointer;
			m_weapons_list.m_allocator.m_next_free = fuz_inline::links(node + 1);
		} else {
			node->value.m_pPointer = piWeapon.m_pPointer;
			m_weapons_list.m_allocator.m_next_free = nodeLinks->prev;
			m_weapons_list.m_allocator.m_num_freed = m_weapons_list.m_allocator.m_num_freed - 1;
		}
		m_weapons_list.m_allocator.m_size = m_weapons_list.m_allocator.m_size + 1;
		fixed_list_node_pointers *prev = pos.debug.ptr->prev;
		nodeLinks->next = pos.debug.ptr;
		nodeLinks->prev = prev;
		pos.debug.ptr->prev = nodeLinks;
		prev->next = nodeLinks;
		pCurrent = m_piCurrentWeapon.m_pPointer;
	} else {
		bHaveWeapon = true;
		pWeapon->AddClip(numClips);
		pCurrent = m_piCurrentWeapon.m_pPointer;
	}
	if (pCurrent == nullptr) {
		SelectWeapon();
	}
	return bHaveWeapon;
}

typedef reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ RIter;

// 0x23a038 CCharacterWeapons::ToggleWeapon
EWeapons CCharacterWeapons::ToggleWeapon(bool reverse) {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons eW;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ wl_it;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ wl_it;
	// struct reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ wl_itStart;
	// struct reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ __first;
	// struct reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ __last;
	// struct reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ tmp;
	using List = decltype(m_weapons_list);
	using Node = fuz_inline::node_t<List>;
	fixed_list_node_pointers *const end = &m_weapons_list.m_end;
	IWeapon *ready;
	if (reverse) {
		if (m_weapons_list.m_allocator.m_size == 0) {
			ready = m_piReadyToSelectWeapon.m_pPointer;
		} else {
			if (m_piReadyToSelectWeapon.m_pPointer == nullptr) {
				m_piReadyToSelectWeapon.m_pPointer = fuz_inline::value<Node>(m_weapons_list.m_end.next).m_pPointer;
			} else {
				RIter first;
				first.m_iterator.debug.ptr = end;
				RIter last;
				last.m_iterator.debug.ptr = m_weapons_list.m_end.next;
				input_iterator_tag tag = input_iterator_tag();
				RIter found = find_boost__reverse_iterator_fuz__fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon__int___12__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_______hamster__CAutoPtr_IWeapon__int___(first, last, m_piReadyToSelectWeapon, tag);
				fixed_list_node_pointers *start = found.m_iterator.debug.ptr;
				fixed_list_node_pointers *cur = start;
				bool bContinue;
				do {
					cur = cur->prev;
					if (cur == m_weapons_list.m_end.next) {
						cur = end;
					}
					CAutoPtr_const_IWeapon_int_ piWeapon;
					piWeapon.m_pPointer = fuz_inline::value<Node>(cur->prev).m_pPointer;
					m_piReadyToSelectWeapon.m_pPointer = fuz_inline::value<Node>(cur->prev).m_pPointer;
					bool bAvail = GunAvailable(piWeapon);
					bContinue = false;
					if (!bAvail) {
						bContinue = cur != start;
					}
				} while (bContinue);
			}
			ready = m_piReadyToSelectWeapon.m_pPointer;
		}
	} else {
		ready = m_piReadyToSelectWeapon.m_pPointer;
		if (m_weapons_list.m_allocator.m_size != 0) {
			if (ready != nullptr) {
				fixed_list_node_pointers *found = m_weapons_list.m_end.next;
				while (found != end && fuz_inline::value<Node>(found).m_pPointer != ready) {
					found = found->next;
				}
				fixed_list_node_pointers *it = found->next;
				while (true) {
					if (it == end) {
						it = m_weapons_list.m_end.next;
					}
					CAutoPtr_const_IWeapon_int_ piWeapon;
					piWeapon.m_pPointer = fuz_inline::value<Node>(it).m_pPointer;
					m_piReadyToSelectWeapon.m_pPointer = fuz_inline::value<Node>(it).m_pPointer;
					bool bAvail = GunAvailable(piWeapon);
					if (bAvail || it == found) break;
					it = it->next;
				}
				ready = m_piReadyToSelectWeapon.m_pPointer;
			} else {
				m_piReadyToSelectWeapon.m_pPointer = fuz_inline::value<Node>(m_weapons_list.m_end.next).m_pPointer;
				ready = m_piReadyToSelectWeapon.m_pPointer;
			}
		}
	}
	EWeapons result = eWeapon_Invalid;
	if (ready != nullptr) {
		result = ready->GetWeaponType();
	}
	return result;
}

// 0x23a248 CCharacterWeapons::CheckWeaponPriority
bool CCharacterWeapons::CheckWeaponPriority(EWeapons eWeapon) {
  using List = decltype(m_weapons_list);
  using Node = fuz_inline::node_t<List>;
  bool better = false;
  IWeapon *pHave = HaveWeapon(eWeapon);
  uint8 havePriority = pHave->GetWeaponData()->m_priority;
  fixed_list_node_pointers *last = m_weapons_list.m_end.prev;
  // PS2: an empty list reads the word right after m_end, which is m_piCurrentWeapon
  IWeapon *pLast = (last == &m_weapons_list.m_end) ? m_piCurrentWeapon.m_pPointer : fuz_inline::value<Node>(last).m_pPointer;
  if (pLast == nullptr) return better;
  if (pHave == nullptr) return better;
  uint8 lastPriority = pLast->GetWeaponData()->m_priority;
  better = !(havePriority < lastPriority);
  return better;
}

// 0x23a2e0 CCharacterWeapons::SetBestWeapon
bool CCharacterWeapons::SetBestWeapon(bool allowAllWeapons) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IWeapon_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ weapons_it;
  CAutoPtr_const_IWeapon_int_ piWeapon;
  bool bVar1;
  bool gunAvailable;
  EWeapons EVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = &(this->m_weapons_list).m_end;
  if (pfVar4 == (this->m_weapons_list).m_end.next) {
    return false;
  }
  pfVar4 = pfVar4->prev;
  do {
    piWeapon.m_pPointer = (IWeapon *)pfVar4[1].prev;
    gunAvailable = this->GunAvailable(piWeapon);
    bVar1 = false;
    if (gunAvailable) {
      if (allowAllWeapons) {
LAB_0023a384:
        bVar1 = true;
      }
      else {
        EVar3 = ((piWeapon.m_pPointer))->GetWeaponType();
        bVar1 = false;
        if (EVar3 != eWeapon70_GrenadeLauncher) {
          EVar3 = ((piWeapon.m_pPointer))->GetWeaponType();
          bVar1 = false;
          if (EVar3 != eWeapon00_HK69) goto LAB_0023a384;
        }
      }
    }
    if (bVar1) {
      (this->m_piReadyToSelectWeapon).m_pPointer = piWeapon.m_pPointer;
      return true;
    }
    if (pfVar4 == (this->m_weapons_list).m_end.next) {
      return false;
    }
    pfVar4 = pfVar4->prev;
  } while( true );
}

// 0x23a3d0 CCharacterWeapons::HaveWeapon
struct IWeapon *CCharacterWeapons::HaveWeapon(EWeapons eWeapon) {
  using List = decltype(m_weapons_list);
  using Node = fuz_inline::node_t<List>;
  bool bFound = false;
  IWeapon *pWeapon = nullptr;
  fixed_list_node_pointers *it = m_weapons_list.m_end.next;
  while (it != &m_weapons_list.m_end) {
    if (fuz_inline::value<Node>(it).m_pPointer->GetWeaponType() == eWeapon) {
      pWeapon = fuz_inline::value<Node>(it).m_pPointer;
      bFound = true;
    }
    it = it->next;
    if (bFound) break;
  }
  return pWeapon;
}

// 0x23a468 CCharacterWeapons::FindSpecificWeapon
struct CAutoPtr_IWeapon_int_ CCharacterWeapons::FindSpecificWeapon(EWeapons eWeaponType) {
  using List = decltype(m_weapons_list);
  using Node = fuz_inline::node_t<List>;
  fixed_list_node_pointers *it = m_weapons_list.m_end.next;
  while (it != &m_weapons_list.m_end) {
    if (fuz_inline::value<Node>(it).m_pPointer->GetWeaponType() == eWeaponType) {
      return CAutoPtr_IWeapon_int_{fuz_inline::value<Node>(it).m_pPointer};
    }
    it = it->next;
  }
  return CAutoPtr_IWeapon_int_{nullptr};
}

// 0x23a4e0 CCharacterWeapons::AddWeaponAmmo
void CCharacterWeapons::AddWeaponAmmo(EWeapons eWeaponType, uint32 numAmmo, bool unused2) {
  using List = decltype(m_weapons_list);
  using Node = fuz_inline::node_t<List>;
  AddWeapon(eWeaponType, 0, false);
  fixed_list_node_pointers *it = m_weapons_list.m_end.next;
  while (it != &m_weapons_list.m_end) {
    IWeapon *pWeapon = fuz_inline::value<Node>(it).m_pPointer;
    if (pWeapon->GetWeaponType() == eWeaponType) pWeapon->AddAmmo(numAmmo);  // asm: the uint argument (a2)
    it = it->next;
  }
}

// 0x23a588 CCharacterWeapons::SelectWeapon
bool CCharacterWeapons::SelectWeapon() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bChanged;
  CAutoPtr_const_IWeapon_int_ piWeapon;
  uint SelectionRestrictions;
  IWeapon *pIVar2;
  bool bChanged;
  
                    /* end of inlined section */
  piWeapon.m_pPointer = (this->m_piReadyToSelectWeapon).m_pPointer;
  bChanged = false;
  if ((this->m_piCurrentWeapon).m_pPointer != piWeapon.m_pPointer) {
    bChanged = this->GunAvailable(piWeapon);
    if (!bChanged) {
      return false;
    }
    SelectionRestrictions = this->m_SelectionRestrictions;
    pIVar2 = (this->m_piReadyToSelectWeapon).m_pPointer;
    (this->m_piCurrentWeapon).m_pPointer = pIVar2;
    if ((SelectionRestrictions & 8) != 0) {
      (pIVar2)->Reload();
    }
    bChanged = true;
  }
  return bChanged;
}

// 0x23a608 CCharacterWeapons::GetWeaponType
EWeapons CCharacterWeapons::GetWeaponType() {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons eW;
  IWeapon *pIVar1;
  EWeapons EVar2;
  
  pIVar1 = (this->m_piCurrentWeapon).m_pPointer;
  EVar2 = eWeapon_Invalid;
  if (pIVar1 != nullptr) {
    EVar2 = (pIVar1)->GetWeaponType();
  }
  return EVar2;
}

// 0x23a640 CCharacterWeapons::GetNextWeaponType
EWeapons CCharacterWeapons::GetNextWeaponType() {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons eW;
  IWeapon *pIVar1;
  EWeapons EVar2;
  
  pIVar1 = (this->m_piReadyToSelectWeapon).m_pPointer;
  EVar2 = eWeapon_Invalid;
  if (pIVar1 != nullptr) {
    EVar2 = (pIVar1)->GetWeaponType();
  }
  return EVar2;
}

// 0x23a678 CCharacterWeapons::GetWeapon
struct CAutoPtr_IWeapon_int_ CCharacterWeapons::GetWeapon() {
  return CAutoPtr_IWeapon_int_{(decltype(CAutoPtr_IWeapon_int_::m_pPointer))((this->m_piCurrentWeapon).m_pPointer)};
}

// 0x23a680 CCharacterWeapons::GunAvailable
bool CCharacterWeapons::GunAvailable(struct CAutoPtr_const_IWeapon_int_ piWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bAvailable;
	// bool bRightGunType;
  bool bVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = this->m_SelectionRestrictions;
  uVar3 = uVar2 & 1;
  if ((uVar2 & 2) != 0) {
    bVar1 = ((piWeapon.m_pPointer))->CanShoot();
    uVar3 = (uint)bVar1;
    uVar2 = this->m_SelectionRestrictions;
  }
  if (((uVar2 & 4) != 0) && (uVar3 == 0)) {
    bVar1 = ((piWeapon.m_pPointer))->CanReload();
    uVar3 = (uint)bVar1;
  }
  return uVar3 != 0;
}

