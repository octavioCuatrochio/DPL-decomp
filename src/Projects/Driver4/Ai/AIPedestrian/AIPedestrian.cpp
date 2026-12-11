// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/Ai/AIPedestrian/AIPedestrian.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIPedestrian/AIPedestrian.cpp
#include "dpl.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>
#include <string.h>

// ---- small helpers (PC glue) -------------------------------------------------------------

static inline void v4_load(float out[4], const MAv4 &v) { memcpy(out, &v.m_Vector, 16); }
static inline MAv4 v4_make(const float in[4]) { MAv4 v; memcpy(&v.m_Vector, in, 16); return v; }
static inline float f_bits(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }

// vmul.xyzw + vaddy.x + vaddz.x + vaddw.x: ((x + y) + z) + w of the lane products
static inline float dot4(const float a[4], const float b[4]) {
	float p0 = a[0] * b[0];
	float p1 = a[1] * b[1];
	float p2 = a[2] * b[2];
	float p3 = a[3] * b[3];
	float s = p0 + p1;
	s = s + p2;
	s = s + p3;
	return s;
}
static inline void sub4(float out[4], const float a[4], const float b[4]) {
	for (int i = 0; i < 4; i++) out[i] = a[i] - b[i];
}

static inline AIPedestrianManager *PedMgr() {
	return (AIPedestrianManager *)_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager];
}

static inline float GameFrameSeconds() {
	// (float)m_nGameFrame * (1/120)  (0x3c088889)
	return (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * f_bits(0x3c088889u);
}

typedef fuz__fixed_list_PedestrianAction__8__ri__fuz_container_failure_policy_ PedActionList;

// fuz::fixed_list::pop_front (inlined on the PS2)
static inline void ActionList_PopFront(PedActionList &l) {
	fixed_list_node_pointers *n = l.m_end.next;
	fixed_list_node_pointers *nf = l.m_allocator.m_next_free;
	fixed_list_node_pointers *nn = n->next;
	n->prev = nf;
	l.m_allocator.m_next_free = n;
	l.m_allocator.m_num_freed = l.m_allocator.m_num_freed + 1;
	l.m_allocator.m_size = l.m_allocator.m_size - 1;
	nn->prev = &l.m_end;
	l.m_end.next = nn;
}

// fuz::fixed_list::pop_back (inlined on the PS2)
static inline void ActionList_PopBack(PedActionList &l) {
	fixed_list_node_pointers *b = l.m_end.prev;
	fixed_list_node_pointers *bp = b->prev;
	b->prev = l.m_allocator.m_next_free;
	l.m_allocator.m_next_free = b;
	l.m_allocator.m_num_freed = l.m_allocator.m_num_freed + 1;
	l.m_allocator.m_size = l.m_allocator.m_size - 1;
	bp->next = &l.m_end;
	l.m_end.prev = bp;
}

static inline fixed_list_node_PedestrianAction_ *ActionNode(fixed_list_node_pointers *p) {
	return reinterpret_cast<fixed_list_node_PedestrianAction_ *>(p);
}

// PedestrianAction ctor (a real call on the PS2) into the one stack temporary, then push_front.
static inline void PushFrontAction(PedestrianClass *self, PedestrianAction &tmp, int eAction, float rTime, int ePersist, int uiCount) {
	new (&tmp) PedestrianAction((ePedestrianAction)eAction, rTime, (BehaviourPersistence)ePersist, (uint8)uiCount);
	self->m_sPedestrianAction.push_front(tmp);
}

// Builds the "walk straight from vStart to vEnd, then follow the pavement" route used by several
// actions: StraightSection + Segment wrapper (pushed first), then the given road wrapper.
static inline CAutoPtr_GenericPavementWrapper_int_ MakeStraightSegmentWrapper(struct MAv4 vStart, struct MAv4 vEnd) {
	StraightSection *seg = (StraightSection *)hamster__CreateObject(EFactoryType_StraightSegment);
	hamster__GetFactoryName(EFactoryType_StraightSegment);
	seg->initialise(vStart, vEnd);
	GenericPavementWrapper *w = (GenericPavementWrapper *)hamster__CreateObject(EFactoryType_GenericPavement);
	hamster__GetFactoryName(EFactoryType_GenericPavement);
	CAutoPtr_GenericPavementWrapper_int_ aw{w};
	w->initialise(WrappedType_Segment, CAutoPtr_const_PavementPiece_int_{seg}, CAutoPtr_const_AI__Road__PavementLane__Class_int_{nullptr}, true, 0.0f);
	return aw;
}

// 0x14bfb8 PedestrianClass::Gate
void PedestrianClass::Gate(Enum__8_28228 run, EActionLifetime eLifetime) {
	// note: the parameter is named `run` like the enum value; Enum__8_28228::run is the value 3.
	if (run == Enum__8_28228::walk) {
		if ((int)eLifetime < 0 || 1 < (int)eLifetime) return;
		if ((this->m_ui16StateOfMind & 0x800) != 0) {
			this->m_eWalkRate = Enum__8_28228::dash;
			return;
		}
		CAutoPtr_CCharacter_int_ pChar = this->GetCCharacter();
		MAreal rHealth = pChar.m_pPointer->GetHealth();
		if (rHealth < 1.0f) {
			this->m_eWalkRate = Enum__8_28228::dash;
		} else {
			this->m_eWalkRate = run;
		}
		return;
	}
	if ((int)run < 3 || 4 < (int)run) {
		if ((int)eLifetime < 0) return;
		if ((int)eLifetime < 2) {
			this->m_eWalkRate = Enum__8_28228::none;
			return;
		}
		if (eLifetime != EAction_UnInitialise) return;
		if ((this->m_ui16StateOfMind & 0x800) == 0) {
			CAutoPtr_CCharacter_int_ pChar = this->GetCCharacter();
			MAreal rHealth = pChar.m_pPointer->GetHealth();
			if (!(rHealth < 1.0f)) {
				this->Gate(Enum__8_28228::walk, EAction_Initialise);
				return;
			}
		}
		this->Gate(Enum__8_28228::run, EAction_Initialise);
		return;
	}
	// run / dash
	if ((int)eLifetime < 0 || 1 < (int)eLifetime) return;
	this->m_eWalkRate = Enum__8_28228::dash;
}

// 0x14c108 PedestrianClass::TurnToFromMalarky
void PedestrianClass::TurnToFromMalarky(EActionLifetime eLifetime, bool bTurnTo) {
	if (eLifetime == EAction_Step) return;
	if ((int)eLifetime < 2) {
		if (eLifetime != EAction_Initialise) return;
		MAv4 v4CurrentPosition = this->m_pCCharacter.m_pPointer->GetPosition();
		CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
		if (pTarget.m_pPointer == nullptr) return;
		if (!pTarget.m_pPointer->IsValid()) return;
		MAv4 v4Target = pTarget.m_pPointer->GetPosition();
		this->TurnToFromPosition(v4CurrentPosition, v4Target, EAction_Initialise, bTurnTo);
		return;
	}
	if (eLifetime == EAction_UnInitialise) {
		const float w[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		MAv4 v = v4_make(w);
		this->TurnToFromPosition(v, v, EAction_UnInitialise, false);
	}
}

// 0x14c220 PedestrianClass::TurnToFromPosition
void PedestrianClass::TurnToFromPosition(struct MAv4 v4CurrentPosition, struct MAv4 v4MalarkyPosition, EActionLifetime eLifetime, bool bTurnTo) {
	if (eLifetime != EAction_Initialise) return;
	float cur[4], mal[4], toMalarky[4];
	v4_load(cur, v4CurrentPosition);
	v4_load(mal, v4MalarkyPosition);
	sub4(toMalarky, mal, cur);
	CAutoPtr_const_GenericPavementWrapper_int_ pPath = this->m_CPedestrianRoute.getCurrentGenericPath();
	MAv4 v4Tangent = pPath.m_pPointer->TravelAlignedTangent(this->m_rLaneParameter);
	float tan[4];
	v4_load(tan, v4Tangent);
	float d = dot4(toMalarky, tan);
	if (bTurnTo) {
		if (!(d < 0.0f)) return;
	} else {
		if (!(0.0f < d)) return;
	}
	this->m_eEndOfPavement = EndOfPavementTurnToSame;
	AI__Road__PavementLane__Class *pPavementLane = nullptr;
	bool bDirectionWith = false;
	PedMgr()->GetSuccessorPavement(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith, nullptr, AIDirectionNumberOf);
	PedMgr()->SetupTurnFulcrum(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith);
	this->m_eEndOfPavement = EndOfPavementNone;
}

// 0x14c348 PedestrianClass::GotoNearestPointOfNearestRoad
void PedestrianClass::GotoNearestPointOfNearestRoad(EActionLifetime eLifetime) {
	if (eLifetime != EAction_Initialise) return;
	MAv4 v4CurrentPosition = this->m_pCCharacter.m_pPointer->GetPosition();
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	AI__Road__Class *pRoad = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(v4CurrentPosition, outParameterOnRoad, outDistanceSquared, outPositionOnRoadMAv4, true, true);
	unsigned char laneCount = pRoad->m_pavementLaneArraySize;
	AI__Road__PavementLane__Class *pAIRoadPavementLaneArray = pRoad->pavementLaneArray();
	int laneIndex = 0;
	if (laneCount == 1) {
		// lane 0
	} else if (laneCount == 2) {
		laneIndex = PedMgr()->GetRandomBool() ? 1 : 0;
	} else {
		this->Gate(Enum__8_28228::none, eLifetime);
		return;
	}
	AI__Road__PavementLane__Class *pLane = pAIRoadPavementLaneArray + laneIndex;
	outParameterOnRoad = pLane->AI__Road__Lane__Class::closestParameter(v4CurrentPosition, outDistanceSquared, outPositionOnRoadMAv4);
	float cur[4], onRoad[4], toPavement[4];
	v4_load(cur, v4CurrentPosition);
	v4_load(onRoad, outPositionOnRoadMAv4);
	sub4(toPavement, onRoad, cur);
	if (!pLane->AI__Road__Lane__Class::roadPtr()->matchesTerrain()) {
		toPavement[1] = 0.0f;
		outDistanceSquared = dot4(toPavement, toPavement);
	}
	if (2000.0f < outDistanceSquared) {
		this->Gate(Enum__8_28228::none, eLifetime);
		return;
	}
	if (pLane->AI__Road__Lane__Class::roadPtr()->matchesTerrain()) {
		float dy = onRoad[1] - cur[1];
		if (2.0f < __builtin_fabsf(dy)) {
			this->Gate(Enum__8_28228::none, eLifetime);
			return;
		}
	}
	bool bRandom = PedMgr()->GetRandomBool();
	GenericPavementWrapper *pW = (GenericPavementWrapper *)hamster__CreateObject(EFactoryType_GenericPavement);
	hamster__GetFactoryName(EFactoryType_GenericPavement);
	CAutoPtr_GenericPavementWrapper_int_ pNextGenericPavement{pW};
	pW->initialise(WrappedType_Road, CAutoPtr_const_PavementPiece_int_{nullptr}, CAutoPtr_const_AI__Road__PavementLane__Class_int_{pAIRoadPavementLaneArray + laneIndex}, bRandom, outParameterOnRoad);
	this->m_CPedestrianRoute.clearRouteList();
	pLane = pAIRoadPavementLaneArray + laneIndex;
	if (!pLane->AI__Road__Lane__Class::roadPtr()->matchesTerrain()) {
		onRoad[1] = cur[1];
		outPositionOnRoadMAv4 = v4_make(onRoad);
		float diff[4];
		sub4(diff, onRoad, cur);
		outDistanceSquared = dot4(diff, diff);
	}
	if (1.0f < outDistanceSquared) {
		CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper = MakeStraightSegmentWrapper(v4CurrentPosition, outPositionOnRoadMAv4);
		this->m_CPedestrianRoute.addPathToJourneyEnd(aGenericWrapper);
	}
	this->m_CPedestrianRoute.addPathToJourneyEnd(pNextGenericPavement);
	this->m_ui16StateOfMind = this->m_ui16StateOfMind & 0xfffb;
}

// 0x14c6c0 PedestrianClass::SwapSideOfRoad
void PedestrianClass::SwapSideOfRoad(EActionLifetime eLifetime, bool bRunFromTarget) {
	if (eLifetime != EAction_Initialise) return;
	MAv4 v4CurrentPosition = this->m_pCCharacter.m_pPointer->GetPosition();
	CAutoPtr_const_GenericPavementWrapper_int_ pCurrentSection = this->m_CPedestrianRoute.getCurrentGenericPath();
	if (pCurrentSection.m_pPointer->eRoadSegmentType != WrappedType_Road) return;
	AI__Road__PavementLane__Class *pCurrentLane = pCurrentSection.m_pPointer->pPavementLane.m_pPointer;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	AI__Road__Class *pRoad = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(v4CurrentPosition, outParameterOnRoad, outDistanceSquared, outPositionOnRoadMAv4, true, true);
	unsigned char laneCount = pRoad->m_pavementLaneArraySize;
	AI__Road__PavementLane__Class *pAIRoadPavementLaneArray = pRoad->pavementLaneArray();
	if (laneCount != 2) return;
	int ui8Side; // the other side of the road
	if (pCurrentLane == pAIRoadPavementLaneArray) {
		ui8Side = 1;
	} else if (pCurrentLane == pAIRoadPavementLaneArray + 1) {
		ui8Side = 0;
	} else {
		return;
	}
	outParameterOnRoad = (pAIRoadPavementLaneArray + ui8Side)->AI__Road__Lane__Class::closestParameter(v4CurrentPosition, outDistanceSquared, outPositionOnRoadMAv4);
	if (2000.0f < outDistanceSquared) return;
	float cur[4], onRoad[4], toRoad[4];
	v4_load(cur, v4CurrentPosition);
	v4_load(onRoad, outPositionOnRoadMAv4);
	sub4(toRoad, onRoad, cur);
	if (2.0f < __builtin_fabsf(toRoad[1])) return;
	CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
	if (pTarget.m_pPointer->IsValid()) {
		MAv4 v4Target = pTarget.m_pPointer->GetPosition();
		float tgt[4], toTarget[4];
		v4_load(tgt, v4Target);
		sub4(toTarget, tgt, cur);
		if (0.0f < dot4(toRoad, toTarget)) return;
	} else if (bRunFromTarget) {
		return;
	}
	bool bRandom = PedMgr()->GetRandomBool();
	GenericPavementWrapper *pW = (GenericPavementWrapper *)hamster__CreateObject(EFactoryType_GenericPavement);
	hamster__GetFactoryName(EFactoryType_GenericPavement);
	CAutoPtr_GenericPavementWrapper_int_ pNextGenericPavement{pW};
	pW->initialise(WrappedType_Road, CAutoPtr_const_PavementPiece_int_{nullptr}, CAutoPtr_const_AI__Road__PavementLane__Class_int_{pAIRoadPavementLaneArray + ui8Side}, bRandom, outParameterOnRoad);
	this->m_CPedestrianRoute.clearRouteList();
	CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper = MakeStraightSegmentWrapper(v4CurrentPosition, outPositionOnRoadMAv4);
	this->m_CPedestrianRoute.addPathToJourneyEnd(aGenericWrapper);
	this->m_CPedestrianRoute.addPathToJourneyEnd(pNextGenericPavement);
	this->m_ui16StateOfMind = this->m_ui16StateOfMind & 0xfffb;
}

// 0x14c9a8 PedestrianClass::ShootAtMalarkyCharacter
void PedestrianClass::ShootAtMalarkyCharacter(EActionLifetime eLifetime) {
	if (eLifetime != EAction_Initialise) return;
	CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
	if (!pTarget.m_pPointer->IsValid()) return;
	if (!((uint32_t)pTarget.m_pPointer->m_eType < 0xb)) return;
	CCharacter *pChar = this->m_pCCharacter.m_pPointer;
	this->weaponDrawn = true;
	pChar->CheckTargetStillValid(false);
	if (pTarget.m_pPointer->IsValid()) {
		this->shootIfWeaponDrawn = true;
	}
	PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
}

// 0x14ca60 PedestrianClass::TurnToFaceNearest
void PedestrianClass::TurnToFaceNearest(EActionLifetime eLifetime) {
	if (eLifetime != EAction_Initialise) return;
	this->m_eWalkRate = Enum__8_28228::none;
	const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	MAv4 v4VectorToNearest = v4_make(zero);
	AIPedestrianManager *pMgr = PedMgr();
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	bool bFound = pMgr->CheckForAnyPedestrians(v4Position, 3.0f, CAutoPtr_PedestrianClass_int_{this}, v4VectorToNearest, false, true);
	if (!bFound) {
		this->ActionReaction(eREACT_NONE, 0);
		return;
	}
	float v[4];
	v4_load(v, v4VectorToNearest);
	// rsqrt.s: 1 / sqrt(|v|^2)   (PS2 FPU: rsqrt(0) = +max)
	float rInv = 1.0f / __builtin_sqrtf(dot4(v, v));
	this->m_rHeading = maATan2(v[0] * rInv, v[2] * rInv);
}

// 0x14cb78 PedestrianClass::TurnToFaceMalarkey
void PedestrianClass::TurnToFaceMalarkey(EActionLifetime eLifetime) {
	if ((int)eLifetime < 0 || 1 < (int)eLifetime) return;
	CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
	if (pTarget.m_pPointer == nullptr || !pTarget.m_pPointer->IsValid()) {
		this->ActionReaction(eREACT_NONE, 0);
		return;
	}
	this->m_eWalkRate = Enum__8_28228::none;
	MAv4 v4TargetPosition = pTarget.m_pPointer->GetPosition();
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	float tgt[4], pos[4], d[4];
	v4_load(tgt, v4TargetPosition);
	v4_load(pos, v4Position);
	sub4(d, tgt, pos);
	// vrsqrt Q = 1 / sqrt(x*x + y*y + z*z)
	float p0 = d[0] * d[0];
	float p1 = d[1] * d[1];
	float p2 = d[2] * d[2];
	float s = p0 + p1;
	s = s + p2;
	float q = 1.0f / __builtin_sqrtf(s);
	float ux = d[0] * q;
	float uz = d[2] * q;
	this->m_rHeading = maATan2(ux, uz);
}

// 0x14cc60 PedestrianClass::MeleeAttack
void PedestrianClass::MeleeAttack(EActionLifetime eLifetime) {
	if (eLifetime == EAction_Step) {
		CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
		if (!pTarget.m_pPointer->IsValid()) return;
		if ((int)pTarget.m_pPointer->m_eType != 1) return;
		CAutoPtr_ICharacter_int_ pOther = pTarget.m_pPointer->GetCharacter();
		this->m_pCCharacter.m_pPointer->Melee(reinterpret_cast<CCharacter *>(pOther.m_pPointer));
		return;
	}
	if (eLifetime != EAction_Initialise) return;
	CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
	if (!pTarget.m_pPointer->IsValid()) return;
	if ((int)pTarget.m_pPointer->m_eType != 1) return;
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	CAutoPtr_ICharacter_int_ pOther = pTarget.m_pPointer->GetCharacter();
	MAv4 v4TargetsPosition = pOther.m_pPointer->GetPosition();
	this->m_CPedestrianRoute.clearRouteList();
	CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper = MakeStraightSegmentWrapper(v4Position, v4TargetsPosition);
	this->m_CPedestrianRoute.addPathToJourneyEnd(aGenericWrapper);
}

// 0x14cdf0 PedestrianClass::Turn180
void PedestrianClass::Turn180(EActionLifetime eLifetime) {
	if (eLifetime != EAction_Initialise) return;
	this->m_eEndOfPavement = EndOfPavementTurnToSame;
	AI__Road__PavementLane__Class *pPavementLane = nullptr;
	bool bDirectionWith = false;
	PedMgr()->GetSuccessorPavement(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith, nullptr, AIDirectionNumberOf);
	PedMgr()->SetupTurnFulcrum(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith);
	this->m_eEndOfPavement = EndOfPavementNone;
}

// 0x14ce78 PedestrianClass::RecoverPavementBiDiBlock
void PedestrianClass::RecoverPavementBiDiBlock(EActionLifetime eLifetime) {
	if (eLifetime != EAction_Initialise) return;
	MAv4 v4CurrentPosition = this->m_pCCharacter.m_pPointer->GetPosition();
	CAutoPtr_const_GenericPavementWrapper_int_ pCurrentSection = this->m_CPedestrianRoute.getCurrentGenericPath();
	if (pCurrentSection.m_pPointer->eRoadSegmentType != WrappedType_Road) return;
	AI__Road__PavementLane__Class *pCurrentLane = pCurrentSection.m_pPointer->pPavementLane.m_pPointer;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	AI__Road__Class *pRoad = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(v4CurrentPosition, outParameterOnRoad, outDistanceSquared, outPositionOnRoadMAv4, true, true);
	unsigned char laneCount = pRoad->m_pavementLaneArraySize;
	AI__Road__PavementLane__Class *pAIRoadPavementLaneArray = pRoad->pavementLaneArray();
	if (laneCount != 2) return;
	int otherSide;
	if (pCurrentLane == pAIRoadPavementLaneArray) {
		otherSide = 1;
	} else if (pCurrentLane == pAIRoadPavementLaneArray + 1) {
		otherSide = 0;
	} else {
		return;
	}
	bool bCurrentDirectionWith = pCurrentSection.m_pPointer->m_bDirectionWith;
	bool bBlockedAhead = this->m_CPedestrianRoute.currentRouteSectionBlockage(this->m_rLaneParameter, 1.0f);
	bool bBlockedBehind = this->m_CPedestrianRoute.currentRouteSectionBlockage(this->m_rLaneParameter, -1.0f);
	bool bDirectionWith;
	MAreal rBlockageParam;
	if (!bCurrentDirectionWith && bBlockedBehind) {
		rBlockageParam = pCurrentSection.m_pPointer->m_rLowParamaterBlockage;
		bDirectionWith = false;
	} else if (bBlockedAhead) {
		rBlockageParam = pCurrentSection.m_pPointer->m_rHighParamaterBlockage;
		bDirectionWith = true;
	} else {
		bDirectionWith = false;
		if (!bBlockedBehind) return;
		rBlockageParam = pCurrentSection.m_pPointer->m_rLowParamaterBlockage;
	}
	AI__Road__PavementLane__Class *pLane = pAIRoadPavementLaneArray + otherSide;
	MAv4 v4BlockageParameterPositionOtherSide = pLane->AI__Road__Lane__Class::position(rBlockageParam);
	float cur[4], other[4], d[4];
	v4_load(cur, v4CurrentPosition);
	v4_load(other, v4BlockageParameterPositionOtherSide);
	sub4(d, other, cur);
	if (2000.0f < dot4(d, d)) return;
	if (2.0f < __builtin_fabsf(d[1])) return;
	this->m_CPedestrianRoute.clearRouteList();
	GenericPavementWrapper *pW = (GenericPavementWrapper *)hamster__CreateObject(EFactoryType_GenericPavement);
	hamster__GetFactoryName(EFactoryType_GenericPavement);
	CAutoPtr_GenericPavementWrapper_int_ pNextGenericPavement{pW};
	pW->initialise(WrappedType_Road, CAutoPtr_const_PavementPiece_int_{nullptr}, CAutoPtr_const_AI__Road__PavementLane__Class_int_{pLane}, bDirectionWith, rBlockageParam);
	CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper = MakeStraightSegmentWrapper(v4CurrentPosition, v4BlockageParameterPositionOtherSide);
	this->m_CPedestrianRoute.addPathToJourneyEnd(aGenericWrapper);
	this->m_CPedestrianRoute.addPathToJourneyEnd(pNextGenericPavement);
}

// 0x14d120 PedestrianClass::GetCurrentRoadCrossingTrafficlightPointer
struct CAutoPtr_const_AI__TrafficLight__Class_int_ PedestrianClass::GetCurrentRoadCrossingTrafficlightPointer() {
	CAutoPtr_const_GenericPavementWrapper_int_ pCurrentGenericPavement = this->m_CPedestrianRoute.getCurrentGenericPath();
	Class__8_15720 *pLight = nullptr;
	if (pCurrentGenericPavement.m_pPointer->eRoadSegmentType == WrappedType_Road) {
		AI__Road__Class *pRoad = pCurrentGenericPavement.m_pPointer->pPavementLane.m_pPointer->AI__Road__Lane__Class::roadPtr();
		if (pRoad != nullptr) {
			pLight = pRoad->pedestrianTrafficLightPtr((AIExtremityEnum)(0.5f < this->m_rLaneParameter ? 1 : 0));
		}
	}
	return CAutoPtr_const_AI__TrafficLight__Class_int_{(decltype(CAutoPtr_const_AI__TrafficLight__Class_int_::m_pPointer))(pLight)};
}

// 0x14d1a0 PedestrianClass::LookAt
void PedestrianClass::LookAt(EActionLifetime eLifetime) {
	if ((int)eLifetime < 0) return;
	if ((int)eLifetime < 2) {
		CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
		if (pTarget.m_pPointer->IsValid()) {
			ETargetType eType = pTarget.m_pPointer->m_eType;
			if (eType == ETarget_Position) {
				CCharacter *pChar = this->m_pCCharacter.m_pPointer;
				MAv4 v4Pos = pTarget.m_pPointer->GetPosition();
				pChar->CCharacter::SetLookAt(v4Pos, 1.5f);
			} else if (eType == ETarget_Character || eType == ETarget_AICharacter || eType == ETarget_NetCharacter ||
			           eType == ETarget_Pedestrian || eType == ETarget_FelonyCharacter || eType == ETarget_LifeSystemCharacter) {
				// duration = data 0x42cf48 = 0x7f7fffff (FLT_MAX)
				this->m_pCCharacter.m_pPointer->SetLookAt(pTarget, f_bits(0x7f7fffffu));
			}
		}
		if (!this->m_pCCharacter.m_pPointer->CheckLookAtStillValid()) {
			this->m_pCCharacter.m_pPointer->InvalidateLookAt(false);
		}
		return;
	}
	if (eLifetime == EAction_UnInitialise) {
		this->m_pCCharacter.m_pPointer->InvalidateLookAt(false);
	}
}

// 0x14d300 PedestrianClass::ActionReaction
ePedestrianAction PedestrianClass::ActionReaction(ePedestrianReaction eReaction, uint16 ui16AlternativeStateOfMind) {
	PedActionList &list = this->m_sPedestrianAction;
	uint32_t uiState = ui16AlternativeStateOfMind;
	this->GoLifeActionEvent(EAction_UnInitialise);
	// keep at most the front action
	while (!((uint32_t)list.m_allocator.m_size < 2)) {
		ActionList_PopFront(list);
	}
	if (list.m_allocator.m_size != 0) {
		if (ActionNode(list.m_end.next)->value.m_ePersist != Persist_Forever) {
			ActionList_PopFront(list);
		}
	}
	this->m_eCurrentAction = ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST;
	if (((uint32_t)this->m_ePersonality & 2) != 0) {
		if (PedMgr()->GangWarefareEnabled()) {
			CLifeSystem *pLife = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
			if (pLife->GetNumberOfPlayers() != 0) {
				IPlayer *pPlayer = pLife->GetPlayer(EPlayer1);
				if (pPlayer != nullptr) {
					uiState = (uiState | 0x4000) & 0xffff;
					CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
					if (!pTarget.m_pPointer->IsValid()) {
						CAutoPtr_CCharacter_int_ pPlayerChar = pPlayer->GetCharacter();
						pTarget.m_pPointer->SetAsCharacter(CAutoPtr_ICharacter_int_{reinterpret_cast<ICharacter *>(pPlayerChar.m_pPointer)});
					}
				}
			}
		}
	}
	if (eReaction == eREACT_NONE) {
		if (uiState == 0) uiState = this->m_ui16StateOfMind;
		PersonalityClass *pPersonality = (PersonalityClass *)_7hamster_g_aSingletons[ESingletonType_AIPersonalityManager];
		eReaction = pPersonality->GetReaction((uint16)(uint32_t)this->m_ePersonality, (uint16)uiState);
	}
	PedestrianAction nextAction;
	const float k01 = f_bits(0x3dcccccdu); // 0.1f
	const float k02 = f_bits(0x3e4ccccdu); // 0.2f
	switch ((uint32_t)eReaction) {
	case 1:
		PushFrontAction(this, nextAction, 1, 0.0f, 2, 1);
		break;
	case 2: case 3: case 21: case 24: case 27: case 31:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 4, 2.0f, 1, 50);
		PushFrontAction(this, nextAction, 11, 0.5f, 1, 50);
		PushFrontAction(this, nextAction, 4, 2.0f, 1, 50);
		PushFrontAction(this, nextAction, 6, 0.5f, 1, 50);
		PushFrontAction(this, nextAction, 4, k01, 1, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 4);
		break;
	case 4:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 3, 0.0f, 1, 3);
		PushFrontAction(this, nextAction, 16, 0.5f, 1, 3);
		PushFrontAction(this, nextAction, 22, k01, 1, 3);
		PushFrontAction(this, nextAction, 18, 1.0f, 1, 3);
		PushFrontAction(this, nextAction, 1, 0.0f, 1, 3);
		PushFrontAction(this, nextAction, 15, 0.5f, 0, 1);
		break;
	case 5:
		PushFrontAction(this, nextAction, 7, 0.5f, 0, 1);
		break;
	case 6:
		PushFrontAction(this, nextAction, 8, k01, 0, 1);
		break;
	case 7:
		PushFrontAction(this, nextAction, 9, k01, 0, 1);
		break;
	case 8:
		PushFrontAction(this, nextAction, 4, 10.0f, 0, 1);
		PushFrontAction(this, nextAction, 7, k01, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 4);
		break;
	case 9:
		PushFrontAction(this, nextAction, 4, 10.0f, 0, 1);
		PushFrontAction(this, nextAction, 21, k01, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 4);
		break;
	case 10:
		PushFrontAction(this, nextAction, 2, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 4, 0.25f, 0, 1);
		PushFrontAction(this, nextAction, 22, k01, 1, 2);
		PushFrontAction(this, nextAction, 4, k01, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 3);
		break;
	case 11:
		PushFrontAction(this, nextAction, 12, k01, 0, 1);
		break;
	case 13:
		PushFrontAction(this, nextAction, 0, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 1, 1.5f, 0, 1);
		break;
	case 14:
		PushFrontAction(this, nextAction, 20, 3.0f, 0, 1);
		break;
	case 15:
	case 23:
		PushFrontAction(this, nextAction, 19, 0.5f, 0, 1);
		PushFrontAction(this, nextAction, 17, k02, 0, 1);
		PushFrontAction(this, nextAction, 1, k01, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 16:
		PushFrontAction(this, nextAction, 13, k01, 0, 1);
		break;
	case 17:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 4, 2.0f, 1, 50);
		PushFrontAction(this, nextAction, 11, 0.5f, 1, 50);
		PushFrontAction(this, nextAction, 4, 2.0f, 1, 50);
		PushFrontAction(this, nextAction, 6, 0.5f, 1, 50);
		PushFrontAction(this, nextAction, 12, 1.0f, 0, 1);
		PushFrontAction(this, nextAction, 4, k01, 1, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 4);
		break;
	case 18:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 3, 0.0f, 1, 3);
		PushFrontAction(this, nextAction, 16, 0.5f, 1, 3);
		PushFrontAction(this, nextAction, 22, k01, 1, 3);
		PushFrontAction(this, nextAction, 18, 1.0f, 1, 3);
		PushFrontAction(this, nextAction, 1, 0.0f, 1, 3);
		PushFrontAction(this, nextAction, 15, 0.5f, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 4);
		break;
	case 19:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 6, k01, 1, 50);
		PushFrontAction(this, nextAction, 4, 1.0f, 1, 50);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 20:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 3, 0.0f, 1, 3);
		PushFrontAction(this, nextAction, 16, 0.5f, 1, 3);
		PushFrontAction(this, nextAction, 22, k01, 1, 3);
		PushFrontAction(this, nextAction, 18, 1.0f, 1, 3);
		PushFrontAction(this, nextAction, 1, 0.0f, 1, 3);
		PushFrontAction(this, nextAction, 15, 0.5f, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 22: case 33:
		PushFrontAction(this, nextAction, 16, 0.5f, 0, 1);
		PushFrontAction(this, nextAction, 15, 0.5f, 0, 1);
		PushFrontAction(this, nextAction, 17, k02, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 25: case 28:
		PushFrontAction(this, nextAction, 3, 2.0f, 1, 3);
		PushFrontAction(this, nextAction, 16, 0.5f, 1, 3);
		PushFrontAction(this, nextAction, 18, 1.0f, 1, 3);
		PushFrontAction(this, nextAction, 1, k01, 1, 3);
		PushFrontAction(this, nextAction, 15, 0.5f, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 26: case 29:
		PushFrontAction(this, nextAction, 4, 0.0f, 2, 1);
		PushFrontAction(this, nextAction, 19, 0.5f, 1, 8);
		PushFrontAction(this, nextAction, 3, k01, 1, 8);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 30:
		PushFrontAction(this, nextAction, 5, 5.0f, 0, 1);
		break;
	case 32:
		PushFrontAction(this, nextAction, 15, 0.5f, 0, 1);
		PushFrontAction(this, nextAction, 17, k02, 0, 1);
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 2);
		break;
	case 34:
		PushFrontAction(this, nextAction, 23, k01, 0, 1);
		break;
	default: // 0, 12, >= eREACT_NUMBER_OF
		PushFrontAction(this, nextAction, 0, 0.0f, 2, 1);
		break;
	}
	// a Persist_Forever action before the back one makes the back one unreachable: drop it
	fixed_list_node_pointers *it = list.m_end.next;
	fixed_list_node_pointers *back = list.m_end.prev;
	bool permanentFound = false;
	if (it != back) {
		do {
			BehaviourPersistence ePersist = ActionNode(it)->value.m_ePersist;
			it = it->next;
			if (ePersist == Persist_Forever) permanentFound = true;
		} while (it != back);
	}
	if (permanentFound) {
		ActionList_PopBack(list);
	}
	nextAction = ActionNode(list.m_end.next)->value;
	return nextAction.eAction;
}

// 0x14e1d0 PedestrianClass::ReviewStatus
void PedestrianClass::ReviewStatus() {
	PedActionList &list = this->m_sPedestrianAction;
	if (this->shootIfWeaponDrawn) this->shootIfWeaponDrawn = false;
	fixed_list_node_pointers *pEnd = &list.m_end;
	fixed_list_node_pointers *itAction = list.m_end.next;
	if (itAction == pEnd) {
		if (this->m_eCurrentAction != ePEDESTRIAN_ACTION_WATCH_GREEN_MAN) {
			this->m_eCurrentAction = ePEDESTRIAN_ACTION_NONE;
			return;
		}
		Class__8_15720 *pLight = this->m_pRoadCrossingTrafficLight.m_pPointer;
		if (pLight == nullptr) {
			this->m_eCurrentAction = ePEDESTRIAN_ACTION_NONE;
			return;
		}
		if ((uint32_t)pLight->m_state == 1) return;
		this->m_eWalkRate = Enum__8_28228::run;
		return;
	}
	EActionLifetime eLifetime = EAction_Step;
	if (this->m_eCurrentAction == ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST) {
		fixed_list_node_PedestrianAction_ *pFront = ActionNode(itAction);
		float rActionTime = pFront->value.rTime;
		this->m_eCurrentAction = pFront->value.eAction;
		eLifetime = EAction_Initialise;
		if (pFront->value.m_ePersist == Persist_Forever) {
			// a permanent action: drop everything queued after it
			fixed_list_node_pointers *p = itAction->next;
			while (p != pEnd) {
				fixed_list_node_pointers *prev = p->prev;
				fixed_list_node_pointers *next = p->next;
				prev->next = next;
				next->prev = prev;
				p->prev = list.m_allocator.m_next_free;
				list.m_allocator.m_next_free = p;
				list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
				list.m_allocator.m_size = list.m_allocator.m_size - 1;
				p = p->next;
			}
		}
		if (rActionTime == 0.0f) {
			this->m_rActionExitTime = 0.0f;
		} else {
			this->m_rActionExitTime = rActionTime + GameFrameSeconds();
		}
	}
	this->GoLifeActionEvent(eLifetime);

	fixed_list_node_PedestrianAction_ *pFront = ActionNode(itAction);
	BehaviourPersistence ePersistence = pFront->value.m_ePersist;
	ePedestrianAction eAction = pFront->value.eAction;
	MAreal rActionRunTime = pFront->value.rTime;
	uint8 uiCount = pFront->value.m_uiCount;
	bool bExpired = false;
	if (ePersistence != Persist_Forever) {
		float rNow = GameFrameSeconds();
		if (this->m_rActionExitTime < rNow) bExpired = true;
	}
	if (!bExpired) return;
	uiCount = (uint8)(uiCount - 1);
	pFront->value.m_uiCount = (uint8)(pFront->value.m_uiCount - 1);
	if (ePersistence == Persist_Repeat) {
		if (uiCount != 0) {
			this->m_eCurrentAction = ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST;
			return;
		}
		this->GoLifeActionEvent(EAction_UnInitialise);
		ActionList_PopFront(list);
		this->m_eCurrentAction = ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST;
		return;
	}
	if (ePersistence != Persist_Reissue) {
		this->m_eCurrentAction = ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST;
		return;
	}
	this->GoLifeActionEvent(EAction_UnInitialise);
	ActionList_PopFront(list);
	if (uiCount != 0 && list.m_allocator.m_size != 0) {
		// reissue the action (with one less repeat) at the back, but before a permanent back action
		PedestrianAction CPedestrianAction(eAction, rActionRunTime, Persist_Reissue, uiCount);
		fixed_list_node_pointers *pBack = pEnd->prev;
		if (ActionNode(pBack)->value.m_ePersist != Persist_Forever) {
			list.push_back(CPedestrianAction);
		} else {
			fixed_list_node_pointers *pNew = list.m_allocator.m_next_free;
			if (list.m_allocator.m_num_freed != 0) {
				fixed_list_node_pointers *pNextNextFree = list.m_allocator.m_next_free->prev;
				ActionNode(pNew)->value = CPedestrianAction;
				list.m_allocator.m_next_free = pNextNextFree;
				list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
			} else {
				fixed_list_node_pointers *pBump = reinterpret_cast<fixed_list_node_pointers *>(ActionNode(pNew) + 1);
				ActionNode(pNew)->value = CPedestrianAction;
				list.m_allocator.m_next_free = pBump;
			}
			list.m_allocator.m_size = list.m_allocator.m_size + 1;
			fixed_list_node_pointers *pAtPrev = pBack->prev;
			pNew->next = pBack;
			pNew->prev = pAtPrev;
			pBack->prev = pNew;
			pAtPrev->next = pNew;
		}
	}
	this->m_eCurrentAction = ePEDESTRIAN_ACTION_NEW_ACTION_REQUEST;
}

// 0x14e530 PedestrianClass::GoLifeActionEvent
void PedestrianClass::GoLifeActionEvent(EActionLifetime eLifetime) {
	switch ((uint32_t)this->m_eCurrentAction) {
	default: // NONE, WATCH_GREEN_MAN, >= 24
		this->m_bActionCrouch = false;
		if ((this->m_ui16StateOfMind & 0x800) != 0) {
			this->Gate(Enum__8_28228::dash, eLifetime);
		} else {
			this->Gate(Enum__8_28228::walk, eLifetime);
		}
		break;
	case ePEDESTRIAN_ACTION_IDLE:
		this->Gate(Enum__8_28228::none, eLifetime);
		break;
	case ePEDESTRIAN_ACTION_WALK:
		if (eLifetime == EAction_Initialise || eLifetime == EAction_UnInitialise) this->m_bActionCrouch = false;
		this->Gate(Enum__8_28228::walk, eLifetime);
		break;
	case ePEDESTRIAN_ACTION_RUN:
		this->Gate(Enum__8_28228::run, eLifetime);
		break;
	case ePEDESTRIAN_ACTION_FLEE:
		if (eLifetime == EAction_Initialise || eLifetime == EAction_UnInitialise) this->m_bActionCrouch = false;
		this->Gate(Enum__8_28228::dash, eLifetime);
		break;
	case ePEDESTRIAN_ACTION_COWER:
		this->Gate(Enum__8_28228::none, eLifetime);
		if (eLifetime == EAction_Initialise) {
			this->m_bActionCrouch = true;
		} else if (eLifetime == EAction_UnInitialise) {
			this->m_bActionCrouch = false;
		}
		break;
	case ePEDESTRIAN_ACTION_TURN_AWAY_FROM_MALARKY:
		this->TurnToFromMalarky(eLifetime, false);
		break;
	case ePEDESTRIAN_ACTION_TURN_180:
		this->Turn180(eLifetime);
		break;
	case ePEDESTRIAN_ACTION_SWAP_DIRECTION_WITH:
		if (eLifetime == EAction_Initialise) {
			this->m_CPedestrianRoute.reverse(this->m_rLaneParameter);
		}
		break;
	case ePEDESTRIAN_ACTION_SWAP_PAVEMENT_SIDE:
		if (eLifetime == EAction_Initialise) {
			float rOffset = this->m_rTrackOffset;
			if (0.0f < rOffset) {
				this->m_rTrackOffset = rOffset - 1.0f;
			} else {
				this->m_rTrackOffset = rOffset + 1.0f;
			}
		}
		break;
	case ePEDESTRIAN_ACTION_SWAP_SIDE_OF_ROAD_BLOCKED:
		this->SwapSideOfRoad(eLifetime, false);
		break;
	case ePEDESTRIAN_ACTION_SWAP_SIDE_OF_ROAD_ESCAPE_TARGET:
		this->SwapSideOfRoad(eLifetime, true);
		break;
	case ePEDESTRIAN_ACTION_GOTO_NEAREST_ROAD_POINT:
	case ePEDESTRIAN_ACTION_GOTO_NEAREST_ROAD_POINT_LEFT_CAR:
		this->GotoNearestPointOfNearestRoad(eLifetime);
		break;
	case ePEDESTRIAN_ACTION_DRAW_GUN:
		if (eLifetime == EAction_Initialise) {
			this->shootIfWeaponDrawn = false;
			this->weaponDrawn = true;
			PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 1);
		}
		break;
	case ePEDESTRIAN_ACTION_SHOOT_GUN:
		this->ShootAtMalarkyCharacter(eLifetime);
		break;
	case ePEDESTRIAN_ACTION_TURN_TO_FACE:
		this->TurnToFaceNearest(eLifetime);
		break;
	case ePEDESTRIAN_ACTION_TURN_TO_FACE_MALARKEY:
		this->TurnToFaceMalarkey(eLifetime);
		this->MeleeAttack(eLifetime); // falls through on the PS2 as well
		break;
	case ePEDESTRIAN_ACTION_MELEE_ATTACK:
		this->MeleeAttack(eLifetime);
		break;
	case ePEDESTRIAN_ACTION_CHAT:
		if (eLifetime == EAction_Initialise) {
			this->m_eWalkRate = Enum__8_28228::none;
		}
		break;
	case ePEDESTRIAN_ACTION_GET_OUT_OF_WAY:
		if (eLifetime == EAction_Initialise) {
			bool bLeft = !(this->m_rTrackOffset < 0.0f);
			this->m_pCCharacter.m_pPointer->GetOutOfTheWay(bLeft);
		}
		break;
	case ePEDESTRIAN_ACTION_LOOK_AT:
		this->LookAt(eLifetime);
		break;
	case ePEDESTRIAN_ACTION_ESCAPE_BIDI_BLOCK_1:
		this->RecoverPavementBiDiBlock(eLifetime);
		break;
	}
}

// 0x14e898 PedestrianClass::initialise
void PedestrianClass::initialise(struct CAutoPtr_CCharacter_int_ pInCharacter, struct CAutoPtr_const_PavementPiece_int_ pPavementSegment, struct AI__Road__PavementLane__Class *pInAIRoadPavemetLane, MAreal rInLaneParameter, bool bInDirectionWith, MAreal rInTrackOffset, uint8 childOf, ePedestrianPersonality ePersonality, ePedestrianAction eAction) {
	// m_Weapon = CWeapon(weaponData(era == Now ? 7 : 0)) with Initialise(data, 999, true, 0):
	// the temporary is built inline on the PS2; its fields (not the vtable) are copied into m_Weapon.
	CCharacterCategoryManager *pCategories = (CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager];
	ECCMEra eEra = pCategories->GetEra();
	EWeapons eWeapon = (EWeapons)((eEra == ECCMEra_Now) ? 7 : 0);
	CWeaponsStore *pStore = (CWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore];
	WeaponData *pData = &pStore->weaponData(eWeapon);
	alignas(CWeapon) unsigned char weaponStorage[sizeof(CWeapon)];
	memset(weaponStorage, 0, sizeof weaponStorage);
	CWeapon *pTmp = reinterpret_cast<CWeapon *>(weaponStorage);
	pTmp->m_weaponData = pData;
	pTmp->m_totalAmmo = 0;
	pTmp->m_ammo = 0;
	pTmp->m_bInfiniteClips = true;
	pTmp->m_fireCounter = 0;
	pTmp->m_accuracyCounter = 0;
	pTmp->CWeapon::Initialise(pData, 999, true, 0);
	this->m_Weapon.m_weaponData = pTmp->m_weaponData;
	this->m_Weapon.m_totalAmmo = pTmp->m_totalAmmo;
	this->m_Weapon.m_ammo = pTmp->m_ammo;
	this->m_Weapon.m_bInfiniteClips = pTmp->m_bInfiniteClips;
	this->m_Weapon.m_fireCounter = pTmp->m_fireCounter;
	this->m_Weapon.m_accuracyCounter = pTmp->m_accuracyCounter;

	this->m_pCCharacter.m_pPointer = pInCharacter.m_pPointer;
	this->m_rHeading = pInCharacter.m_pPointer->GetHeading();
	this->m_rTrackOffset = rInTrackOffset;
	this->m_eWalkRate = Enum__8_28228::walk;
	this->m_rLaneParameter = rInLaneParameter;
	this->m_eEndOfPavement = EndOfPavementNone;
	bool bDead = pInCharacter.m_pPointer->IsDead();
	PedActionList &list = this->m_sPedestrianAction;
	uint32_t n = (uint32_t)list.m_allocator.m_size - 1;
	this->m_bIsDead = bDead;
	this->m_ui16StateOfMind = 0;
	this->m_bActionCrouch = false;
	// clear(): pop_back size times
	while (n != 0xffffffffu) {
		n = n - 1;
		ActionList_PopBack(list);
	}
	this->m_childOf = childOf;
	this->m_eCurrentAction = eAction;
	this->m_eWalkLOD = WalkLOD_Low;
	if (ePersonality == ePEDESTRIAN_PERSONALITY_UNINITIALISED) {
		this->m_ePersonality = ePEDESTRIAN_PERSONALITY_NONE;
	} else {
		this->m_ePersonality = ePersonality;
	}
	GenericPavementWrapper *pW = (GenericPavementWrapper *)hamster__CreateObject(EFactoryType_GenericPavement);
	hamster__GetFactoryName(EFactoryType_GenericPavement);
	CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper{pW};
	if (pPavementSegment.m_pPointer != nullptr) {
		pW->initialise(WrappedType_Segment, pPavementSegment, CAutoPtr_const_AI__Road__PavementLane__Class_int_{nullptr}, bInDirectionWith, rInLaneParameter);
		this->m_bPreviousMatchesTerrain = false;
	} else {
		pW->initialise(WrappedType_Road, CAutoPtr_const_PavementPiece_int_{nullptr}, CAutoPtr_const_AI__Road__PavementLane__Class_int_{pInAIRoadPavemetLane}, bInDirectionWith, rInLaneParameter);
		this->m_bPreviousMatchesTerrain = pInAIRoadPavemetLane->AI__Road__Lane__Class::roadPtr()->matchesTerrain();
	}
	this->m_CPedestrianRoute.initialise(aGenericWrapper);
	this->m_bPreviousCollision = false;
	const float normal[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	this->m_v4PreviousCollisionNormal = v4_make(normal);
}

// 0x14eb70 PedestrianClass::step
void PedestrianClass::step() {
	CAutoPtr_IVehicle_int_ pVehicle = this->m_pCCharacter.m_pPointer->GetVehicle();
	if (pVehicle.m_pPointer != nullptr) return;
	AIPedestrianManager *pMgr = PedMgr();
	AI__Road__PavementLane__Class *pPavementLane = nullptr;
	bool bDirectionWith = false;
	switch ((uint32_t)this->m_eEndOfPavement) {
	case EndOfPavementFound: {
		RouteGrowType eRouteGrowth = pMgr->GetSuccessorPavement(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith, nullptr, AIDirectionNumberOf);
		if (eRouteGrowth != RouteGrowType_None) {
			this->m_eEndOfPavement = EndOfPavementWaitExtremity;
			return;
		}
		this->m_eEndOfPavement = EndOfPavementTurnToSame;
		pMgr->SetupTurnFulcrum(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith);
		this->m_eEndOfPavement = EndOfPavementNone;
		return;
	}
	case EndOfPavementFound_BothDirections:
		if (this->m_eCurrentAction != ePEDESTRIAN_ACTION_IDLE) {
			this->ActionReaction(eREACT_BIDI_BLOCKED, 0);
		}
		return;
	case EndOfPavementExtremityFound: {
		RouteGrowType eRouteGrowth = pMgr->GetSuccessorPavement(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith, nullptr, AIDirectionNumberOf);
		switch ((uint32_t)eRouteGrowth) {
		case RouteGrowType_None:
			this->m_eEndOfPavement = EndOfPavementTurnToSame;
			pMgr->SetupTurnFulcrum(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith);
			this->m_eEndOfPavement = EndOfPavementNone;
			return;
		case RouteGrowType_NewSection:
		case RouteGrowType_NewSection_Crossing:
			if (eRouteGrowth == RouteGrowType_NewSection) {
				this->m_eEndOfPavement = EndOfPavementTurnToNext;
			} else {
				CAutoPtr_const_AI__TrafficLight__Class_int_ pLight = this->GetCurrentRoadCrossingTrafficlightPointer();
				this->m_pRoadCrossingTrafficLight.m_pPointer = pLight.m_pPointer;
				this->m_eCurrentAction = ePEDESTRIAN_ACTION_WATCH_GREEN_MAN;
				this->m_eEndOfPavement = EndOfPavementTurnToNext_Crossing;
			}
			pMgr->SetupTurnFulcrum(CAutoPtr_PedestrianClass_int_{this}, pPavementLane, bDirectionWith);
			this->progressToNextRouteSegment();
			this->m_eEndOfPavement = EndOfPavementNone;
			return;
		case RouteGrowType_ExistingSection:
			this->progressToNextRouteSegment();
			this->m_eEndOfPavement = EndOfPavementNone;
			return;
		case RouteGrowType_Lost:
			if (this->m_ui16StateOfMind != 4) {
				this->ActionReaction(eREACT_GOTO_NEAREST_ROAD, 0);
			}
			this->m_eEndOfPavement = EndOfPavementNone;
			return;
		default:
			return;
		}
	}
	default:
		return;
	}
}

// 0x14ed38 PedestrianClass::GetWalkSpeed
MAreal PedestrianClass::GetWalkSpeed() {
	CCharacter *pChar = this->m_pCCharacter.m_pPointer;
	if (pChar == nullptr) return 0.0f;
	switch ((int)this->m_eWalkRate) {
	case 2: return pChar->GetWalkSpeed();
	case 3: return pChar->GetRunSpeed();
	case 4: return pChar->GetDashSpeed();
	default: return 0.0f;
	}
}

// 0x14edc0 PedestrianClass::DealWithLocalMovingObject
void PedestrianClass::DealWithLocalMovingObject(struct CAutoPtr_const_IMovingObject_int_ pMovingObject) {
	if (pMovingObject.m_pPointer == nullptr) return;
	if (!this->m_CPedestrianRoute.CheckAndRegisterObstruction(pMovingObject, this->m_rLaneParameter)) return;
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	MAv4 v4MovingObjectPosition = pMovingObject.m_pPointer->GetPosition();
	float pos[4], obj[4], toObject[4];
	v4_load(pos, v4Position);
	v4_load(obj, v4MovingObjectPosition);
	sub4(toObject, obj, pos);
	float rDistanceSquared = dot4(toObject, toObject);
	if (!(rDistanceSquared < 800.0f)) return;
	MAv4 v4MovingObjectVelocity = pMovingObject.m_pPointer->GetVelocity();
	float vel[4];
	v4_load(vel, v4MovingObjectVelocity);
	// heading vector (sin h, 0, cos h, 0) via the VU0 table sine / cosine
	float heading[4] = {vu0_sin(this->m_rHeading), 0.0f, vu0_cos(this->m_rHeading), 0.0f};
	if (!(0.0f < dot4(heading, toObject))) return;
	float rSpeedSquared = dot4(vel, vel);
	if (!(3.0f < rSpeedSquared)) return;
	if (!(dot4(toObject, vel) < 0.0f)) return;
	float rTimeSquared = rDistanceSquared / rSpeedSquared;
	if (rTimeSquared < 2.0f) {
		this->ActionReaction(eREACT_GET_OUT_OF_WAY, 0);
	} else {
		this->ActionReaction(eREACT_AVOID_MOVING_OBJECT, 0);
	}
	IFelonyManager *pFelony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	pFelony->ScarePedsWithVehicleCallback(v4MovingObjectPosition);
}

// 0x14efd8 PedestrianClass::DealWithScaryVehicle
void PedestrianClass::DealWithScaryVehicle(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	if (piVehicle.m_pPointer == nullptr) return;
	if ((this->m_ui16StateOfMind & 0x80) != 0) return;
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	MAv4 v4VehilcePosition = piVehicle.m_pPointer->GetPosition();
	float pos[4], veh[4], d[4];
	v4_load(pos, v4Position);
	v4_load(veh, v4VehilcePosition);
	sub4(d, veh, pos);
	if (!(dot4(d, d) < 225.0f)) return;
	bool bSkidding = false;
	if (piVehicle.m_pPointer->GetHandling().m_pPointer->IsSkidding(false) != 0.0f) {
		bSkidding = true;
	} else if (piVehicle.m_pPointer->GetHandling().m_pPointer->IsSkidding(true) != 0.0f) {
		bSkidding = true;
	}
	bool bHorn = 0.0f < piVehicle.m_pPointer->GetHornVolume();
	if (!bSkidding && !bHorn) return;
	uint8 uiCount = (uint8)(this->m_ui8CarScareCount + 1);
	this->m_ui8CarScareCount = uiCount;
	if (uiCount < 0xd) return;
	this->m_ui8CarScareCount = 0;
	CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
	pTarget.m_pPointer->SetAsPosition(v4VehilcePosition);
	if (PedMgr()->GetRandomMAreal() < 0.25f) {
		this->m_ui16StateOfMind = this->m_ui16StateOfMind | 0x80;
		this->ActionReaction(eREACT_CAR_SHOCK, 0);
	}
	if (PedMgr()->GetRandomMAreal() < 0.25f) {
		PedMgr()->PlayCharacterSound(CAutoPtr_PedestrianClass_int_{this}, 3);
	}
}

// 0x14f210 PedestrianClass::NotifyTargeted
void PedestrianClass::NotifyTargeted(struct CAutoPtr_const_CCharacter_int_ pCCharacter) {
	if (pCCharacter.m_pPointer == nullptr) {
		this->m_ui16StateOfMind = this->m_ui16StateOfMind & 0xefff;
		return;
	}
	if ((this->m_ui16StateOfMind & 0x1000) != 0) return;
	float heading[4] = {vu0_sin(this->m_rHeading), 0.0f, vu0_cos(this->m_rHeading), 0.0f};
	MAv4 v4Other = pCCharacter.m_pPointer->GetPosition();
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	float other[4], pos[4], d[4];
	v4_load(other, v4Other);
	v4_load(pos, v4Position);
	sub4(d, other, pos);
	float rDistance = __builtin_sqrtf(dot4(d, d));
	float rInv = 1.0f / rDistance; // PS2 FPU: 1/0 = +max
	float unit[4];
	for (int i = 0; i < 4; i++) unit[i] = d[i] * rInv;
	float rFacing = dot4(unit, heading);
	float t = rFacing + 1.0f;
	t = t * 0.5f;
	t = t * 15.0f;
	MAreal rMinimumAwareTargetedDistance = t + 5.0f;
	CAutoPtr_CTarget_int_ pTarget = this->m_pCCharacter.m_pPointer->GetActualTarget();
	if (pTarget.m_pPointer != nullptr) {
		pTarget.m_pPointer->SetAsCharacter(CAutoPtr_ICharacter_int_{reinterpret_cast<ICharacter *>(pCCharacter.m_pPointer)});
	}
	if (rDistance < rMinimumAwareTargetedDistance) {
		this->m_ui16StateOfMind = this->m_ui16StateOfMind | 0x1000;
		this->ActionReaction(eREACT_NONE, 0);
	}
}

// 0x14f500 PedestrianClass::release
void PedestrianClass::release() {
	this->m_CPedestrianRoute.release();
}

// 0x14f520 PedestrianClass::residentAreaDependantPosition
struct MAv2 PedestrianClass::residentAreaDependantPosition() {
	MAv4 v4Position = this->m_pCCharacter.m_pPointer->GetPosition();
	float pos[4];
	v4_load(pos, v4Position);
	MAv2 result;
	result.m_Vector.v[0] = pos[0];
	result.m_Vector.v[1] = pos[2];
	return result;
}

// 0x14f590 PedestrianClass::residentAreaDependantRadius
float PedestrianClass::residentAreaDependantRadius() {
	return 1.0f;
}

// 0x14f5a0 PedestrianClass::progressToNextRouteSegment
void PedestrianClass::progressToNextRouteSegment() {
	this->m_rLaneParameter = this->m_CPedestrianRoute.incrementRoutePath();
}

// 0x14f5d0 PedestrianClass::SetCurrentJourneySegmentParameter
void PedestrianClass::SetCurrentJourneySegmentParameter(MAreal rParamater) {
	this->m_rLaneParameter = rParamater;
}

// 0x14f5d8 PedestrianClass::GetCurrentJourneySegmentParameter
MAreal PedestrianClass::GetCurrentJourneySegmentParameter() {
	return this->m_rLaneParameter;
}
