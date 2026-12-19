// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x2ad648 0x2ad8c0 0x2adb28 0x2adc38 0x2adec8 0x2ae0c8 0x2ae210 0x2ae358 0x2ae458 0x2ae5a0 0x2b09e0 0x2b0ab8 0x2b0ba0 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/SoundPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/SoundPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// inlined channel search shared by Get2DChannel / Get3DChannel / GetMusicChannel:
// a free channel (m_flags == 0), else the lowest-priority one that may be stolen
static CSoundChannel *findAndAllocate(CSound *snd, int bank, int sample, EChannelMode mode) {
	if (snd->m_bInitialised == false || (uint32)bank >= 0x160) {
		return nullptr;
	}
	if (!((uint32)sample < snd->m_banks[bank].nSamples)) {
		return nullptr;
	}
	uint8 prio = snd->m_banks[bank].samples[sample].prio;
	int best = -1;
	for (int i = 1; i < 0x96; i++) {
		CSoundChannel &ch = snd->m_cnl[i];
		if (ch.m_bNoYield != false) {
			continue;
		}
		if (ch.m_flags == 0) {
			best = i;
			break;
		}
		if (ch.m_time != 0xfffff && ((ch.m_flags >> 10) & 1) == 0 && ch.m_priority < prio) {
			prio = ch.m_priority;
			best = i;
		}
	}
	if (best == -1) {
		return nullptr;
	}
	if (!snd->m_cnl[best].Allocate(mode, bank, sample)) {
		return nullptr;
	}
	return &snd->m_cnl[best];
}

// cvt.w.s: truncating, saturating
static int sndCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f || f != f) return (int)0x80000000u;
	return (int)f;
}

// 0x2ad648 CSound::CSound
CSound::CSound() {
	// ITimeFrame link: empty ring
	this->m_next = (decltype(this->m_next))&this->m_next;
	this->m_prev = (decltype(this->m_prev))&this->m_next;
	this->m_fVolumeFactor.decStep = 1.0f;
	this->m_fVolumeFactor.target = 0.0f;
	this->m_fVolumeFactor.value = 0.0f;
	this->m_fVolumeFactor.incStep = 1.0f;
	for (int i = 0; i < 48; i++) {
		this->m_cnlstat[i].pChannel = nullptr;
		this->m_cnlstat[i].flags = 0;
		this->m_cnlstat[i].uPriority = 0;
	}
	// inlined CSoundChannel constructor
	for (int i = 0; i < 150; i++) {
		CSoundChannel &ch = this->m_cnl[i];
		ch.m_proxyVol.target = 0.0f;
		ch.m_proxyVol.value = 0.0f;
		ch.m_proxyVol.incStep = 1.0f;
		ch.m_proxyVol.decStep = 1.0f;
		ch.m_id = 0xff;
		ch.m_id2 = 0xff;
		ch.m_pSnd = nullptr;
		ch.m_pCallback = nullptr;
	}
	// inlined CCmdPacket constructor
	for (int i = 0; i < 2; i++) {
		this->m_cCmdPacket.m_sdb[i].pBuffer = (int32 *)memalign_dbg(0x40, 0x800, (char *)"z:/Projects/Hamster/02.28_D4/Hamster/AudioVideo/Sound/PS2/Cmd.h", 0x10);
		this->m_cCmdPacket.m_sdb[i].bufferPos = 0;
		this->m_cCmdPacket.m_sdb[i].cmdCount = 0;
	}
	this->m_cCmdPacket.m_bInitialised = false;
	this->m_cCmdPacket.m_pRPCClient = nullptr;
	this->m_cCmdPacket.m_pSoundStatus[0] = nullptr;
	this->m_cCmdPacket.m_pSoundStatus[1] = nullptr;
	this->m_bInitialised = false;
}

// 0x2ad7a0 CSound::~CSound
CSound::~CSound() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// inlined ~CCmdPacket: free the two command buffers (reverse order); the m_cnl[] destructors run as member destructors.
	free_dbg(this->m_cCmdPacket.m_sdb[1].pBuffer);
	free_dbg(this->m_cCmdPacket.m_sdb[0].pBuffer);
	// inlined ~ITimeFrame (chain unlink) at the end of the PS2 body: the ported base destructor does it after this body
}

// 0x2ad8c0 CSound::Initialise
bool CSound::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CRPCClient *pRPC;
	// uint128_t t1;
	// uint128_t t2;
	// uint i;
	// struct CSound *pObj;
  bool bVar1;
  CRPCClient *pRPC;
  int iVar3;
  int8 *piVar4;
  ESoundMode EVar5;
  bool *pbVar6;
  uint uVar7;
  
  pRPC = ((CRPCManager *)(&g_cRPCManager))->CRPCManager::GetClient(0x27f81031);
  this->m_pRPCClient = pRPC;
  ((CRPCClient *)(pRPC))->CRPCClient::WaitForCompletion();
  iVar3 = ((CRPCClient *)(pRPC))->CRPCClient::SendIt(eRPC_WAIT, 0, 0, 0, 0, 0);
  if (iVar3 == 0) {
    bVar1 = false;
  }
  else {
    if (((this->m_cCmdPacket).m_bInitialised == false) && (this->m_pRPCClient != (CRPCClient *)0x0))
    {
      (this->m_cCmdPacket).m_pRPCClient = this->m_pRPCClient;
      (this->m_cCmdPacket).m_index = 0;
      (this->m_cCmdPacket).m_sdb[0].cmdCount = 0;
      (this->m_cCmdPacket).m_sdb[0].bufferPos = 2;
      piVar4 = (int8 *)(memalign_dbg(0x40,0xc0,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/cmd.cpp",0x2f));
      (this->m_cCmdPacket).m_pSoundStatus[0] = piVar4;
      if (piVar4 != (int8 *)0x0) {
        piVar4 = (int8 *)(memalign_dbg(0x40,0xc0,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/cmd.cpp",0x32));
        (this->m_cCmdPacket).m_pSoundStatus[1] = piVar4;
        if (piVar4 != (int8 *)0x0) {
          (this->m_cCmdPacket).m_bInitialised = true;
        }
      }
    }
    pRPC = this->m_pRPCClient;
    ((CRPCClient *)(pRPC))->CRPCClient::WaitForCompletion();
    ((CRPCClient *)(pRPC))->CRPCClient::SendIt(eRPC_NOWAIT, 0x2000000, 0, 0, 0, 0xc0);
    EVar5 = ((CSystemConfig *)(_7hamster_g_aSingletons[8]))->GetSoundMode();
    this->m_eOutputMode = EVar5;
    this->m_tscale = 1.0f;
    this->m_nextID = 0;
    AP_F4((this->m_cameraVelocity).m_Vector)[0] = 0.0f;
    AP_F4((this->m_cameraVelocity).m_Vector)[1] = 0.0f;
    AP_F4((this->m_cameraVelocity).m_Vector)[2] = 0.0f;
    AP_F4((this->m_cameraVelocity).m_Vector)[3] = 1.0f;
    AP_F4((this->m_cameraPosition).m_Vector)[0] = 0.0f;
    AP_F4((this->m_cameraPosition).m_Vector)[1] = 0.0f;
    AP_F4((this->m_cameraPosition).m_Vector)[2] = 0.0f;
    AP_F4((this->m_cameraPosition).m_Vector)[3] = 1.0f;
    this->m_cameraVelocityDelay = 0;
    this->m_bInitialised = true;
    this->m_cameraAngle = 0.0f;
    memset(this->m_banks, 0, sizeof(this->m_banks)); // PS2: 0xb580 bytes = all 352 banks
    (this->m_fVolumeFactor).target = 1.0f;
    (this->m_fVolumeFactor).value = 1.0f;
    (this->m_fVolumeFactor).incStep = 0.025f;
    (this->m_fVolumeFactor).decStep = 0.25f;
    this->SetVolume(SoundSource_SOUNDFX, 1.0f);
    this->SetVolume(SoundSource_VOCALS, 1.0f);
    this->SetVolume(SoundSource_MUSIC, 1.0f);
    this->SetVolume(SoundSource_MASTER, 1.0f);
    for (uVar7 = 0; uVar7 < 0x96; uVar7++) {
      this->m_cnl[uVar7].m_pSnd = this;
      this->m_cnl[uVar7].m_bNoYield = uVar7 == 0; // channel 0 is reserved
      this->m_cnl[uVar7].m_flags = 0;
    }
    this->m_cnlstat[0x2d].flags = 0x80;
    ((CLoop *)(_7hamster_g_aSingletons[0xe]))->CLoop::AddTimeFrame((ITimeFrame *)this, 50.0f);
    bVar1 = true;
  }
  return bVar1;
}

// 0x2adb28 CSound::SetCameraMatrix
void CSound::SetCameraMatrix(struct MAm4 *pCameraMatrix, struct MAv4 *pCameraVelocity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 tmp;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
  float x;
  float y;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  MAreal maATan22;
  
  if (this->m_bInitialised != false) {
    if (pCameraMatrix == nullptr) {
      AP_SET4((this->m_cameraPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
      AP_SET4((this->m_cameraVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
      this->m_cameraAngle = 0.0f;
    }
    else {
      x = AP_F4((pCameraMatrix->m_Matrix).col[2])[0];
      y = AP_F4((pCameraMatrix->m_Matrix).col[2])[2];
      if (this->m_cameraVelocityDelay == 0) {
        if (pCameraVelocity == nullptr) {
          fVar4 = 1.0f;
          fVar3 = 0.0f;
          fVar1 = 0.0f;
          fVar2 = 0.0f;
        }
        else {
          fVar1 = AP_F4(pCameraVelocity->m_Vector)[0];
          fVar2 = AP_F4(pCameraVelocity->m_Vector)[1];
          fVar3 = AP_F4(pCameraVelocity->m_Vector)[2];
          fVar4 = AP_F4(pCameraVelocity->m_Vector)[3];
        }
        AP_SET4((this->m_cameraVelocity).m_Vector, fVar1, fVar2, fVar3, fVar4);
      }
      else {
        this->m_cameraVelocityDelay = this->m_cameraVelocityDelay + -1;
      }
      fVar3 = AP_F4((pCameraMatrix->m_Matrix).col[3])[1];
      fVar4 = AP_F4((pCameraMatrix->m_Matrix).col[3])[2];
      fVar1 = AP_F4((pCameraMatrix->m_Matrix).col[3])[3];
      AP_SET4((this->m_cameraPosition).m_Vector, AP_F4((pCameraMatrix->m_Matrix).col[3])[0], fVar3, fVar4, fVar1);
      if ((0.0001f <= ABS(x)) || (0.0001f <= ABS(y))) {
        maATan22 = maATan2(y,x);
        this->m_cameraAngle = maATan22;
      }
      else {
        this->m_cameraAngle = 0.0f;
      }
    }
  }
  return;
}

// 0x2adc38 CSound::Step
void CSound::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int8 *pData;
	// bool volOverride;
	// int i;
  uint8 uVar1;
  bool volOverride;
  char cVar3;
  int8 *piVar4;
  uint8 *puVar5;
  CCmdPacket *pCVar6;
  ChannelStatus *pCVar7;
  uint32 *puVar8;
  CSoundChannel *this_00;
  int iVar9;
  int iVar10;
  float fVar11;
  float fVar12;
  
  if (this->m_bInitialised == false) {
    return;
  }
  piVar4 = ((CCmdPacket *)(&this->m_cCmdPacket))->CCmdPacket::Step();
  if (piVar4 == (int8 *)0x0) {
    fVar11 = (this->m_fVolumeFactor).value;
  }
  else {
    // per hardware voice status byte from the IOP: 0 = voice idle, -2 = voice unavailable
    for (iVar10 = 0; iVar10 < 0x30; iVar10++) {
      pCVar7 = &this->m_cnlstat[iVar10];
      cVar3 = piVar4[iVar10];
      if (cVar3 == '\0' && pCVar7->pChannel != (CSoundChannel *)0x0) {
        if (iVar10 != 0x2d) {
          pCVar7->flags = pCVar7->flags & 0x7f;
        }
        uVar1 = pCVar7->delayCount;
        if (uVar1 == '\0') {
          pCVar7->pChannel->LostHWChannel();
          pCVar7->pChannel = (CSoundChannel *)0x0;
        }
        else {
          pCVar7->delayCount = uVar1 - 1;
        }
      }
      else if (piVar4[iVar10] == -2) {
        pCVar7->flags = 0x80;
      }
    }
    fVar11 = (this->m_fVolumeFactor).value;
  }
  fVar12 = (this->m_fVolumeFactor).target;
  if (fVar11 < fVar12) {
    fVar11 = fVar11 + (this->m_fVolumeFactor).incStep;
    volOverride = fVar12 < fVar11;
    (this->m_fVolumeFactor).value = fVar11;
  }
  else {
    if (fVar11 <= fVar12) goto LAB_002add84;
    fVar11 = fVar11 - (this->m_fVolumeFactor).decStep;
    volOverride = fVar11 < fVar12;
    (this->m_fVolumeFactor).value = fVar11;
  }
  if (volOverride) {
    (this->m_fVolumeFactor).value = fVar12;
  }
LAB_002add84:
  pCVar6 = &this->m_cCmdPacket;
  volOverride = false;
  iVar10 = 0;
  // the four output volumes (asm 0x2add84): cvt.w(m_volumes[k] (* the volume factor for 0 and 2) * 16383; constant 0x467ffc00 at asm 0x2add8c)
  ((CCmdPacket *)(pCVar6))->CCmdPacket::AddCommand(0xc020000, sndCvtW(this->m_volumes[0] * (this->m_fVolumeFactor).value * 16383.0f));
  ((CCmdPacket *)(pCVar6))->CCmdPacket::AddCommand(0xc020001, sndCvtW(this->m_volumes[1] * 16383.0f));
  ((CCmdPacket *)(pCVar6))->CCmdPacket::AddCommand(0xc020002, sndCvtW(this->m_volumes[2] * (this->m_fVolumeFactor).value * 16383.0f));
  ((CCmdPacket *)(pCVar6))->CCmdPacket::AddCommand(0xc020003, sndCvtW(this->m_volumes[3] * 16383.0f));
  for (iVar10 = 0; iVar10 < 0x96; iVar10++) {
    this_00 = &this->m_cnl[iVar10];
    if (this_00->m_flags != 0) {
      this_00->Update();
      if ((this_00->m_flags & 2) != 0) {
        volOverride = true;
      }
    }
  }
                    /* inlined from z:/Projects/Hamster/02.28_D4/Hamster/AudioVideo/Sound/Common.h
                        */
                    /* end of inlined section */
  if (volOverride) {
    (this->m_fVolumeFactor).target = 0.5f;
  }
  else {
    (this->m_fVolumeFactor).target = 1.0f;
  }
  return;
}

// 0x2adec8 CSound::SetReverb
bool CSound::SetReverb(EReverbMode mode, float fDepth, float fDelay, float fFeedback) {
	// locals in the PS2 build (incl. inlined callees):
	// int depth;
	// int delay;
	// int feedback;
  uint64_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (this->m_bInitialised == false) {
    return false;
  }
  iVar2 = sndCvtW(fDepth * 16383.0f);   // cvt.w.s saturates (PS2)
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  else if (0x3fff < iVar2) {
    iVar2 = 0x3fff;
  }
  iVar3 = sndCvtW(fDelay * 127.0f);
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  else if (0x7f < iVar3) {
    iVar3 = 0x7f;
  }
  iVar4 = sndCvtW(fFeedback * 127.0f);
  if (iVar4 < 0) {
    iVar4 = 0;
  }
  else if (0x7f < iVar4) {
    iVar4 = 0x7f;
  }
  switch(mode) {
  case REVERB_Room_Room:
    uVar1 = 0xe030001;
    break;
  case REVERB_Room_Hallway:
    uVar1 = 0xe030005;
    break;
  case REVERB_Room_Auditorium:
  case REVERB_Factory_LargeRoom:
    uVar1 = 0xe030004;
    break;
  case REVERB_City_Alley:
    uVar1 = 0xe030007;
    goto LAB_002ae044;
  case REVERB_City_ParkingLot:
    uVar1 = 0xe030006;
    break;
  case REVERB_City_Streets:
    uVar1 = 0xe030008;
LAB_002ae044:
    ((CCmdPacket *)(&this->m_cCmdPacket))->CCmdPacket::AddCommand((int)uVar1, iVar2, iVar3, iVar4);   // depth, delay, feedback
    goto switchD_002adfa0_default;
  case REVERB_City_Subway:
  case REVERB_City_Underpass:
  case REVERB_Pipe_Sewer:
    ((CCmdPacket *)(&this->m_cCmdPacket))->CCmdPacket::AddCommand(0xe030009, iVar2, 0, 0);
    goto switchD_002adfa0_default;
  case REVERB_Factory_SmallRoom:
    uVar1 = 0xe030002;
    break;
  case REVERB_Factory_MediumRoom:
    uVar1 = 0xe030003;
    break;
  case REVERB_None:
  case REVERB_InCar_Racer:
  case REVERB_InCar_Sports:
  case REVERB_InCar_Luxury:
  case REVERB_Water_Underwater:
    uVar1 = 0xe030000;
    iVar2 = 0;
    break;
  default:
    goto switchD_002adfa0_default;
  }
  ((CCmdPacket *)(&this->m_cCmdPacket))->CCmdPacket::AddCommand((int)uVar1, iVar2, 0, 0);   // depth, delay 0, feedback 0
switchD_002adfa0_default:
  ((CCmdPacket *)(&this->m_cCmdPacket))->CCmdPacket::AddCommand(0xd010001);
  return true;
}

// 0x2ae0c8 CSound::Get2DChannel
struct CAutoPtr_ISound2D_int_ CSound::Get2DChannel(int bank, int sample) {
	// locals in the PS2 build (incl. inlined callees):
	// int lastCnl;
	// uint lastPri;
	// int i;
	// struct CSoundChannel *pToCopy;
	// struct CSoundChannel *from;
	// struct CSoundChannel *p;
	return CAutoPtr_ISound2D_int_{findAndAllocate(this, bank, sample, MODE_2D)};
}

// 0x2ae210 CSound::Get3DChannel
struct CAutoPtr_ISound3D_int_ CSound::Get3DChannel(int bank, int sample) {
	// locals in the PS2 build (incl. inlined callees):
	// int lastCnl;
	// uint lastPri;
	// int i;
	// struct CSoundChannel *pToCopy;
	// struct CSoundChannel *from;
	// struct CSoundChannel *p;
	return CAutoPtr_ISound3D_int_{findAndAllocate(this, bank, sample, MODE_3D)};
}

// 0x2ae358 CSound::GetVocalChannel
struct CAutoPtr_ISound2D_int_ CSound::GetVocalChannel(int bank, int sample, bool bStopExisting) {
  byte bVar1;
  bool bVar2;
  uint ch;
  CSoundChannel *this_00;
  
  if ((this->m_bInitialised != false) && ((uint)bank < 0x160)) {
    if (this->m_banks[bank].nSamples <= (uint)sample) {
      return CAutoPtr_ISound2D_int_{(decltype(CAutoPtr_ISound2D_int_::m_pPointer))((CSoundChannel *)0x0)};
    }
    this_00 = this->m_cnl;
    if (this->m_cnl[0].m_flags != 0) {
      if (!bStopExisting) {
        return CAutoPtr_ISound2D_int_{(decltype(CAutoPtr_ISound2D_int_::m_pPointer))((CSoundChannel *)0x0)};
      }
      ((CSoundChannel *)(this_00))->CSoundChannel::SendEvent(CAUSE_ENDOFSAMPLE);
      ch = (uint)this->m_cnl[0].m_id;
      if (ch == 0xff) {
        bVar1 = this->m_cnl[0].m_id2;
      }
      else {
        (this->m_cnl[0].m_pSnd)->CSound::ReleaseChannel(ch);
        this->m_cnl[0].m_id = 0xff;
        bVar1 = this->m_cnl[0].m_id2;
      }
      if (bVar1 == 0xff) {
        this->m_cnl[0].m_bIsAudible = false;
      }
      else {
        (this->m_cnl[0].m_pSnd)->CSound::ReleaseChannel((uint)bVar1);
        this->m_cnl[0].m_id2 = 0xff;
        this->m_cnl[0].m_bIsAudible = false;
      }
      this->m_cnl[0].m_flags = 0;
      this->m_cnl[0].m_pCallback = (SoundCallback)0x0;
    }
    bVar2 = ((CSoundChannel *)(this_00))->CSoundChannel::Allocate(MODE_VOCAL, bank, sample);
    if (bVar2) {
      return CAutoPtr_ISound2D_int_{(decltype(CAutoPtr_ISound2D_int_::m_pPointer))(this_00)};
    }
  }
  return CAutoPtr_ISound2D_int_{(decltype(CAutoPtr_ISound2D_int_::m_pPointer))((CSoundChannel *)0x0)};
}

// 0x2ae458 CSound::GetMusicChannel
struct CAutoPtr_ISound2D_int_ CSound::GetMusicChannel(int bank, int sample) {
	// locals in the PS2 build (incl. inlined callees):
	// int lastCnl;
	// uint lastPri;
	// int i;
	// struct CSoundChannel *pToCopy;
	// struct CSoundChannel *from;
	// struct CSoundChannel *p;
	return CAutoPtr_ISound2D_int_{findAndAllocate(this, bank, sample, MODE_MUSIC)};
}

// 0x2ae5a0 CSound::GetFreeChannel
int CSound::GetFreeChannel(struct CSoundChannel *pOwner, uint priority, bool looping) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int cnl;
	// uint lastpri;
	if (this->m_bInitialised == false) {
		return 0xff;
	}
	// a free hardware voice, else the lowest-priority one not delayed
	uint32 limit = priority;
	int best = -1;
	for (int i = 0; i < 0x30; i++) {
		struct ChannelStatus &st = this->m_cnlstat[i];
		if ((st.flags & 0x82) != 0) {
			continue;
		}
		if (st.pChannel == nullptr) {
			best = i;
			break;
		}
		if (st.delayCount == 0 && st.uPriority < limit) {
			limit = st.uPriority;
			best = i;
		}
	}
	if (best == -1) {
		return 0xff;
	}
	struct ChannelStatus &st = this->m_cnlstat[best];
	if (st.pChannel != nullptr) {
		st.pChannel->LostHWChannel();
	}
	st.pChannel = pOwner;
	st.flags = looping ? 1 : 0;
	st.delayCount = 2;
	st.uPriority = (uint16)priority;
	this->m_cCmdPacket.AddCommand(best | 0x1010000);
	return best;
}

// 0x2b06d0 CSound::Release
void CSound::Release() {
  CRPCClient *this_00;
  
                    /* end of inlined section */
  if (this->m_bInitialised != false) {
    ((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->RemoveTimeFrame((ITimeFrame *)this);
    this_00 = this->m_pRPCClient;
    this_00->WaitForCompletion();
    this_00->SendIt(eRPC_WAIT, 0, 0, 0, 0, 0);
    this->m_bInitialised = false;
    this->m_pRPCClient = nullptr;
  }
  return;
}

// 0x2b0748 CSound::SetMode
bool CSound::SetMode(ESoundMode mode) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int i;
  
  if (this->m_bInitialised == false) {
    return false;
  }
  this->m_eOutputMode = mode;
  // reset every channel's surround state
  for (i = 0; i < 0x96; i++) {
    CSoundChannel &ch = this->m_cnl[i];
    ch.m_negAng[0] = 0;
    ch.m_lastAng[0] = (short)0xfd66;
    ch.m_negAng[1] = 0;
    ch.m_lastAng[1] = (short)0xfd66;
    ch.m_lastSide = 0;
    ch.m_swapSide = 0;
  }
  return true;
}

// 0x2b07a0 CSound::SetTimeFactor
void CSound::SetTimeFactor(float factor) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  uint32 *puVar1;
  uint i;
  
  if (this->m_bInitialised != false) {
    this->m_tscale = factor;
    for (i = 0; i < 0x96; i++) {
      puVar1 = &this->m_cnl[i].m_flags;
      if ((*puVar1 & 0x800) != 0) {
        *puVar1 = *puVar1 | 0x200;
      }
    }
  }
  return;
}

// 0x2b07f0 CSound::GetVolume
float CSound::GetVolume(ESoundSource source) {
  if (this->m_bInitialised == false) {
    return 0.0f;
  }
  if (source == SoundSource_VOCALS) {
    return this->m_volumes[1];
  }
  if ((int)source < 2) {
    if (source == SoundSource_SOUNDFX) {
      return this->m_volumes[0];
    }
  }
  else {
    if (source == SoundSource_MUSIC) {
      return this->m_volumes[2];
    }
    if (source == SoundSource_MASTER) {
      return this->m_volumes[3];
    }
  }
  return 1.0f;
}

// 0x2b0870 CSound::SetVolume
bool CSound::SetVolume(ESoundSource source, float fVolume) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  uint32 *puVar1;
  uint i;
  
  if (this->m_bInitialised == false) {
    return false;
  }
  if (source == SoundSource_VOCALS) {
    this->m_volumes[1] = fVolume;
  }
  else if ((int)source < 2) {
    if (source != SoundSource_SOUNDFX) {
      return false;
    }
    this->m_volumes[0] = fVolume;
  }
  else if (source == SoundSource_MUSIC) {
    this->m_volumes[2] = fVolume;
  }
  else {
    if (source != SoundSource_MASTER) {
      return false;
    }
    this->m_volumes[3] = fVolume;
  }
  for (i = 0; i < 0x96; i++) {
    puVar1 = &this->m_cnl[i].m_flags;
    if ((*puVar1 & 0x800) != 0) {
      *puVar1 = *puVar1 | 0x100;
    }
  }
  return true;
}

// 0x2b0910 CSound::Pause
bool CSound::Pause() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  uint uVar1;
  uint uVar2;
  uint32 *puVar3;
  uint uVar4;
  
  if (this->m_bInitialised == false) {
    return false;
  }
  for (uVar4 = 0; uVar4 < 0x96; uVar4++) {
    puVar3 = &this->m_cnl[uVar4].m_flags;
    uVar1 = *puVar3;
    if ((uVar1 & 0x1c00) == 0x800) {
      *puVar3 = uVar1 | 0x420;
    }
    else if ((uVar1 & 0x40) != 0) {
      *puVar3 = uVar1 & 0xffffffbf;
    }
  }
  (void)uVar2;
  return true;
}

// 0x2b0980 CSound::UnPause
bool CSound::UnPause() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  uint uVar1;
  uint uVar2;
  uint32 *puVar3;
  uint uVar4;
  
  if (this->m_bInitialised == false) {
    return false;
  }
  for (uVar4 = 0; uVar4 < 0x96; uVar4++) {
    puVar3 = &this->m_cnl[uVar4].m_flags;
    uVar1 = *puVar3;
    if ((uVar1 & 0x400) != 0) {
      uVar2 = uVar1 & 0xfffffbdf;
      if ((uVar1 & 0x20) == 0) {
        uVar2 = uVar1 | 0x40;
      }
      *puVar3 = uVar2;
    }
  }
  return true;
}

// 0x2b09e0 CSound::StopAllSounds
void CSound::StopAllSounds() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	if (this->m_bInitialised == false) {
		return;
	}
	for (uint32 i = 0; i < 0x96; i++) {
		CSoundChannel &ch = this->m_cnl[i];
		// inlined channel stop
		ch.SendEvent(CAUSE_ENDOFSAMPLE);
		if (ch.m_id != 0xff) {
			ch.m_pSnd->ReleaseChannel(ch.m_id);
			ch.m_id = 0xff;
		}
		if (ch.m_id2 != 0xff) {
			ch.m_pSnd->ReleaseChannel(ch.m_id2);
			ch.m_id2 = 0xff;
		}
		ch.m_flags = 0;
		ch.m_pCallback = nullptr;
		ch.m_bIsAudible = false;
	}
	this->Step(); // vtable[2]
}

// 0x2b0ab8 CSound::LoadBank
bool CSound::LoadBank(int bank, struct SNDSampleInfo *pInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// uint value;
  uint uVar1;
  uint8 *puVar2;
  uint uVar3;
  
  if ((this->m_bInitialised == false) || (0x15f < (uint)bank)) {
    return false;
  }
  uVar1 = pInfo->nSamples;
  uVar3 = 0;
  this->m_banks[bank].nSamples = uVar1;
  if (uVar1 != 0) {
    puVar2 = &this->m_banks[bank].samples[0].prio;
    do {
      pInfo = (SNDSampleInfo *)pInfo->sampleInfo;
      uVar1 = *(uint *)pInfo;
      uVar3 = uVar3 + 1;
      puVar2[-1] = (uint8)((uVar1 & 0xf00000) >> 0x14);
      ((SNDSample *)(puVar2 + -5))->time = uVar1 & 0xfffff;
      *puVar2 = (uint8)(uVar1 >> 0x18);
      puVar2 = puVar2 + 8;
    } while (uVar3 < this->m_banks[bank].nSamples);
  }
  return true;
}

// 0x2b0b68 CSound::ClearBank
void CSound::ClearBank(int bank) {
  if ((this->m_bInitialised != false) && ((uint)bank < 0x160)) {
    this->m_banks[bank].nSamples = 0;
  }
  return;
}

// 0x2b0ba0 CSound::GetVocalChannel
int CSound::GetVocalChannel(struct CSoundChannel *pOwner) {
  CSoundChannel *this_00;
  int iVar1;
  
  if (this->m_bInitialised == false) {
    iVar1 = 0xff;
  }
  else {
    this_00 = this->m_cnlstat[0x2d].pChannel;
    if (this_00 != nullptr) {
      this_00->LostHWChannel();
    }
    this->m_cnlstat[0x2d].pChannel = pOwner;
    this->m_cnlstat[0x2d].flags = 0x80;
    this->m_cnlstat[0x2d].uPriority = 0xff;
    this->m_cnlstat[0x2d].delayCount = '\x02';
    ((CCmdPacket *)(&this->m_cCmdPacket))->AddCommand(0x101002d);
    iVar1 = 0x2d;
  }
  return iVar1;
}

// 0x2b0c30 CSound::ReleaseChannel
void CSound::ReleaseChannel(int ch) {
  if (((this->m_bInitialised != false) && (-1 < ch)) && (ch < 0x30)) {
    this->m_cnlstat[ch].pChannel = nullptr;
    this->m_cnlstat[ch].delayCount = '\x02';
    ((CCmdPacket *)(&this->m_cCmdPacket))->AddCommand(ch | 0x5010000);
    ((CCmdPacket *)(&this->m_cCmdPacket))->AddCommand(ch | 0x2010000);
  }
  return;
}

