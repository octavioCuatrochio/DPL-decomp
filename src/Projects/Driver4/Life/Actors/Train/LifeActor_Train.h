// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/Train/LifeActor_Train.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Train/LifeActor_Train.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a2708 CLifeActor_Train::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_Train::CreateInstance() {
  return CAutoPtr_ISpoolableMissionObject_int_{(decltype(CAutoPtr_ISpoolableMissionObject_int_::m_pPointer))((ISpoolableMissionObject *)0x0)};
}

// 0x3a2710 CLifeActor_Train::GetUID
uint64 CLifeActor_Train::GetUID() {
  return this->m_uid;
}

// 0x3a2718 CLifeActor_Train::hamsterFactoryType
EFactoryType CLifeActor_Train::hamsterFactoryType() {
  return EFactoryType_LifeActor_Train;
}

// 0x3a2720 CLifeActor_Train::GetPosition
struct MAv4 CLifeActor_Train::GetPosition() {
  return AP_VEC<MAv4>((this->m_TrainToWorld).m_Matrix.col[3]);
}

// 0x3a2728 CLifeActor_Train::Render
void CLifeActor_Train::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
  return;
}

