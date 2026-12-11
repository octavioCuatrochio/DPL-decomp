// STATUS: PORTED. Tester gap: Update 0x1995f8 / PlaySound 0x199998 differ only on SetCallback arg2 = this pointer passed as int (PS2 0x101.. vs host pointer truncated)
// bucket: manual   PS2 file: Projects/Driver4/Life/Actors/AmbientAudio/LifeActor_AmbientAudio.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/AmbientAudio/LifeActor_AmbientAudio.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <math.h>

// 0x1995f8 CLifeActor_AmbientAudio::Update
int CLifeActor_AmbientAudio::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// int sleep;
	// struct MAv4 v4PlayerPos;
	// float dx;
	// float dz;
	// float fDistance;
	// MAreal x;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	int sleep = 1;
	IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
	if (pPlayer != nullptr) {
		MAv4 v4PlayerPos = pPlayer->GetPosition();
		float *player = AP_F4(v4PlayerPos);
		float dx = vu0_t((double)AP_F4(this->m_matrix.m_Matrix.col[3])[0] - (double)player[0]);
		float dz = vu0_t((double)AP_F4(this->m_matrix.m_Matrix.col[3])[2] - (double)player[2]);
		// VU0: (dx, 0, dz, 1) squared, summed x += y, += z, += w
		float sum = vu0_add(vu0_mul(dx, dx), vu0_mul(0.0f, 0.0f));
		sum = vu0_add(sum, vu0_mul(dz, dz));
		sum = vu0_add(sum, vu0_mul(1.0f, 1.0f));
		float fDistance = sqrtf(fabsf(sum)) - this->m_fullVolumeRadius;  // PS2 FPU: sqrt of a negative gives sqrt(|x|)
		bool bInside = fDistance < this->m_fadeOutRadius;
		if (bInside) {
			if (this->m_bInside == false && this->m_piChannel.m_pPointer == nullptr) {
				this->PlaySound();
			}
			CSoundChannel *pChannel = this->m_piChannel.m_pPointer;
			if (pChannel != nullptr) {
				if (fDistance <= 0.0f) {
					pChannel->SetVolume(1.0f);
				} else {
					pChannel->SetVolume(1.0f - fDistance / this->m_fadeOutRadius);
				}
			}
			this->m_bInside = bInside;
		} else {
			if (this->m_bInside == true) {
				this->StopSound();
			}
			float d = fDistance - this->m_fadeOutRadius;
			int iDelta = (d >= 2147483648.0f) ? 0x7fffffff : (d <= -2147483648.0f) ? (int)0x80000000 : (int)d;
			sleep = iDelta + 1;
			if (!(sleep < 0x79)) {
				sleep = 0x78;
			}
			this->m_bInside = bInside;
		}
	}
	return sleep;
}

// 0x1997e0 CLifeActor_AmbientAudio::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_AmbientAudio::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	// struct CLifeActor_AmbientAudio *pToCopy;
	// struct CLifeActor_AmbientAudio *from;
	// struct CLifeActor_AmbientAudio *p;
	// struct ILifeActor *from;
	this->m_uid = uid;
	this->m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	int flags = 0;
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", this->m_matrix);
	propertyStream.m_pPointer->GetAudioClip((char *)"Audio", this->m_audioClip);
	propertyStream.m_pPointer->GetScalar((char *)"Full Volume Radius", this->m_fullVolumeRadius);
	propertyStream.m_pPointer->GetScalar((char *)"Fade Out Radius", this->m_fadeOutRadius);
	propertyStream.m_pPointer->GetFlags((char *)"Flags", flags);
	this->m_bCreated = false;
	this->m_bInside = false;
	if ((flags & 1) != 0) {
		this->Create();
	}
	return CAutoPtr_ILifeActor_int_{static_cast<ILifeActor *>(this)};
}

// 0x1998a8 CLifeActor_AmbientAudio::Create
bool CLifeActor_AmbientAudio::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_AmbientAudio *pToCopy;
	// struct CLifeActor_AmbientAudio *from;
	// struct CLifeActor_AmbientAudio *p;
  char cVar1;
  CAutoPtr_ILifeEntity_int_ entity;
  
  cVar1 = this->m_bCreated;
  if ((bool)cVar1 == false) {
    this->m_bCreated = true;
    entity.m_pPointer = (ILifeEntity *)this;
    if (this == nullptr) {
      entity.m_pPointer = nullptr;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->RegisterUpdate(entity);
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Ambient Audio", (char *)"Enable");
    cVar1 = this->m_bCreated;
  }
  return (bool)cVar1;
}

// 0x199918 CLifeActor_AmbientAudio::Delete
void CLifeActor_AmbientAudio::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_AmbientAudio *pToCopy;
	// struct CLifeActor_AmbientAudio *from;
	// struct CLifeActor_AmbientAudio *p;
  CAutoPtr_ILifeEntity_int_ entity;
  
  if (this->m_bCreated != false) {
    this->StopSound();
    entity.m_pPointer = (ILifeEntity *)this;
    if (this == nullptr) {
      entity.m_pPointer = nullptr;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->UnregisterUpdate(entity);
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Ambient Audio", (char *)"Disable");
  }
  return;
}

// 0x199980 CLifeActor_AmbientAudio::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_AmbientAudio::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x199988 CLifeActor_AmbientAudio::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_AmbientAudio::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x199990 CLifeActor_AmbientAudio::Render
void CLifeActor_AmbientAudio::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
  return;
}

// 0x199998 CLifeActor_AmbientAudio::PlaySound
void CLifeActor_AmbientAudio::PlaySound() {
	if (this->m_piChannel.m_pPointer == nullptr) {
		this->m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get2DChannel(this->m_audioClip.iBankID, this->m_audioClip.iSampleID).m_pPointer;
		if (this->m_piChannel.m_pPointer != nullptr) {
			this->m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CLifeActor_AmbientAudio::SoundCallback, (int)(intptr_t)this);
			this->m_piChannel.m_pPointer->Play(1.0f, 0.0f);
		}
	}
}

// 0x199a08 CLifeActor_AmbientAudio::StopSound
void CLifeActor_AmbientAudio::StopSound() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_piChannel).m_pPointer = nullptr;
  }
  return;
}

// 0x199a40 CLifeActor_AmbientAudio::SoundCallback
void CLifeActor_AmbientAudio::SoundCallback(ESoundCallbackCause cause, int param) {
	if (cause == CAUSE_ENDOFSAMPLE && param != 0) {
		((CLifeActor_AmbientAudio *)(uintptr_t)(uint32_t)param)->m_piChannel.m_pPointer = nullptr;
	}
}

