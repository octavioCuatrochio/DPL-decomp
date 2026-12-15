// STATUS: PORTED (CalculateVolume reads VolumeTable {left,right} through a float view; Update m_time fixed: cvt.w.s, not a bit cast)
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/ChannelPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/PS2/ChannelPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// VolumeTable is only forward-declared in dpl.h; on the PS2 it is {float left; float right;} (8 bytes, asm 0x2ace4c).
// TODO(dpl.h): replace with the real struct fields once VolumeTable is defined.
static const float *volumeEntry(VolumeTable *table, int index) {
	return (const float *)table + index * 2;
}

// cvt.w.s then sh: truncate toward zero, keep the low 16 bits
static short volToShort(float v) {
	return (short)(int)v;
}

// sign by the negAng flag, then negative values wrap into 0x7fff + v (inlined ChannelPS2.h helper)
static short applyNegAng(short v, short negAng) {
	int x = (negAng == 0) ? (int)v : -(int)v;
	return (short)((x >= 0) ? x : x + 0x7fff);
}

// one surround channel side: angle hysteresis, PL2 table lookup
static void surroundSide(CSoundChannel *ch, int side, int ang, float vol) {
	if (ch->m_lastAng[side] == -0x29a) {
		ch->m_lastAng[side] = (short)ang;
	}
	short last = ch->m_lastAng[side];
	if ((last < 0x5b && 0x10e < ang) || (0x10e < last && ang < 0x5b)) {
		ch->m_negAng[side] = ch->m_negAng[side] ^ 1;
	}
	ch->m_lastAng[side] = (short)ang;
	const float *entry = volumeEntry(_13CSoundChannel_m_PL2Volumes, ang);
	ch->m_voll[side] = volToShort(entry[0] * vol * 16383.0f);
	ch->m_volr[side] = volToShort(entry[1] * vol * 16383.0f);
	ch->m_voll[side] = applyNegAng(ch->m_voll[side], ch->m_negAng[side]);
	ch->m_volr[side] = applyNegAng(ch->m_volr[side], ch->m_negAng[side]);
}

// the pitch word of command 6 (asm 0x2ac3ec): cvt.w.s(pitch * dscale * the sound's time scale * 4096)
static int chPitch(struct CSoundChannel *ch) {
	float f = ch->m_pitch * ch->m_dscale;
	f = f * ch->m_pSnd->m_tscale;
	f = f * 4096.0f;
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f || f != f) return (int)0x80000000u;
	return (int)f;
}

// 0x2abad0 CSoundChannel::Allocate
bool CSoundChannel::Allocate(EChannelMode mode, int32 bank, int32 sample) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  byte bVar1;
  bool bVar2;
  uint32 uVar3;
  int vocalChannel;
  unsigned __int128 auVar5;
  float fVar6;
  float fVar7;
  float volume;
  
                    /* end of inlined section */
  bVar2 = false;
  if (this->m_pSnd != nullptr) {
    if (((uint)bank < 0x160) && ((uint)sample < this->m_pSnd->m_banks[bank].nSamples)) {
      this->SendEvent(CAUSE_ENDOFSAMPLE);
      if (this->m_id == 0xff) {
        bVar1 = this->m_id2;
      }
      else {
        ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)this->m_id);
        this->m_id = 0xff;
        bVar1 = this->m_id2;
      }
      if (bVar1 != 0xff) {
        ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)bVar1);
        this->m_id2 = 0xff;
      }
      this->m_flags = 0;
      this->m_pCallback = (SoundCallback)0x0;
      this->m_bIsAudible = false;
      this->m_id2 = 0xff;
      this->m_id = 0xff;
      this->m_bank = (int16)bank;
      this->m_sample = (int8)sample;
      this->m_priority = this->m_pSnd->m_banks[bank].samples[sample].prio;
      uVar3 = this->m_pSnd->m_banks[bank].samples[sample].time;
      this->m_volume = 0.0f;
      this->m_time = uVar3;
      volume = this->m_volume;
      this->m_lastAng[1] = 0xfd66;
      this->m_flags = 0;
      auVar5 = ZEXT416((uint)(BITCAST(int,volume) >> 0x1f)) << 0x60 |
               ZEXT416((uint)(BITCAST(int,volume) >> 0x1f)) << 0x40 |
               ZEXT416(BITCAST(uint,volume)) << 0x20 | ZEXT416(BITCAST(uint,volume));
      this->m_pitch = 1.0f;
      this->m_dscale = 1.0f;
      fVar6 = AP_LN<0,4>(auVar5);
      AP_F4((this->m_velocity).m_Vector)[0] = fVar6;
      fVar7 = AP_LN<4,4>(auVar5);
      AP_F4((this->m_velocity).m_Vector)[1] = fVar7;
      AP_F4((this->m_velocity).m_Vector)[2] = volume;
      AP_F4((this->m_velocity).m_Vector)[3] = 1.0f;
      this->m_pPosition = nullptr;
      this->m_pVelocity = nullptr;
      AP_SET4((this->m_position).m_Vector, fVar6, fVar7, volume, 1.0f);
      this->m_pCallback = (SoundCallback)0x0;
      this->m_uParam = 0;
      this->m_bIsAudible = false;
      this->m_lastAng[0] = 0xfd66;
      this->m_negAng[0] = 0;
      this->m_negAng[1] = 0;
      this->m_lastSide = 0;
      this->m_swapSide = '\0';
      this->m_silentCount = '\0';
      this->m_waitingCount = '\0';
      this->m_bJustPlayed = false;
      (this->m_proxyVol).incStep = 0.1f;
      (this->m_proxyVol).decStep = 0.1f;
      (this->m_proxyVol).value = volume;
      (this->m_proxyVol).target = volume;
      switch(mode) {
      case MODE_2D:
        this->m_bIsAudible = true;
        if ((this->m_pSnd->m_banks[bank].samples[sample].flags & 8) == 0) {
          this->m_flags = 1;
        }
        else {
          this->m_flags = 2;
        }
        break;
      case MODE_3D:
        uVar3 = 0x19;
        if ((this->m_pSnd->m_banks[bank].samples[sample].flags & 8) != 0) {
          uVar3 = 0x1a;
        }
        this->m_flags = uVar3;
        if (this->m_pSnd->m_eOutputMode == eSoundMode_Surround_2CH) {
          this->m_flags = this->m_flags | 0x4000;
        }
        break;
      case MODE_VOCAL:
        this->m_flags = 2;
        this->m_bIsAudible = true;
        vocalChannel = ((CSound *)(this->m_pSnd))->GetVocalChannel(this);
        this->m_id = (uint8)vocalChannel;
        break;
      case MODE_MUSIC:
        this->m_flags = 4;
        this->m_bIsAudible = true;
        if ((this->m_pSnd->m_banks[bank].samples[sample].flags & 2) != 0) {
          this->m_flags = 0x8004;
        }
        if ((this->m_pSnd->m_banks[bank].samples[sample].flags & 4) != 0) {
          this->m_flags = this->m_flags | 0x10000;
        }
        break;
      case MODE_NULL:
        this->m_flags = 0;
      }
      bVar2 = true;
      if ((this->m_pSnd->m_banks[bank].samples[sample].flags & 0x10) != 0) {
        this->m_flags = this->m_flags | 0x1000;
        bVar2 = true;
      }
    }
    else {
      bVar2 = false;
    }
  }
  return bVar2;
}

// 0x2abdf8 CSoundChannel::Update
void CSoundChannel::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// float len;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// float interim;
	// MAreal s;
	// MAreal dummy;
	// float &__b;
	// int &__a;
	// int &__b;
  char cVar1;
  uint uVar2;
  MAv4 *pPosition;
  MAv4 *pVelocity;
  CSound *pSnd;
  uint32 *__a;
  float fVar7;
  float fVar8;
  float *pfVar9;
  float fVar10;
  float fStack_50;
  float fStack_4c;
  uint32 uStack_48;
  uint32 uStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  
  uVar2 = this->m_flags;
  if (uVar2 == 0) {
    return;
  }
  if ((uVar2 & 0xc00) != 0x800) goto LAB_002ac0f8;
  if ((uVar2 & 0x10) == 0) {
    this->m_dscale = 1.0f;
  }
  else {
    pPosition = this->m_pPosition;
    if (pPosition == nullptr) {
      AP_SET4((this->m_velocity).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
      AP_SET4((this->m_position).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    else {
      fVar10 = AP_F4(pPosition->m_Vector)[1];
      fVar7 = AP_F4(pPosition->m_Vector)[2];
      fVar8 = AP_F4(pPosition->m_Vector)[3];
      pVelocity = this->m_pVelocity;
      AP_SET4((this->m_position).m_Vector, AP_F4(pPosition->m_Vector)[0], fVar10, fVar7, fVar8);
      if (pVelocity == nullptr) {
        AP_SET4((this->m_velocity).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
      }
      else {
        fVar10 = AP_F4(pVelocity->m_Vector)[1];
        fVar7 = AP_F4(pVelocity->m_Vector)[2];
        fVar8 = AP_F4(pVelocity->m_Vector)[3];
        AP_SET4((this->m_velocity).m_Vector, AP_F4(pVelocity->m_Vector)[0], fVar10, fVar7, fVar8);
      }
    }
    pSnd = this->m_pSnd;
    fStack_40 = AP_F4((this->m_position).m_Vector)[0] - AP_F4((pSnd->m_cameraPosition).m_Vector)[0];
    fStack_3c = AP_F4((this->m_position).m_Vector)[1] - AP_F4((pSnd->m_cameraPosition).m_Vector)[1];
    fStack_38 = AP_F4((this->m_position).m_Vector)[2] - AP_F4((pSnd->m_cameraPosition).m_Vector)[2];
    fStack_34 = AP_F4((this->m_position).m_Vector)[3] - AP_F4((pSnd->m_cameraPosition).m_Vector)[3];
    fStack_30 = AP_F4((this->m_velocity).m_Vector)[0] - AP_F4((pSnd->m_cameraVelocity).m_Vector)[0];
    fStack_2c = AP_F4((this->m_velocity).m_Vector)[1] - AP_F4((pSnd->m_cameraVelocity).m_Vector)[1];
    fStack_28 = AP_F4((this->m_velocity).m_Vector)[2] - AP_F4((pSnd->m_cameraVelocity).m_Vector)[2];
    fStack_24 = AP_F4((this->m_velocity).m_Vector)[3] - AP_F4((pSnd->m_cameraVelocity).m_Vector)[3];
    fVar10 = SQRT(fStack_40 * fStack_40 + fStack_3c * fStack_3c + fStack_38 * fStack_38 + fStack_34 * fStack_34);
    if ((fVar10 <= 100.0f) || (this->m_bIsAudible == false)) {
      if (100.0f < fVar10) {
LAB_002abf38:
        cVar1 = this->m_bIsAudible;
        goto LAB_002abf3c;
      }
      if (this->m_bIsAudible == false) {
        this->SendEvent(CAUSE_WITHINRANGE);
        goto LAB_002abf38;
      }
    }
    else {
      this->SendEvent(CAUSE_OUTOFRANGE);
      cVar1 = this->m_bIsAudible;
LAB_002abf3c:
      if (cVar1 == '\0') goto LAB_002ac028;
    }
    pfVar9 = &fStack_4c;
    fVar10 = 1.0f / fVar10;
    fStack_50 = 0.0f;
    fStack_4c = 1.0f - (fStack_40 * fVar10 * fStack_30 + fStack_3c * fVar10 * fStack_2c + fStack_38 * fVar10 * fStack_28 + fStack_34 * fVar10 * fStack_24) *
                      0.0028821768f;
    if (fStack_4c <= 0.0f) {
      pfVar9 = &fStack_50;
    }
    fVar10 = *pfVar9;
    if ((0.8f < fVar10) && (fVar10 < 1.2f)) {
      this->m_dscale = fVar10;
    }
    this->CalculateVolume();
    this->m_flags = this->m_flags | 0x300;
  }
LAB_002ac028:
  uVar2 = this->m_time;
  if (uVar2 != 0xfffff) {
    // m_time = max(0, (int)((float)m_time - m_pitch * (m_dscale * 50) * tscale)): unsigned-to-float conversion,
    // then cvt.w.s (truncates; the PS2 saturates out-of-range values to +-0x7fffffff/0x80000000).
    float fTime = (float)uVar2;
    float fStep = this->m_pitch * (this->m_dscale * 50.0f);
    fStep = fStep * this->m_pSnd->m_tscale;
    fTime = fTime - fStep;
    int32 iTime;
    if (fTime >= 2147483648.0f) {
      iTime = 0x7fffffff;
    } else if (fTime <= -2147483648.0f) {
      iTime = (int32)0x80000000;
    } else {
      iTime = (int32)fTime;
    }
    this->m_time = (0 < iTime) ? (uint32)iTime : 0u;
  }
  if (this->m_volume < 6.103888e-05f) {
    this->m_silentCount = this->m_silentCount + '\x01';
  }
  else {
    this->m_silentCount = '\0';
  }
LAB_002ac0f8:
  this->DoStuff();
  return;
}

// 0x2ac118 CSoundChannel::DoStuff
void CSoundChannel::DoStuff() {
  uint8 uVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  
  if ((this->m_flags & 0x460) == 0x400) {
    return;
  }
  if (this->m_bIsAudible == false) {
    bVar2 = this->m_id;
LAB_002ac16c:
    if (bVar2 == 0xff) {
      bVar2 = this->m_id2;
    }
    else {
      ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)bVar2);
      this->m_id = 0xff;
      bVar2 = this->m_id2;
    }
    if (bVar2 != 0xff) {
      ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)bVar2);
      this->m_id2 = 0xff;
    }
    if (this->m_time != 0xfffff) {
      this->SendEvent(CAUSE_ENDOFSAMPLE);
      if (this->m_id == 0xff) {
        bVar2 = this->m_id2;
      }
      else {
        ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)this->m_id);
        this->m_id = 0xff;
        bVar2 = this->m_id2;
      }
      if (bVar2 == 0xff) {
        this->m_bIsAudible = false;
      }
      else {
        ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)bVar2);
        this->m_id2 = 0xff;
        this->m_bIsAudible = false;
      }
      this->m_flags = 0;
      this->m_pCallback = (SoundCallback)0x0;
    }
    return;
  }
  if (5 < this->m_silentCount) {
    bVar2 = this->m_id;
    goto LAB_002ac16c;
  }
  if (this->m_id == 0xff) {
    if ((this->m_flags & 0xc00) == 0x800) {
      uVar3 = ((CSound *)(this->m_pSnd))->CSound::GetFreeChannel(this, (uint)this->m_priority, this->m_time == 0xfffff);
      uVar1 = (uint8)uVar3;
      this->m_id = uVar1;
      if ((uVar3 & 0xff) == 0xff) {
        bVar2 = this->m_waitingCount + 1;
        this->m_waitingCount = bVar2;
        if ((5 < bVar2) && (this->m_time != 0xfffff)) {
          this->SendEvent(CAUSE_ENDOFSAMPLE);
          if (this->m_id == 0xff) {
            bVar2 = this->m_id2;
          }
          else {
            ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)this->m_id);
            this->m_id = uVar1;
            bVar2 = this->m_id2;
          }
          if (bVar2 == 0xff) {
            this->m_flags = 0;
          }
          else {
            ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)bVar2);
            this->m_id2 = uVar1;
            this->m_flags = 0;
          }
          this->m_pCallback = (SoundCallback)0x0;
          this->m_bIsAudible = false;
        }
      }
      else {
        uVar3 = this->m_flags;
        this->m_flags = uVar3 | 0x80;
        if ((this->m_pSnd->m_eOutputMode == eSoundMode_Surround_2CH) && ((uVar3 & 0x4000) != 0)) {
          iVar4 = ((CSound *)(this->m_pSnd))->CSound::GetFreeChannel(this, (uint)this->m_priority, this->m_time == 0xfffff);
          this->m_id2 = (uint8)iVar4;
        }
        else {
          this->m_id2 = 0xff;
        }
      }
      uVar1 = this->m_id;
    }
    else {
      uVar1 = this->m_id;
    }
    if (uVar1 == 0xff) {
      return;
    }
    uVar1 = this->m_id2;
  }
  else {
    uVar1 = this->m_id2;
  }
  if (uVar1 != 0xff) {
    if (this->m_pSnd->m_eOutputMode == eSoundMode_Surround_2CH) {
      uVar3 = this->m_flags;
      goto LAB_002ac370;
    }
    ((CSound *)(this->m_pSnd))->CSound::ReleaseChannel((uint)this->m_id2);
    this->m_id2 = 0xff;
  }
  uVar3 = this->m_flags;
LAB_002ac370:
  if ((uVar3 & 0x80) != 0) {
    ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id | 0x3040000), (int)this->m_bank, (int)this->m_sample, (int)this->m_flags);   // play: bank, sample, flags
    if ((ulong)this->m_id2 != 0xff) {
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id2 | 0x3040000), (int)this->m_bank, (int)this->m_sample, (int)this->m_flags);
    }
    this->m_flags = this->m_flags | 0x300;
  }
  if ((this->m_flags & 0x200) != 0) {
    ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id | 0x6020000), chPitch(this));   // pitch * 4096
    if ((ulong)this->m_id2 != 0xff) {
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id2 | 0x6020000), chPitch(this));
    }
  }
  if ((this->m_flags & 0x100) != 0) {
    ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id | 0xb030000), (int)this->m_voll[0], (int)this->m_volr[0]);   // volume left, right
    if ((ulong)this->m_id2 != 0xff) {
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id2 | 0xb030000), (int)this->m_voll[1], (int)this->m_volr[1]);
    }
  }
  if ((this->m_flags & 0x80) != 0) {
    this->m_bJustPlayed = false;
    ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id | 0x4010000);
    if ((ulong)this->m_id2 != 0xff) {
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id2 | 0x9020000), 0x10);
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id2 | 0x4010000), (int)this->m_bank, (int)this->m_sample);   // the PS2 loads $6 / $7 too (unread: length 1)
    }
  }
  if ((this->m_flags & 0x20) != 0) {
    ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id | 0x7010000);
    if ((ulong)this->m_id2 != 0xff) {
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id2 | 0x7010000);
    }
  }
  if ((this->m_flags & 0x40) != 0) {
    ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id | 0x8010000);
    if ((ulong)this->m_id2 != 0xff) {
      ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id2 | 0x8010000);
    }
    this->m_flags = this->m_flags & 0xfffffbff;
  }
  this->m_flags = this->m_flags & 0xfffffc1f;
  return;
}

// 0x2ac628 CSoundChannel::ChangeLoopingSample
bool CSoundChannel::ChangeLoopingSample(int sample) {
  CSound *pCVar1;
  bool bVar2;
  uint uVar3;
  
  pCVar1 = this->m_pSnd;
  bVar2 = false;
  if (pCVar1 != (CSound *)0x0) {
    if ((sample + 1U < 0x11) && (this->m_flags != 0)) {
      bVar2 = false;
      if (this->m_time == 0xfffff) {
        if (((long)sample != (long)this->m_sample) && ((long)sample != -1)) {
          if (pCVar1->m_banks[(short)this->m_bank].samples[sample].time != 0xfffff) {
            return false;
          }
          this->m_sample = (int8)sample;
          if ((ulong)this->m_id != 0xff) {
            ((CCmdPacket *)(&pCVar1->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id | 0x5010000);
            ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id | 0x3040000), (int)this->m_bank, (int)this->m_sample, (int)this->m_flags);
            if ((ulong)this->m_id2 != 0xff) {
              ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((ulong)this->m_id2 | 0x5010000);
              ((CCmdPacket *)(&this->m_pSnd->m_cCmdPacket))->CCmdPacket::AddCommand((int)((ulong)this->m_id2 | 0x3040000), (int)this->m_bank, (int)this->m_sample, (int)this->m_flags);
            }
            if ((this->m_flags & 0xc00) == 0x800) {
              this->m_flags = this->m_flags | 0x80;
              uVar3 = this->m_flags;
            }
            else {
              uVar3 = this->m_flags;
            }
            this->m_flags = uVar3 | 0x300;
          }
        }
        bVar2 = true;
      }
    }
    else {
      bVar2 = false;
    }
  }
  return bVar2;
}

// 0x2ac798 CSoundChannel::CalculateVolume
void CSoundChannel::CalculateVolume() {
	// locals in the PS2 build (incl. inlined callees):
	// float t;
	// ESoundMode mode;
	// float ftmp;
	// int itmp;
	// float v1;
	// float v2;
	// float dist;
	// float angle;
	// int iAng;
	// MAreal result;
	// MAreal x;
	// int ang[2];
	// int currSide;
	// int front;
	// int rear;
	// float vol[2];
	// int ang;
	// int volume;
	// slew the proxy volume toward its target
	struct CSlew_float_ &slew = this->m_proxyVol;
	if (slew.value < slew.target) {
		slew.value = slew.value + slew.incStep;
		if (slew.target < slew.value) {
			slew.value = slew.target;
		}
	} else if (slew.target < slew.value) {
		slew.value = slew.value - slew.decStep;
		if (slew.value < slew.target) {
			slew.value = slew.target;
		}
	}
	if ((this->m_flags & 0x10) == 0 || this->m_pPosition == nullptr) {
		// not positional
		slew.target = this->m_volume;
		if (this->m_bJustPlayed != false) {
			slew.value = this->m_volume;
		}
		if ((this->m_flags & 0x8000) != 0) {
			this->m_volr[0] = 0;
			this->m_voll[0] = volToShort(slew.value * 16383.0f);
		} else if ((this->m_flags & 0x10000) != 0) {
			this->m_voll[0] = 0;
			this->m_volr[0] = volToShort(slew.value * 16383.0f);
		} else {
			short v = volToShort(slew.value * 16383.0f);
			this->m_voll[0] = v;
			this->m_volr[0] = v;
		}
		this->m_voll[1] = 0;
		this->m_volr[1] = 0;
		return;
	}
	struct MAv4 *pos = this->m_pPosition;
	CSound *snd = this->m_pSnd;
	ESoundMode mode = snd->m_eOutputMode;
	if (mode == eSoundMode_Mono) {
		float ftmp;
		int itmp = 0;
		float v = this->VolumeFromDistance(this->m_volume, *pos, snd->m_cameraPosition, ftmp, itmp);
		slew.target = v;
		if (this->m_bJustPlayed != false) {
			slew.value = v;
		}
		this->m_voll[1] = 0;
		this->m_volr[1] = 0;
		short sv = volToShort(slew.value * 16383.0f);
		this->m_voll[0] = sv;
		this->m_volr[0] = sv;
		return;
	}
	// angle of the source around the listener, in degrees 0..360
	float dz = AP_F4(pos->m_Vector)[2] - AP_F4(snd->m_cameraPosition.m_Vector)[2];
	float dx = AP_F4(pos->m_Vector)[0] - AP_F4(snd->m_cameraPosition.m_Vector)[0];
	float angle;
	if (fabsf(dz) < 0.0001f && fabsf(dx) < 0.0001f) {
		angle = -snd->m_cameraAngle;
	} else {
		angle = maATan2(dz, dx) - this->m_pSnd->m_cameraAngle;
	}
	if (3.1415927f < angle) {
		angle = angle - 6.2831855f;
	}
	if (angle < -3.1415927f) {
		angle = angle + 6.2831855f;
	}
	int iAng = (int)(angle * 57.295776f) + 0xb4;
	float dist;
	float v = this->VolumeFromDistance(this->m_volume, *this->m_pPosition, this->m_pSnd->m_cameraPosition, dist, iAng);
	slew.target = v;
	if (this->m_bJustPlayed != false) {
		slew.value = v;
	}
	float value = slew.value;
	if (value < 6.103888e-05f) {
		this->m_volr[1] = 0;
		this->m_voll[0] = 0;
		this->m_volr[0] = 0;
		this->m_voll[1] = 0;
		return;
	}
	if (mode == eSoundMode_Stereo) {
		uint8_t idx = _13CSoundChannel_m_StereoAngleLookup[iAng];
		const float *entry = volumeEntry(_13CSoundChannel_m_StereoVolumes, idx);
		this->m_volr[1] = 0;
		this->m_voll[1] = 0;
		this->m_voll[0] = volToShort(entry[0] * value * 16383.0f);
		this->m_volr[0] = volToShort(entry[1] * value * 16383.0f);
		return;
	}
	int ang[2];
	float vol[2];
	int side = 0;
	if (mode == eSoundMode_Surround_2CH && (this->m_flags & 0x4000) != 0 && this->m_id2 != 0xff) {
		// two hardware voices: front / rear pair
		int currSide = ((uint32)(iAng - 0x5b) < 0xb4) ? 1 : 0;
		int other;
		if (dist < 15.0f) {
			if (currSide != this->m_lastSide) {
				this->m_swapSide = this->m_swapSide ^ 1;
			}
			value = slew.value;
			side = this->m_swapSide;
			other = 1 - side;
			vol[side] = value * sqrtf((dist + 15.0f) * 0.033333335f);
			vol[other] = value * sqrtf(0.5f - dist * 0.033333335f);
			if ((uint32)iAng < 0x5a) {
				iAng = (int)(dist * ((float)iAng * 0.06666667f));
			} else if ((uint32)(iAng - 0x5a) < 0x5a) {
				iAng = (int)(180.0f - dist * ((float)(0xb4 - iAng) * 0.06666667f));
			} else if ((uint32)(iAng - 0xb4) < 0x5a) {
				iAng = (int)(dist * ((float)(iAng - 0xb4) * 0.06666667f) + 180.0f);
			} else {
				iAng = (int)(360.0f - dist * ((float)(0x168 - iAng) * 0.06666667f));
			}
		} else {
			side = this->m_swapSide;
			other = 1 - side;
			vol[side] = value;
			vol[other] = 0.0f;
		}
		this->m_lastSide = currSide;
		ang[side] = iAng;
		ang[other] = ((iAng < 0xb5) ? 0xb4 : 0x21c) - iAng;
		surroundSide(this, other, ang[other], vol[other]);
	} else {
		ang[0] = iAng;
		this->m_voll[1] = 0;
		this->m_volr[1] = 0;
		vol[0] = slew.value;
	}
	surroundSide(this, side, ang[side], vol[side]);
}

// 0x2ad070 CSoundChannel::VolumeFromDistance
float CSoundChannel::VolumeFromDistance(float volume, struct MAv4 &pos, struct MAv4 &ear, float &dist, int &angle) {
	// locals in the PS2 build (incl. inlined callees):
	// float distance;
	// float fade;
	// MAreal result;
	// float closeness;
  float ear_z;
  float ear_w;
  int iVar3;
  float fVar4;
  float fVar5;
  
  fVar4 = AP_F4(pos.m_Vector)[0] - AP_F4(ear.m_Vector)[0];
  fVar5 = AP_F4(pos.m_Vector)[1] - AP_F4(ear.m_Vector)[1];
  ear_z = AP_F4(pos.m_Vector)[2] - AP_F4(ear.m_Vector)[2];
  ear_w = AP_F4(pos.m_Vector)[3] - AP_F4(ear.m_Vector)[3];
  fVar4 = SQRT(fVar4 * fVar4 + fVar5 * fVar5 + ear_z * ear_z + ear_w * ear_w);
  dist = fVar4;
  if (fVar4 < 4.0f) {
    if (2 < this->m_pSnd->m_eOutputMode - eSoundMode_Stereo) {
      fVar4 = dist;
      goto LAB_002ad1c8;
    }
    if (1.5f <= fVar4) {
      iVar3 = angle;
      fVar4 = (fVar4 - 1.5f) * 0.4f;
      if (iVar3 < 0x5b) {
        angle = (int)((float)iVar3 * fVar4);
        fVar4 = dist;
        goto LAB_002ad1c8;
      }
      if (iVar3 < 0xb5) {
        angle = 0xb4 - (int)((float)(0xb4 - iVar3) * fVar4);
      }
      else if (iVar3 < 0x10f) {
        angle = (int)((float)(iVar3 + -0xb4) * fVar4) + 0xb4;
      }
      else {
        iVar3 = 0x168 - (int)((float)(0x168 - iVar3) * fVar4);
        angle = iVar3;
        if (iVar3 == 0x168) {
          angle = 0;
        }
      }
    }
    else {
      angle = 0;
    }
  }
  fVar4 = dist;
LAB_002ad1c8:
  if (fVar4 < 5.0f) {
    fVar4 = 5.0f;
  }
  fVar5 = fVar4 - 58.309998f;
  if (fVar5 < 0.0f) {
    fVar5 = 0.0f;
  }
  else if (24.99f < fVar5) {
    fVar5 = 24.99f;
  }
  fVar4 = 18.326f / ((fVar4 + 6.0f) * 1.666f);
  if (fVar5 != 0.0f) {
    fVar4 = fVar4 * (4998.0f - fVar5) * 0.00020008003f;
  }
  fVar4 = volume * fVar4;
  fVar5 = 0.0f;
  if ((0.0f < fVar4) && (fVar5 = 1.0f, fVar4 < 1.0f)) {
    return fVar4;
  }
  return fVar5;
}

// 0x2ad2d8 CSoundChannel::LostHWChannel
void CSoundChannel::LostHWChannel() {
  byte bVar1;
  
  if (this->m_time == 0xfffff) {
    ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)this->m_id);
    this->m_id = 0xff;
    if (this->m_id2 != 0xff) {
      ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)this->m_id2);
      this->m_id2 = 0xff;
    }
  }
  else {
    this->SendEvent(CAUSE_ENDOFSAMPLE);
    if (this->m_id == 0xff) {
      bVar1 = this->m_id2;
    }
    else {
      ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)this->m_id);
      this->m_id = 0xff;
      bVar1 = this->m_id2;
    }
    if (bVar1 == 0xff) {
      this->m_bIsAudible = false;
    }
    else {
      ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)bVar1);
      this->m_id2 = 0xff;
      this->m_bIsAudible = false;
    }
    this->m_flags = 0;
    this->m_pCallback = (SoundCallback)0x0;
  }
  return;
}

// 0x2b0410 CSoundChannel::~CSoundChannel
CSoundChannel::~CSoundChannel() {

  this->Release();
  return;
}

// 0x2b0460 CSoundChannel::Release
void CSoundChannel::Release() {
  byte bVar1;
  
  this->SendEvent(CAUSE_ENDOFSAMPLE);
  if (this->m_id == 0xff) {
    bVar1 = this->m_id2;
  }
  else {
    ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)this->m_id);
    this->m_id = 0xff;
    bVar1 = this->m_id2;
  }
  if (bVar1 == 0xff) {
    this->m_bIsAudible = false;
  }
  else {
    ((CSound *)(this->m_pSnd))->ReleaseChannel((uint)bVar1);
    this->m_id2 = 0xff;
    this->m_bIsAudible = false;
  }
  this->m_flags = 0;
  this->m_pCallback = (SoundCallback)0x0;
  return;
}

// 0x2b04d8 CSoundChannel::SendEvent
void CSoundChannel::SendEvent(ESoundCallbackCause cause) {
	if (this->m_pCallback != nullptr) {
		this->m_pCallback(cause, (int)this->m_uParam);
	}
	if (cause == CAUSE_OUTOFRANGE) {
		this->m_bIsAudible = false;
		if (this->m_time != 0xfffff) {
			this->m_flags = 0;
		}
	} else if (cause == CAUSE_ENDOFSAMPLE) {
		this->m_flags = 0;
		this->m_pCallback = nullptr;
		this->m_bIsAudible = false;
	} else if (cause == CAUSE_WITHINRANGE) {
		this->m_bIsAudible = true;
	}
}

// 0x2b0570 CSoundChannel::SetVolume
void CSoundChannel::SetVolume(float fVolume) {
  if ((this->m_flags != 0) && (this->m_volume = fVolume, (this->m_flags & 0x10) == 0)) {
    this->CalculateVolume();
    if ((this->m_flags & 0x800) != 0) {
      this->m_flags = this->m_flags | 0x100;
    }
  }
  return;
}

// 0x2b05c0 CSoundChannel::SetPitch
void CSoundChannel::SetPitch(float p) {
  uint flags2;
  
  flags2 = this->m_flags;
  if ((flags2 != 0) && (this->m_pitch = p, (flags2 & 0x800) != 0)) {
    this->m_flags = flags2 | 0x200;
  }
  return;
}

// 0x2b05f0 CSoundChannel::Play
void CSoundChannel::Play(float fPitch, float fVolume) {
  if ((this->m_flags != 0) && ((this->m_flags & 0x800) == 0)) {
    this->m_pitch = fPitch;
    this->m_volume = fVolume;
    if (this->m_sample != -1) {
      this->m_bJustPlayed = true;
      this->CalculateVolume();
      this->m_flags = this->m_flags | 0x880;
    }
  }
  return;
}

// 0x2b0650 CSoundChannel::Play
void CSoundChannel::Play(float fPitch, float fVolume, struct MAv4 *pPos, struct MAv4 *pVel) {
  if ((this->m_flags != 0) && ((this->m_flags & 0x800) == 0)) {
    this->m_pitch = fPitch;
    this->m_volume = fVolume;
    this->m_pPosition = pPos;
    this->m_pVelocity = pVel;
    if (this->m_sample != -1) {
      this->m_bJustPlayed = true;
      this->CalculateVolume();
      this->m_flags = this->m_flags | 0x880;
    }
  }
  return;
}

// 0x2b06b8 CSoundChannel::SetCallback
void CSoundChannel::SetCallback(SoundCallback callback, int userParam) {
  this->m_uParam = userParam;
  this->m_pCallback = callback;
  return;
}

