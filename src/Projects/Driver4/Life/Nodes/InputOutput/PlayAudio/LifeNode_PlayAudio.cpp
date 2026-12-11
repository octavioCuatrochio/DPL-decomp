// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/PlayAudio/LifeNode_PlayAudio.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/PlayAudio/LifeNode_PlayAudio.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x1bb978 CLifeNode_PlayAudio::OnUpdate
int CLifeNode_PlayAudio::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct QueryGameInterface_IGetPosition_ *result;
	// uint128_t t1;
	// uint128_t t2;
	if (!m_cChannel.m_bRequest) {
		enabled = false;
		wireToFire = eWire_Success;
		return 1;
	}
	m_cChannel.Step();
	if (!m_cChannel.m_bPlaying) {
		if (m_cChannel.IsBankPresent()) {
			PlaySound();
		} else {
			float elapsed = (float)(int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f - m_fActivationTime;
			if (m_fTimeout <= elapsed) {
				enabled = false;
				wireToFire = eWire_Success;
			}
		}
	}
	if (m_b3DSound == 1) {
		CAutoPtr_IQueryActorInterface_int_ qMoving = m_pActor.m_pPointer->QueryInterface(EActorInterface_MovingObject);
		QueryGameInterface_IMovingObject_ *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(qMoving.m_pPointer);
		if (piMovingObject != nullptr) {
			IMovingObject *moving = static_cast<IMovingObject *>(piMovingObject);
			m_v4Position = moving->GetPosition();
			m_v4Velocity = moving->GetVelocity();
		} else {
			CAutoPtr_IQueryActorInterface_int_ qPos = m_pActor.m_pPointer->QueryInterface(EActorInterface_GetPosition);
			QueryGameInterface_IGetPosition_ *piGetPosition = static_cast<QueryGameInterface_IGetPosition_ *>(qPos.m_pPointer);
			if (piGetPosition != nullptr) {
				m_v4Position = static_cast<IGetPosition *>(piGetPosition)->GetPosition();
				float v[4] = {0.0f, 0.0f, 0.0f, 1.0f};
				memcpy(&m_v4Velocity, v, 16);
			}
		}
		m_cChannel.m_position = m_v4Position;
		m_cChannel.m_velocity = m_v4Velocity;
	}
	return 1;
}

// 0x1bbb38 CLifeNode_PlayAudio::PlaySound
void CLifeNode_PlayAudio::PlaySound() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// uint128_t t1;
	// uint128_t t2;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct QueryGameInterface_IGetPosition_ *result;
	if (m_b3DSound == 1) {
		float unit[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&m_v4Position, unit, 16);
		memcpy(&m_v4Velocity, unit, 16);
		CAutoPtr_IQueryActorInterface_int_ qMoving = m_pActor.m_pPointer->QueryInterface(EActorInterface_MovingObject);
		QueryGameInterface_IMovingObject_ *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(qMoving.m_pPointer);
		if (piMovingObject != nullptr) {
			IMovingObject *moving = static_cast<IMovingObject *>(piMovingObject);
			m_v4Position = moving->GetPosition();
			m_v4Velocity = moving->GetVelocity();
		} else {
			CAutoPtr_IQueryActorInterface_int_ qPos = m_pActor.m_pPointer->QueryInterface(EActorInterface_GetPosition);
			QueryGameInterface_IGetPosition_ *piGetPosition = static_cast<QueryGameInterface_IGetPosition_ *>(qPos.m_pPointer);
			if (piGetPosition != nullptr) {
				m_v4Position = static_cast<IGetPosition *>(piGetPosition)->GetPosition();
				memcpy(&m_v4Velocity, unit, 16);
			}
		}
		m_cChannel.Trigger3D(m_audioClip.iSampleID, m_fVolume, m_v4Position, m_v4Velocity);
	} else if ((m_flags & 0x20000) != 0) {
		m_cChannel.TriggerVocal(m_audioClip.iSampleID, m_fVolume);
	} else {
		m_cChannel.Trigger2D(m_audioClip.iSampleID, m_fVolume);
	}
	if ((m_flags & 0x20000) != 0) {
		if (((SpooledSoundManager *)_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager])->ActivateSubtitle(m_audioClip.iBankID, m_audioClip.iSampleID)) {
			((CUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"start_subs", CAutoPtr_IUserCommand_int_{nullptr});
		}
	}
}

// 0x1bbce8 CLifeNode_PlayAudio::Render
void CLifeNode_PlayAudio::Render(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs fs;
	// uint128_t t2;
	// uint128_t t1;
	if ((m_flags & 0x10000) == 0) return;
	if (((CDebugOptions *)_7hamster_g_aSingletons[ESingletonType_DebugOptions])->GetNamedOptionValueI32((char *)"Show Audio Node Info") == 0) return;
	CFontManager *fontManager = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	FontSpecs fs;
	memset(&fs, 0, sizeof(fs));
	float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
	memcpy(&fs.colour, white, 16);
	fs.y = 0.1f;
	fs.w = 0.8f;
	fs.x = 0.1f;
	fs.xScale = 1.0f;
	fs.yScale = 1.0f;
	fs.fontType = (RI_HFONT)0;
	fs.textType = (RI_HTEXT)0;
	fs.justify = (EJustify)0;
	fs.flags = 0;
	fs.spacing = 0.0f;
	if (m_cChannel.IsBankPresent()) {
		float green[4] = {0.0f, 1.0f, 0.0f, 1.0f};
		memcpy(&fs.colour, green, 16);
		fontManager->DebugPrint(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fs, (char *)"Sample bank loaded");
	} else {
		float red[4] = {1.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&fs.colour, red, 16);
		fontManager->DebugPrint(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fs, (char *)"Waiting for sample bank");
	}
	fs.y = fs.y + 0.1f;
	if (!m_cChannel.m_bPlaying) {
		float red[4] = {1.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&fs.colour, red, 16);
		fontManager->DebugPrint(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fs, (char *)"Not playing");
	} else {
		float green[4] = {0.0f, 1.0f, 0.0f, 1.0f};
		memcpy(&fs.colour, green, 16);
		fontManager->DebugPrint(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fs, (char *)"Playing");
	}
}

// 0x1bbf40 CLifeNode_PlayAudio::~CLifeNode_PlayAudio
CLifeNode_PlayAudio::~CLifeNode_PlayAudio() {
                    /* end of inlined section */

  this->OnDisable();

  return;
}

// 0x1bbf98 CLifeNode_PlayAudio::OnInitialise
void CLifeNode_PlayAudio::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  ILifeActor *pIVar1;
  
  (this->m_pActor).m_pPointer = (ILifeActor *)0x0;
  this->m_flags = 0;
  this->m_fVolume = 1.0f;
  (this->m_audioClip).iSampleID = -1;
  (this->m_audioClip).iBankID = -1;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetAudioClip((char *)"Audio", this->m_audioClip)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetOptionalActor((char *)"Actor", this->m_pActor);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Volume", this->m_fVolume);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Load on Demand Timeout", this->m_fTimeout);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", this->m_flags);
  pIVar1 = (this->m_pActor).m_pPointer;
  this->m_fTimeout = 3.0f;
  if (pIVar1 == (ILifeActor *)0x0) {
    this->m_b3DSound = false;
  }
  else {
    this->m_b3DSound = true;
  }
  return;
}

// 0x1bc088 CLifeNode_PlayAudio::OnEnable
void CLifeNode_PlayAudio::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_PlayAudio *pToCopy;
	// struct CLifeNode_PlayAudio *from;
	// struct CLifeNode_PlayAudio *p;
	// struct ILifeEntity *from;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bVar1;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    ((COneTimeSpooledSound *)(&this->m_cChannel))->COneTimeSpooledSound::RequestBank((this->m_audioClip).iBankID);
    this->m_fActivationTime = (float)((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame * 0.008333334f;
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::RegisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)})
    ;
  }
  return;
}

// 0x1bc108 CLifeNode_PlayAudio::OnDisable
void CLifeNode_PlayAudio::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_PlayAudio *pToCopy;
	// struct CLifeNode_PlayAudio *from;
	// struct CLifeNode_PlayAudio *p;
	// struct ILifeEntity *from;
  bool bVar1;
  
  bVar1 = (this)->IsEnabled();
  if (bVar1) {
    this->StopSound();
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
  }
  return;
}

// 0x1bc160 CLifeNode_PlayAudio::StopSound
void CLifeNode_PlayAudio::StopSound() {
  ((COneTimeSpooledSound *)(&this->m_cChannel))->Stop();
  ((SpooledSoundManager *)(_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager]))->DeactivateSubtitle((this->m_audioClip).iBankID, (this->m_audioClip).iSampleID)
  ;
  return;
}

