// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Overlays/DistanceOverlay.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/DistanceOverlay.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f53d8 CDistanceOverlay::Update
void CDistanceOverlay::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// int val1;
	// MAreal result;
  CAutoPtr_ILifeActor_int_ piActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  MAv4 MVar1;
  MAv4 MVar2;
  float fVar3;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  if (((this->m_pText != (SGameOverlayText *)0x0) && (piActor.m_pPointer = this->m_piActor[0].m_pPointer, piActor.m_pPointer != (ILifeActor *)0x0)) && (this->m_piActor[1].m_pPointer != (ILifeActor *)0x0)) {
    MVar1 = this->GetPosition(piActor);
    MVar2 = this->GetPosition(CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))(this->m_piActor[1].m_pPointer)});
    fStack_20 = AP_F4(MVar1.m_Vector)[0];
    fStack_1c = AP_F4(MVar1.m_Vector)[1];
    fStack_18 = AP_F4(MVar1.m_Vector)[2];
    fStack_14 = AP_F4(MVar1.m_Vector)[3];
    fStack_20 = fStack_20 - AP_F4(MVar2.m_Vector)[0];
    fStack_1c = fStack_1c - AP_F4(MVar2.m_Vector)[1];
    fStack_18 = fStack_18 - AP_F4(MVar2.m_Vector)[2];
    fStack_14 = fStack_14 - AP_F4(MVar2.m_Vector)[3];
    fVar3 = SQRT(fStack_20 * fStack_20 + fStack_1c * fStack_1c + fStack_18 * fStack_18 + fStack_14 * fStack_14);
    this->m_fValue = fVar3;
    this->m_pText->args[1] = (int)(fVar3);
    this->m_pText->args[2] = (int)((fVar3 - (float)(int)(fVar3)) * 100.0f);
  }
  return;
}

// 0x1f54a0 CDistanceOverlay::CDistanceOverlay
CDistanceOverlay::CDistanceOverlay() {
  bool bVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_pText = nullptr;
  this->m_piActor[0].m_pPointer = nullptr;
  this->m_piActor[1].m_pPointer = nullptr;
  this->m_fValue = 0.0f;
}

// 0x1f54e0 CDistanceOverlay::Initialise
void CDistanceOverlay::Initialise(struct COverlays *pcOverlays, EOverlayID textID) {
	struct SGameOverlayText *text = pcOverlays->GetOverlayText(textID);
	this->m_pText = text;
	if (text != nullptr) {
		// args[0] is a printf-style %s argument: the PS2 stores the address of "" in the int slot
		text->args[0] = (int)(intptr_t)"";
	}
}

// 0x1f5528 CDistanceOverlay::Release
void CDistanceOverlay::Release() {
  this->m_fValue = 0.0f;
  this->m_pText = nullptr;
  this->m_piActor[0].m_pPointer = nullptr;
  this->m_piActor[1].m_pPointer = nullptr;
  return;
}

// 0x1f5540 CDistanceOverlay::Activate
void CDistanceOverlay::Activate(struct CAutoPtr_ILifeActor_int_ piActor1, struct CAutoPtr_ILifeActor_int_ piActor2) {
  this->m_piActor[0].m_pPointer = piActor1.m_pPointer;
  this->m_piActor[1].m_pPointer = piActor2.m_pPointer;
  this->Update();
  return;
}

// 0x1f5568 CDistanceOverlay::Deactivate
void CDistanceOverlay::Deactivate() {
  this->m_piActor[1].m_pPointer = nullptr;
  this->m_piActor[0].m_pPointer = nullptr;
  return;
}

// 0x1f5578 CDistanceOverlay::SetValue
void CDistanceOverlay::SetValue(int32 iVal) {
	// locals in the PS2 build (incl. inlined callees):
	// int val1;
  float aBS;
  
  aBS = ABS((float)iVal * 0.01f);
  this->m_fValue = aBS;
  if (this->m_pText != nullptr) {
    this->m_pText->args[1] = (int)(aBS);
    this->m_pText->args[2] = (int)((aBS - (float)(int)(aBS)) * 100.0f);
  }
  return;
}

// 0x1f55e0 CDistanceOverlay::GetValue
float CDistanceOverlay::GetValue() {
  return this->m_fValue;
}

// 0x1f55e8 CDistanceOverlay::GetPosition
struct MAv4 CDistanceOverlay::GetPosition(struct CAutoPtr_ILifeActor_int_ piActor) {
	// PS2: query the actor for interface 5 (virtual QueryInterface), then the IGetPosition sub-object
	// (the PS2 "result - 4" is a derived-from-base cast here) and call its GetPosition()
	struct CAutoPtr_IQueryActorInterface_int_ query = piActor.m_pPointer->QueryInterface((EActorInterface)5);
	struct QueryGameInterface_IGetPosition_ *piPos = static_cast<struct QueryGameInterface_IGetPosition_ *>(query.m_pPointer);
	return piPos->GetPosition();
}

