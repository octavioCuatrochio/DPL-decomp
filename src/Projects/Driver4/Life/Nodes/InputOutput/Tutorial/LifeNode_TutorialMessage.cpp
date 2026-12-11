// STATUS: PORTED (retest 2026-12-11 OK)
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Tutorial/LifeNode_TutorialMessage.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Tutorial/LifeNode_TutorialMessage.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>

static void tm_sprite(struct Sprite &sp, float r, float g, float b, float a, float px, float py, float sx, float sy) {
	AP_SET4(sp.colour.m_Vector, r, g, b, a);
	sp.positionX = px;
	sp.positionY = py;
	sp.sizeX = sx;
	sp.sizeY = sy;
	sp.topLeftU = 0.0f;
	sp.topLeftV = 0.0f;
	sp.bottomRightU = 1.0f;
	sp.bottomRightV = 1.0f;
}

// 0x1bc4e8 CLifeNode_TutorialMessage::~CLifeNode_TutorialMessage
CLifeNode_TutorialMessage::~CLifeNode_TutorialMessage() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_TutorialMessage *pToCopy;
	// struct CLifeNode_TutorialMessage *from;
	// struct CLifeNode_TutorialMessage *p;
	// struct ILifeEntity *from;


  if (this->m_bActive != false) {
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
    ((CLoop *)(_7hamster_g_aSingletons[0xe]))->CLoop::RemoveTimeFrame((ITimeFrame *)this);
  }

  // members (m_Sound, m_message, m_cSound, m_wireCollection) and bases (ITimeFrame: chain unlink, BaseLifeNode)
  // are destroyed implicitly after the body, in the PS2 order.

  return;
}

// 0x1bc5c8 CLifeNode_TutorialMessage::OnInitialise
void CLifeNode_TutorialMessage::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 textColour;
	// MAreal alpha;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	this->m_timer = 0.0f;
	this->m_positionY = 0.5f;
	this->m_positionX = 0.5f;
	this->m_width = 0.5f;
	AP_SET4(this->m_backColour.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	stream->GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
	stream->GetLocalisedString((char *)"Message", this->m_message);
	stream->GetScalar((char *)"Position X", this->m_positionX);
	stream->GetScalar((char *)"Position Y", this->m_positionY);
	stream->GetScalar((char *)"Width", this->m_width);
	struct MAv4 textColour;
	AP_SET4(textColour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
	stream->GetVector3((char *)"Background Colour", this->m_backColour);
	float alpha = 0.0f;   // PS2: uninitialised stack slot if the property is missing
	stream->GetScalar((char *)"Background Alpha", alpha);
	AP_F4(this->m_backColour.m_Vector)[3] = alpha;
	stream->GetVector3((char *)"Text Colour", textColour);
	if (this->m_timer == 0.0f)
		this->m_permenant = true;
	float width = this->m_width;
	const float *tc = AP_F4(textColour.m_Vector);
	this->m_fontSpecs.yScale = 1.0f;
	this->m_fontSpecs.xScale = 1.0f;
	this->m_fontSpecs.fontType = (RI_HFONT)0;
	this->m_fontSpecs.textType = (RI_HTEXT)0;
	this->m_fontSpecs.flags = 0;
	this->m_fontSpecs.x = this->m_positionX - width * 0.5f;
	this->m_fontSpecs.w = width;
	this->m_internalTimer = this->m_timer;
	AP_SET4(this->m_fontSpecs.colour.m_Vector, tc[0], tc[1], tc[2], 0.0f);
	this->m_fontSpecs.y = this->m_positionY;
	this->m_fontSpecs.justify = (EJustify)2;
	this->CalculateTextBox();
	this->m_fontSpecs.x = this->m_displayPositionX;
	this->m_fontSpecs.y = this->m_displayPositionY;
	this->m_fontSpecs.w = this->m_displayWidth;
	this->m_bActive = false;
	struct Input input;
	input.input_ = ((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->get_input((EInputAction)0x23);
	input.was_pressed_ = false;
	this->m_input = input;
	this->m_InternalState = (TUTORIALTEXTSTATE)0;
	this->m_ChainNext = nullptr;
	this->m_ChainLast = nullptr;
}

// 0x1bc828 CLifeNode_TutorialMessage::OnDisable
void CLifeNode_TutorialMessage::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_TutorialMessage *pToCopy;
	// struct CLifeNode_TutorialMessage *from;
	// struct CLifeNode_TutorialMessage *p;
	// struct ILifeEntity *from;
  if (this->m_bActive != false) {
    this->m_bActive = false;
    if (this->m_ChainNext != (CLifeNode_TutorialMessage *)0x0) {
      this->m_ChainNext->m_ChainLast = this->m_ChainLast;
    }
    if (this->m_ChainLast != (CLifeNode_TutorialMessage *)0x0) {
      this->m_ChainLast->m_ChainNext = this->m_ChainNext;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
    ((CLoop *)(_7hamster_g_aSingletons[0xe]))->CLoop::RemoveTimeFrame((ITimeFrame *)this);
    ((SimulationInputManager *)(_7hamster_g_aSingletons[0x74]))->Reconnect();
    speed__SetMasterSpeedMultiplier(1.0f);
  }
  return;
}

// 0x1bc8c8 CLifeNode_TutorialMessage::Step
void CLifeNode_TutorialMessage::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_TutorialMessage *pToCopy;
	// struct CLifeNode_TutorialMessage *from;
	// struct CLifeNode_TutorialMessage *p;
	// struct ILifeEntity *from;
  TUTORIALTEXTSTATE TVar1;
  CLifeNode_TutorialMessage *pCVar2;
  bool bVar3;
  bool bVar4;
  MAreal MVar5;
  float fVar6;
  MAreal MVar7;
  
  this->CalculateTextBox();
  TVar1 = this->m_InternalState;
  MVar7 = this->m_displayPositionY;
  MVar5 = this->m_displayWidth;
  (this->m_fontSpecs).x = this->m_displayPositionX;
  (this->m_fontSpecs).y = MVar7;
  (this->m_fontSpecs).w = MVar5;
  switch(TVar1) {
  case eTUTTEXTSTATE_DISABLED:
  case eTUTTEXTSTATE_FINISHED:
    (this)->Disable();
    g_TutorialForcedAlpha = g_TutSimSpeed;
    return;
  case eTUTTEXTSTATE_INQUE:
    if (g_TutTextChain == this) {
      ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::RegisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
      this->m_InternalState = eTUTTEXTSTATE_SLOWSIM;
    }
    break;
  case eTUTTEXTSTATE_SLOWSIM:
    g_TutSimSpeed = g_TutSimSpeed - 0.012820513f;
    if (g_TutSimSpeed <= 0.0f) {
      g_TutSimSpeed = 0.0f;
      AP_F4((this->m_fontSpecs).colour.m_Vector)[3] = 0.0f;
      ((SimulationInputManager *)(_7hamster_g_aSingletons[0x74]))->Reconnect();
      this->m_InternalState = eTUTTEXTSTATE_PRESSX;
    }
    speed__SetMasterSpeedMultiplier(g_TutSimSpeed);
    g_TutorialForcedAlpha = g_TutSimSpeed;
    return;
  case eTUTTEXTSTATE_PRESSX:
    speed__SetMasterSpeedMultiplier(g_TutSimSpeed);
    fVar6 = AP_F4((this->m_fontSpecs).colour.m_Vector)[3] + 0.16666667f;
    AP_F4((this->m_fontSpecs).colour.m_Vector)[3] = fVar6;
    if (1.0f <= fVar6) {
      this->m_InternalState = eTUTTEXTSTATE_LOOPDISPLAY;
      AP_F4((this->m_fontSpecs).colour.m_Vector)[3] = 1.0f;
      ((COneTimeSound *)(&this->m_cSound))->COneTimeSound::Trigger(0, 6, 1.0f, 1.0f);
      g_TutorialForcedAlpha = g_TutSimSpeed;
      return;
    }
    break;
  case eTUTTEXTSTATE_LOOPDISPLAY:
    speed__SetMasterSpeedMultiplier(g_TutSimSpeed);
    ((InputManager *)(((InputManager *)&((SimulationInputManager *)(_7hamster_g_aSingletons[0x74]))->m_manager)))->InputManager::Step();
    if (g_bNoController == false) {
      bVar3 = ((Input_impl *)((this->m_input).input_.m_pPointer))->Input_impl::IsPressed();
      bVar4 = false;
      if (bVar3) {
        bVar4 = (this->m_input).was_pressed_ == false;
      }
      if (bVar4) {
        ((SimulationInputManager *)(_7hamster_g_aSingletons[0x74]))->Reconnect();
        ((WireCollection *)(&this->m_wireCollection))->WireCollection::NotifySuccess();
        if (g_TutTextChain->m_ChainNext == (CLifeNode_TutorialMessage *)0x0) {
          ((COneTimeSound *)(&this->m_Sound))->COneTimeSound::Trigger(0xb4, 4, 1.0f, 1.0f);
        }
        this->m_InternalState = eTUTTEXTSTATE_SPEEDSIM;
      }
    }
    bVar4 = ((Input_impl *)((this->m_input).input_.m_pPointer))->Input_impl::IsPressed();
    (this->m_input).was_pressed_ = bVar4;
    break;
  case eTUTTEXTSTATE_SPEEDSIM:
    fVar6 = AP_F4((this->m_fontSpecs).colour.m_Vector)[3] - 0.025f;
    AP_F4((this->m_fontSpecs).colour.m_Vector)[3] = fVar6;
    if (fVar6 <= 0.0f) {
      AP_F4((this->m_fontSpecs).colour.m_Vector)[3] = 0.0f;
    }
    fVar6 = AP_F4((this->m_fontSpecs).colour.m_Vector)[3];
    if (fVar6 < 0.5f) {
      pCVar2 = g_TutTextChain->m_ChainNext;
      if (pCVar2 == (CLifeNode_TutorialMessage *)0x0) {
        g_TutSimSpeed = g_TutSimSpeed + 0.033333335f;
        if (1.0f <= g_TutSimSpeed) {
          g_TutSimSpeed = 1.0f;
          g_TutTextChain = (CLifeNode_TutorialMessage *)0x0;
          ((CGameSoundManager *)(_7hamster_g_aSingletons[0x5e]))->CGameSoundManager::UnPause();
          this->m_InternalState = eTUTTEXTSTATE_FINISHED;
        }
      }
      else if (fVar6 <= 0.0f) {
        g_TutTextChain = pCVar2;
        pCVar2->m_ChainLast->m_ChainNext = (CLifeNode_TutorialMessage *)0x0;
        pCVar2->m_ChainLast = (CLifeNode_TutorialMessage *)0x0;
        this->m_InternalState = eTUTTEXTSTATE_FINISHED;
      }
    }
    speed__SetMasterSpeedMultiplier(g_TutSimSpeed);
  }
  g_TutorialForcedAlpha = g_TutSimSpeed;
  return;
}

// 0x1bcc18 CLifeNode_TutorialMessage::Render
void CLifeNode_TutorialMessage::Render(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Sprite sprites[7];
	// float dropDownAlpha;
	// struct SSpriteInstance instance[2];
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x1bcc18). sin is the C library (double) sin, not the VU0 table.
	if (m_animInc) {
		m_animCounter = m_animCounter + BITCAST(float, 0x3b83126fu);   // 0.004
		if (BITCAST(float, 0x3f866666u) <= m_animCounter)
			m_animInc = false;
	} else {
		m_animCounter = m_animCounter - BITCAST(float, 0x3b83126fu);
		if (m_animCounter <= BITCAST(float, 0xbecccccdu))
			m_animInc = true;
	}
	if (m_animInc2) {
		m_animCounter2 = m_animCounter2 + BITCAST(float, 0x3b03126fu);   // 0.002
		if (BITCAST(float, 0x3f866666u) <= m_animCounter2)
			m_animInc2 = false;
	} else {
		m_animCounter2 = m_animCounter2 - BITCAST(float, 0x3b03126fu);
		if (m_animCounter2 <= BITCAST(float, 0xbe4ccccdu))
			m_animInc2 = true;
	}
	m_animCounter3 = m_animCounter3 + BITCAST(float, 0x3b9374bcu);   // 0.0045
	if (3.0f <= m_animCounter3)
		m_animCounter3 = 0.0f;
	const float k02 = BITCAST(float, 0x3e4ccccdu), k03 = BITCAST(float, 0x3e99999au), k01 = BITCAST(float, 0x3dcccccdu);
	struct Sprite sprites[7];
	float s = 1.0f - g_TutSimSpeed;
	tm_sprite(sprites[0], 0.0f, 0.0f, BITCAST(float, 0x3d4ccccdu), s * k03, 0.0f, 0.5f - s * 0.5f, 1.0f, s);
	float a = m_animCounter;
	tm_sprite(sprites[1], 0.5f, BITCAST(float, 0x3ee66666u), BITCAST(float, 0x3e051eb8u), s * k02,
		a * BITCAST(float, 0x3f666666u) + k02, 0.5f - s * 0.5f, a * BITCAST(float, 0x3e19999au) + k02, s);
	{
		float px = (float)(sin((double)m_animCounter) * 2.5 - 0.699999988079071);
		float s2 = 1.0f - g_TutSimSpeed;
		tm_sprite(sprites[2], BITCAST(float, 0x3edeb852u), BITCAST(float, 0x3e428f5cu), BITCAST(float, 0x3d851eb8u), s * k02,
			px, 0.5f - s2 * 0.5f, k01, s2);
	}
	float c3 = m_animCounter3;
	float fade;
	if (c3 < BITCAST(float, 0x3ecccccdu)) {
		fade = 1.0f;
	} else {
		fade = 1.0f - (c3 * BITCAST(float, 0x3fa66666u) - BITCAST(float, 0x3ecccccdu));
		if (1.0f < fade)
			fade = 1.0f;
		else if (fade < 0.0f)
			fade = 0.0f;
	}
	{
		float s3 = 1.0f - g_TutSimSpeed;
		c3 = m_animCounter3;
		const float k11 = BITCAST(float, 0x3f8ccccdu);
		tm_sprite(sprites[3], k02, BITCAST(float, 0x3de147aeu), BITCAST(float, 0x3d0f5c29u), (fade * s3) * k03,
			c3 * k01 + 0.25f, c3 * k11 - k11, c3 * k02 + k01, 1.0f);
		AP_SET4(sprites[4].colour.m_Vector, 0.25f, 0.25f, 0.25f, s3 * k02);
	}
	{
		float px = (float)(1.2999999523162842 - sin((double)m_animCounter2) * 4.300000190734863);
		float s4 = 1.0f - g_TutSimSpeed;
		sprites[4].positionX = px;
		sprites[4].positionY = 0.5f - s4 * 0.5f;
		sprites[4].sizeX = BITCAST(float, 0x3d4ccccdu);
		sprites[4].sizeY = s4;
		sprites[4].topLeftU = 0.0f;
		sprites[4].topLeftV = 0.0f;
		sprites[4].bottomRightU = 1.0f;
		sprites[4].bottomRightV = 1.0f;
		AP_SET4(sprites[5].colour.m_Vector, 0.25f, 0.25f, 0.25f, s4 * k02);
	}
	{
		sprites[5].positionX = (float)(0.8999999761581421 - sin((double)m_animCounter2) * 1.5);
		sprites[5].positionY = 0.5f - (1.0f - g_TutSimSpeed) * 0.5f;
		sprites[5].sizeX = (float)(sin((double)m_animCounter2) * 0.25 + 0.10000000149011612);
		float s5 = 1.0f - g_TutSimSpeed;
		sprites[5].sizeY = s5;
		sprites[5].topLeftU = 0.0f;
		sprites[5].topLeftV = 0.0f;
		sprites[5].bottomRightU = 1.0f;
		sprites[5].bottomRightV = 1.0f;
		AP_SET4(sprites[6].colour.m_Vector, k02, BITCAST(float, 0x3de147aeu), BITCAST(float, 0x3d0f5c29u), s5 * k02);
	}
	{
		double sn = sin((double)(1.0f - m_animCounter));
		sprites[6].positionX = (float)((sn + sn) - 0.20000000298023224);
		float s6 = 1.0f - g_TutSimSpeed;
		sprites[6].sizeX = BITCAST(float, 0x3e0f5c29u);
		sprites[6].sizeY = s6;
		sprites[6].topLeftU = 0.0f;
		sprites[6].topLeftV = 0.0f;
		sprites[6].bottomRightU = 1.0f;
		sprites[6].bottomRightV = 1.0f;
		sprites[6].positionY = 0.5f - s6 * 0.5f;
	}
	struct SSpriteInstance instance[2];
	for (int i = 0; i < 2; i++) {
		instance[i].materialID.handle_m = (decltype(instance[i].materialID.handle_m))0xccccccccu;
		instance[i].whichSubstance = 0;
	}
	instance[1].numSprites = 3;
	instance[0].numSprites = 4;
	instance[0].materialID.handle_m = (decltype(instance[0].materialID.handle_m))0x2c0005;
	instance[1].materialID.handle_m = (decltype(instance[1].materialID.handle_m))0x2c0006;
	instance[1].sprites = &sprites[4];
	instance[0].sprites = &sprites[0];
	CPS2Viewport *viewport = (CPS2Viewport *)piViewport.m_pPointer;
	viewport->AddSpriteInstance(&instance[1]);
	viewport->AddSpriteInstance(&instance[0]);
	CFontManager *fonts = (CFontManager *)_7hamster_g_aSingletons[10];
	ISpoolingTextManager *spooling = (ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
	RI_HTEXT hText = spooling->GetTextHandle((uint16)(this->m_message.GetMissionID() & 0xffff));
	this->m_fontSpecs.textType = hText;
	struct CAutoPtr_IViewport_int_ view{piViewport.m_pPointer};
	if (hText != (RI_HTEXT)-1) {
		uint32 textID = this->m_message.GetTextID();
		fonts->Print(view, this->m_fontSpecs, (char *)"%t", textID);
	} else if (this->m_message.GetNonLocalisedString() != nullptr) {
		char *str = this->m_message.GetNonLocalisedString();
		fonts->Print(view, this->m_fontSpecs, (char *)"%s", str);
	} else {
		fonts->Print(view, this->m_fontSpecs, (char *)"%s", (char *)"no localised or non-localised string available");
	}
}

// 0x1bd480 CLifeNode_TutorialMessage::CalculateTextBox
void CLifeNode_TutorialMessage::CalculateTextBox() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dimensions;
	// MAreal left;
	// MAreal right;
	// MAreal top;
	// MAreal btm;
	CFontManager *fonts = (CFontManager *)_7hamster_g_aSingletons[10];
	this->m_displayPositionY = this->m_positionY;
	this->m_displayWidth = this->m_width;
	this->m_displayPositionX = this->m_positionX;
	ISpoolingTextManager *spooling = (ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
	RI_HTEXT hText = spooling->GetTextHandle((uint16)(this->m_message.GetMissionID() & 0xffff));
	this->m_fontSpecs.textType = hText;
	struct MAv2 dimensions;
	if (hText != (RI_HTEXT)-1) {
		uint32 textID = this->m_message.GetTextID();
		dimensions = fonts->GetDimensions(true, this->m_fontSpecs, (char *)"%t", textID);
	} else if (this->m_message.GetNonLocalisedString() != nullptr) {
		char *str = this->m_message.GetNonLocalisedString();
		dimensions = fonts->GetDimensions(true, this->m_fontSpecs, (char *)"%s", str);
	} else {
		dimensions = fonts->GetDimensions(true, this->m_fontSpecs, (char *)"%s", (char *)"no localised or non-localised string available");
	}
	float dx = AP_F4(dimensions.m_Vector)[0], dy = AP_F4(dimensions.m_Vector)[1];
	float left = this->m_positionX - dx * 0.5f;
	float right = left + this->m_width;
	const float k09a = BITCAST(float, 0x3f666667u), k01 = BITCAST(float, 0x3dcccccdu), k09 = BITCAST(float, 0x3f666666u);
	if (k09a < right)
		this->m_displayPositionX = this->m_displayPositionX - (right - k09a);
	if (left < k01) {
		this->m_displayWidth = this->m_displayWidth - (k01 - left);
		this->m_displayPositionX = dx * 0.5f + k01;
	}
	float top = this->m_positionY - dy * 0.5f;
	if (k09 < top)
		this->m_displayPositionY = this->m_displayPositionY - ((top + dy) - k09);
	this->m_displayPositionX = this->m_displayPositionX - dx * 0.5f;
	this->m_displayPositionY = this->m_displayPositionY - dy * 0.5f;
}

// 0x1bd738 life_node_tutorialText::ResetTutorialTextChain
void life_node_tutorialText__ResetTutorialTextChain() {
                    /* end of inlined section */
  g_TutSimSpeed = 1.0f;
  g_TutTextChain = nullptr;
  g_TutorialForcedAlpha = 1.0f;
  return;
}

// 0x1bd760 CLifeNode_TutorialMessage::OnEnable
void CLifeNode_TutorialMessage::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_TutorialMessage *tuttext;
  bool isEnabled;
  CLifeNode_TutorialMessage *tuttext;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    this->m_bActive = true;
    if (g_TutTextChain == nullptr) {
      g_TutTextChain = this;
      this->m_ChainNext = nullptr;
      this->m_ChainLast = nullptr;
      ((CGameSoundManager *)(_7hamster_g_aSingletons[ESingletonType_GameSoundManager]))->Pause();
      ((COneTimeSound *)(&this->m_Sound))->Trigger(0xb4, 3, 1.0f, 1.0f);
    }
    else {
      tuttext = g_TutTextChain;
      if (g_TutTextChain->m_ChainNext != nullptr) {
        for (tuttext = g_TutTextChain->m_ChainNext; tuttext->m_ChainNext != nullptr; tuttext = tuttext->m_ChainNext) {
        }
      }
      tuttext->m_ChainNext = this;
      this->m_ChainLast = tuttext;
      this->m_ChainNext = nullptr;
    }
    ((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->AddTimeFrame((ITimeFrame *)this, 120.0f);
    this->m_InternalState = eTUTTEXTSTATE_INQUE;
  }
  return;
}

// 0x1bd850 CLifeNode_TutorialMessage::OnUpdate
int CLifeNode_TutorialMessage::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

