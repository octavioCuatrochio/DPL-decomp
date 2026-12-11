// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/Progression/ScreenFade/LifeNode_ScreenFade.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/ScreenFade/LifeNode_ScreenFade.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c4100 fade_node_wipe::Step
bool fade_node_wipe::Step() {
	// PS2: all four colour components are stepped (loop of 4 floats); bVar starts at 1 and is cleared while any
	// fading component is still above 0 (fade out) / not yet at 1 (fade to black, which keeps 1 as "done")
	bool bVar1;
	float *colour = AP_F4(this->m_colour);
	const float *target = AP_F4(this->m_targetColour);
	if (this->m_fDuration == 0.0f) {
		bVar1 = this->m_bDying ^ 1;
	} else {
		bVar1 = true;
		if (this->m_bFadeToBlack == false) {
			bVar1 = true;
			for (int i = 0; i < 4; i++) {
				float fVar5 = colour[i] - (target[i] * 0.008333334f) / this->m_fDuration;
				colour[i] = fVar5;
				if (fVar5 <= 0.0f) {
					colour[i] = 0.0f;
				} else {
					bVar1 = false;
				}
			}
			bVar1 = bVar1 ^ 1;
		} else {
			for (int i = 0; i < 4; i++) {
				if (colour[i] < 1.0f) {
					float fVar5 = colour[i] + (target[i] * 0.008333334f) / this->m_fDuration;
					colour[i] = fVar5;
					if (1.0f < fVar5) {
						colour[i] = 1.0f;
					}
				}
			}
		}
		if (this->m_bFadeAudio != false) {
			((CSound *)(_7hamster_g_aSingletons[ESingletonType_Sound]))->SetVolume(SoundSource_MASTER, (float)(int)(*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sAudio.iOverallVolume) * 0.01f * (1.0f - colour[3]));
		}
	}
	return bVar1;
}

// 0x1c4280 CLifeNode_ScreenFade::OnInitialise
void CLifeNode_ScreenFade::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// PS2: reads Direction (enum), Duration, Colour (vec3) and Flags (bit 16 = fade audio); sets the target colour
	// and start colour from the direction (2 = fade in from colour, 1 = fade out to black, other = none)
	int direction = 0;
	int flags = 0;
	CLifePropertyStream *pStream = propertiesStream.m_pPointer;
	pStream->GetEnum((char *)"Direction", direction);
	pStream->GetScalar((char *)"Duration", this->m_duration);
	this->m_bFadeToBlack = false;
	this->m_wantedDuration = this->m_duration;
	bool bVar1 = pStream->GetVector3((char *)"Colour", this->m_targetColour);
	if (bVar1) {
		this->m_usingSpecificColor = true;
		AP_F4(this->m_colour)[3] = 0.0f;
		if (direction == 2) {
			AP_F4(this->m_colour)[0] = AP_F4(this->m_targetColour)[0];
			AP_F4(this->m_colour)[1] = AP_F4(this->m_targetColour)[1];
			AP_F4(this->m_colour)[2] = AP_F4(this->m_targetColour)[2];
			AP_F4(this->m_targetColour)[3] = 1.0f;
			AP_F4(this->m_colour)[3] = 1.0f;
			this->m_bFadeToBlack = false;
			goto flags_read;
		}
		if (direction != 1) {
			goto flags_read;
		}
		this->m_bFadeToBlack = true;
		AP_F4(this->m_targetColour)[3] = 1.0f;
		AP_SET4(this->m_colour, 0.0f, 0.0f, 0.0f, 0.0f);
	} else {
		this->m_usingSpecificColor = false;
		AP_SET4(this->m_targetColour, 0.0f, 0.0f, 0.0f, 0.0f);
		if (direction == 2) {
			this->m_bFadeToBlack = false;
			AP_F4(this->m_colour)[3] = 1.0f;
			goto flags_read;
		}
		if (direction != 1) {
			goto flags_read;
		}
		this->m_bFadeToBlack = true;
	}
	AP_F4(this->m_colour)[3] = 0.0f;
flags_read:
	pStream->GetFlags((char *)"Flags", flags);
	this->m_bFadeAudio = ((unsigned int)flags >> 16) & 1;
}

// 0x1c43e0 CLifeNode_ScreenFade::OnEnable
void CLifeNode_ScreenFade::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// PS2: when not already enabled, start the fade: builds a fade_node_wipe temporary (no destructor call on PS2)
	// from this node's state and hands it to the wipe manager; a duration under 0.011 snaps to the target colour
	if (!this->IsEnabled()) {
		this->m_duration = this->m_wantedDuration;
		g_ScriptScreenFadeCount = g_ScriptScreenFadeCount + 1;
		if (this->m_wantedDuration == 0.0f) {
			this->m_duration = 0.0001f;
		}
		// placement new into an aligned buffer: the PS2 temporary has no destructor call
		alignas(16) unsigned char wipeBuf[sizeof(fade_node_wipe)];
		fade_node_wipe *pWipe = new ((void *)wipeBuf) fade_node_wipe;
		pWipe->m_fDuration = this->m_duration;
		AP_SET4(pWipe->m_targetColour, AP_F4(this->m_targetColour)[0], AP_F4(this->m_targetColour)[1], AP_F4(this->m_targetColour)[2], AP_F4(this->m_targetColour)[3]);
		pWipe->m_bFadeToBlack = this->m_bFadeToBlack;
		pWipe->m_bFadeAudio = this->m_bFadeAudio;
		AP_SET4(pWipe->m_colour, AP_F4(this->m_colour)[0], AP_F4(this->m_colour)[1], AP_F4(this->m_colour)[2], AP_F4(this->m_colour)[3]);
		pWipe->m_bDying = false;
		if (pWipe->m_fDuration < 0.011f) {
			AP_SET4(pWipe->m_colour, AP_F4(pWipe->m_targetColour)[0], AP_F4(pWipe->m_targetColour)[1], AP_F4(pWipe->m_targetColour)[2], AP_F4(pWipe->m_targetColour)[3]);
		}
		((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddSpeedDependentWipe(*pWipe, EAddWipe_Replace);
	}
}

// 0x1c4510 fade_node_wipe::Draw
void fade_node_wipe::Draw(struct WipeDrawHelper &helper) {
	// PS2: full-screen coloured block (0,0)-(1,1) in the wipe's current colour, no clipping flag
	helper.DrawColouredBlock(0.0f, 0.0f, 1.0f, 1.0f, this->m_colour, false);
}

// 0x1c4550 CLifeNode_ScreenFade::OnDisable
void CLifeNode_ScreenFade::OnDisable() {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled) {
    g_ScriptScreenFadeCount = g_ScriptScreenFadeCount + -1;
  }
  return;
}

// 0x1c4590 CLifeNode_ScreenFade::OnUpdate
int CLifeNode_ScreenFade::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  float fVar1;
  
  fVar1 = this->m_duration - 0.008333334f;
  this->m_duration = fVar1;
  if (fVar1 <= 0.0f) {
    enabled = false;
    wireToFire = eWire_Success;
  }
  return 1;
}

// 0x3a7488 fade_node_wipe::~fade_node_wipe
fade_node_wipe::~fade_node_wipe() {

  return;
}

