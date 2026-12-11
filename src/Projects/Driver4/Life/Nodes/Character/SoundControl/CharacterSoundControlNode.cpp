// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/SoundControl/CharacterSoundControlNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/SoundControl/CharacterSoundControlNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b1fd0 Life::Node::Character::SoundControl::Class::~Class
Life__Node__Character__SoundControl__Class::~Life__Node__Character__SoundControl__Class() {

  this->OnDisable();

  return;
}

// 0x1b2018 Life::Node::Character::SoundControl::Class::OnInitialise
void Life__Node__Character__SoundControl__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int activity;
  int activity;
  
  activity = 1;
  ((CLifePropertyStream *)(propertyStreamPtr.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", activity);
  this->m_activity = (Enum__244_9643)((uint)(activity != 1));
  return;
}

// 0x1b2068 Life::Node::Character::SoundControl::Class::OnEnable
void Life__Node__Character__SoundControl__Class::OnEnable(bool &returnEnabled, eNodeFireWire &returnWireToFire) {
  long isEnabled;
  
  returnWireToFire = eWire_None;
  isEnabled = (this)->IsEnabled();
  if (isEnabled == 0) {
    if (this->m_activity == enable) {
      ((CCharacterSoundManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager]))->EnableCharacterSounds(true);
      returnWireToFire = eWire_Success;
    }
    else {
      ((CCharacterSoundManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager]))->EnableCharacterSounds(false);
      returnWireToFire = eWire_Success;
    }
    returnEnabled = true;
  }
  return;
}

// 0x1b2100 Life::Node::Character::SoundControl::Class::OnDisable
void Life__Node__Character__SoundControl__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b2128 Life::Node::Character::SoundControl::Class::OnUpdate
int Life__Node__Character__SoundControl__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	auto *param_2 = &unused0;
  returnWireToFire = eWire_None;
  return 0x78;
}

