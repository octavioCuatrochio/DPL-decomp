// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/LifeSystemCommentLog.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeSystemCommentLog.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x18c868 CLifeSystemCommentLog::Initialise
void CLifeSystemCommentLog::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeSystemCommentLog *pToCopy;
	// struct CLifeSystemCommentLog *from;
	// struct CLifeSystemCommentLog *p;
	// struct IDrawToViewport *from;
	CAutoPtr_IUserCommand_int_ cmd;
	cmd.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->RegisterCommand(cmd);
	m_fTimer = 0.0f;
	CAutoPtr_IDrawToViewport_int_ draw;
	draw.m_pPointer = static_cast<IDrawToViewport *>(this);
	((CGenericViewport *)_7hamster_g_aSingletons[ESingletonType_GenericViewport])->RegisterViewport(draw);
}

// 0x18c8d8 CLifeSystemCommentLog::~CLifeSystemCommentLog
CLifeSystemCommentLog::~CLifeSystemCommentLog() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeSystemCommentLog *pToCopy;
	// struct CLifeSystemCommentLog *from;
	// struct CLifeSystemCommentLog *p;
	// struct IDrawToViewport *from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeSystemCommentLog__MissionComment_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeSystemCommentLog__MissionComment_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	// PS2: vtable stores of the base classes
	CAutoPtr_IDrawToViewport_int_ draw;
	draw.m_pPointer = static_cast<IDrawToViewport *>(this);
	((CGenericViewport *)_7hamster_g_aSingletons[ESingletonType_GenericViewport])->UnregisterViewport(draw);
	CAutoPtr_IUserCommand_int_ cmd;
	cmd.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->UnregisterCommand(cmd);
	using Node = fuz_inline::node_t<decltype(m_MissionComments)>;
	for (fixed_list_node_pointers *p = m_MissionComments.m_end.next; p != &m_MissionComments.m_end;) {
		fixed_list_node_pointers *next = p->next;
		fuz_inline::value<Node>(p).localisedString.~LocalisedString();
		p = next;
	}
	// the PS2 deleting-destructor flag (__in_chrg & 1 -> delete) is C++ `delete`
}

// 0x18c9c8 CLifeSystemCommentLog::Enable
void CLifeSystemCommentLog::Enable(bool bEnable) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeSystemCommentLog *pToCopy;
	// struct CLifeSystemCommentLog *from;
	// struct CLifeSystemCommentLog *p;
	// struct IDrawToViewport *from;
  if (bEnable) {
    ((CGenericViewport *)(_7hamster_g_aSingletons[0x7f]))->RegisterViewport(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
  }
  else {
    ((CGenericViewport *)(_7hamster_g_aSingletons[0x7f]))->UnregisterViewport(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
  }
  return;
}

// 0x18ca28 CLifeSystemCommentLog::AddMissionComment
void CLifeSystemCommentLog::AddMissionComment(struct LocalisedString localisedString, float fTime, bool fadeOut) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MissionComment comment;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *new_node;
	MissionComment comment;
	comment.iPriority = 1;
	comment.fStartTime = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
	comment.fTime = fTime;
	comment.localisedString.operator=(localisedString);
	comment.allowFade = fadeOut;
	using Node = fuz_inline::node_t<decltype(m_MissionComments)>;
	if (m_MissionComments.m_allocator.m_size == 5) {
		fixed_list_node_pointers *last = m_MissionComments.m_end.prev;
		fixed_list_node_pointers *newBack = last->prev;
		fuz_inline::value<Node>(last).localisedString.~LocalisedString();
		last->prev = m_MissionComments.m_allocator.m_next_free;
		m_MissionComments.m_allocator.m_next_free = last;
		size_t size = m_MissionComments.m_allocator.m_size;
		m_MissionComments.m_allocator.m_num_freed = m_MissionComments.m_allocator.m_num_freed + 1;
		m_MissionComments.m_allocator.m_size = size - 1;
		newBack->next = &m_MissionComments.m_end;
		m_MissionComments.m_end.prev = newBack;
	}
	fixed_list_node_pointers *node = m_MissionComments.m_allocator.allocate(comment);
	node->next = &m_MissionComments.m_end;
	node->prev = m_MissionComments.m_end.prev;
	m_MissionComments.m_end.prev->next = node;
	m_MissionComments.m_end.prev = node;
}

// 0x18cb70 CLifeSystemCommentLog::RemoveMissionComment
void CLifeSystemCommentLog::RemoveMissionComment(struct LocalisedString localisedString) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeSystemCommentLog__MissionComment_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterator;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	using Node = fuz_inline::node_t<decltype(m_MissionComments)>;
	fixed_list_node_pointers *p = m_MissionComments.m_end.next;
	while (p != &m_MissionComments.m_end) {
		if (fuz_inline::value<Node>(p).localisedString.operator==(localisedString)) {
			fixed_list_node_pointers *prev = p->prev;
			fixed_list_node_pointers *next = p->next;
			prev->next = next;
			next->prev = prev;
			fuz_inline::value<Node>(p).localisedString.~LocalisedString();
			p->prev = m_MissionComments.m_allocator.m_next_free;
			m_MissionComments.m_allocator.m_next_free = p;
			size_t size = m_MissionComments.m_allocator.m_size;
			m_MissionComments.m_allocator.m_num_freed = m_MissionComments.m_allocator.m_num_freed + 1;
			m_MissionComments.m_allocator.m_size = size - 1;
			p = next;
		} else {
			p = p->next;
		}
	}
}

// 0x18cc38 CLifeSystemCommentLog::Draw
void CLifeSystemCommentLog::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float alphamod;
	// struct FontSpecs specs;
	// struct MAv2 dimensions;
	// uint128_t t2;
	// uint128_t t1;
	// RI_HTEXT texttype;
	// struct Sprite sprite;
	// struct SSpriteInstance instance;
	// float fTimeLeft;
	CFontManager *fontManager = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
	bool dead = false;
	if (player != nullptr) {
		if (player->GetCharacter().m_pPointer != nullptr) {
			dead = player->GetCharacter().m_pPointer->IsDead();
		}
	}
	if (dead) {
		DeadPlayerAlphaMod = DeadPlayerAlphaMod - 0.033333335f;
		if (DeadPlayerAlphaMod < 0.0f) DeadPlayerAlphaMod = 0.0f;
	} else {
		DeadPlayerAlphaMod = 1.0f;
	}
	float alpha = g_TutorialForcedAlpha * DeadPlayerAlphaMod;
	FontSpecs specs;
	float specColour[4] = {1.0f, 1.0f, 1.0f, alpha};
	memcpy(&specs.colour, specColour, 16);
	specs.justify = EJustify_Centered;
	specs.yScale = 1.0f;
	specs.x = 0.1f;
	specs.y = 0.34f;
	specs.w = 0.8f;
	specs.spacing = 0.0f;
	specs.fontType = 0;
	specs.textType = 0;
	specs.flags = 0;
	specs.xScale = 1.0f;
	if (m_MissionComments.m_allocator.m_size == 0) return;
	using Node = fuz_inline::node_t<decltype(m_MissionComments)>;
	MissionComment &comment = fuz_inline::value<Node>(m_MissionComments.m_end.next);
	LocalisedString &text = comment.localisedString;
	ISpoolingTextManager *spooling = (ISpoolingTextManager *)_7hamster_g_aSingletons[ESingletonType_SpoolingTextManager];
	specs.textType = spooling->GetTextHandle((uint16)(text.GetMissionID() & 0xffff));
	MAv2 dimensions;
	if (specs.textType == (RI_HTEXT)-1) {
		if (text.GetUTFString() != nullptr) {
			dimensions = fontManager->GetDimensions(true, specs, text.GetUTFString());
		} else if (text.GetNonLocalisedString() != nullptr) {
			dimensions = fontManager->GetDimensions(true, specs, (char *)"%s", text.GetNonLocalisedString());  // $9 = the string
		} else {
			dimensions = fontManager->GetDimensions(true, specs, (char *)"%s", (char *)"no localised or non-localised string available");
		}
	} else {
		dimensions = fontManager->GetDimensions(true, specs, text.GetTextID());
	}
	float dim[2];
	memcpy(dim, &dimensions, 8);
	specs.y = specs.y - dim[1];
	Sprite sprite;
	memcpy(&sprite.colour, &missionText_colour, 16);
	sprite.positionY = specs.y - 0.016666668f;
	sprite.sizeY = dim[1] + 0.050000004f;
	float spriteColour[4];
	memcpy(spriteColour, &sprite.colour, 16);
	spriteColour[3] = spriteColour[3] * alpha;
	memcpy(&sprite.colour, spriteColour, 16);
	sprite.bottomRightV = 1.0f;
	sprite.positionX = 0.0f;
	sprite.sizeX = 1.0f;
	sprite.bottomRightU = 1.0f;
	sprite.topLeftU = 0.0f;
	sprite.topLeftV = 0.0f;
	SSpriteInstance instance;
	instance.numSprites = 1;
	instance.materialID.handle_m = 0xffff0037;
	instance.sprites = &sprite;
	instance.whichSubstance = 0;
	if (comment.allowFade != false) {
		float remaining = comment.fTime - ((float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f - comment.fStartTime);
		if (remaining < 0.0f) remaining = 0.0f;
		if (remaining < 0.5f) {
			specColour[3] = fabsf(remaining + remaining);
			spriteColour[3] = fabsf(remaining * 0.8f);
			memcpy(&specs.colour, specColour, 16);
			memcpy(&sprite.colour, spriteColour, 16);
		}
	}
	memcpy(specColour, &specs.colour, 16);
	specColour[3] = specColour[3] * alpha;
	memcpy(&specs.colour, specColour, 16);
	memcpy(spriteColour, &sprite.colour, 16);
	spriteColour[3] = spriteColour[3] * alpha;
	memcpy(&sprite.colour, spriteColour, 16);
	if (specs.textType == (RI_HTEXT)-1) {
		if (text.GetUTFString() != nullptr) {
			fontManager->DebugPrint(piViewport, specs, text.GetUTFString());
		} else if (text.GetNonLocalisedString() != nullptr) {
			fontManager->DebugPrint(piViewport, specs, text.GetNonLocalisedString());
		} else {
			fontManager->DebugPrint(piViewport, specs, (char *)"no localised or non-localised string available");
		}
	} else {
		((IFontManager *)fontManager)->Print(piViewport, specs, text.GetTextID());
	}
	piViewport.m_pPointer->AddSpriteInstance(&instance);
}

// 0x18d2e8 CLifeSystemCommentLog::ProcessCommand
void CLifeSystemCommentLog::ProcessCommand(char *unused0, char *szCommand) {
	if (strcasecmp(unused0, "complete") == 0 || strcasecmp(unused0, "fail") == 0 || strcasecmp(unused0, "restart") == 0 || strcasecmp(unused0, "missionend") == 0) {
		ClearMessages();
	}
}

// 0x18d370 CLifeSystemCommentLog::ClearMessages
void CLifeSystemCommentLog::ClearMessages() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *prev2;
  size_t sVar3;
  int iVar4;
  
  iVar4 = (this->m_MissionComments).m_allocator.m_size - 1;
  if (iVar4 != -1) {
    do {
      pfVar1 = (this->m_MissionComments).m_end.prev;
      iVar4 = iVar4 + -1;
      prev2 = pfVar1->prev;
      (((LocalisedString *)&pfVar1[2].next))->~LocalisedString();
      pfVar1->prev = (this->m_MissionComments).m_allocator.m_next_free;
      (this->m_MissionComments).m_allocator.m_next_free = pfVar1;
      sVar3 = (this->m_MissionComments).m_allocator.m_size;
      (this->m_MissionComments).m_allocator.m_num_freed =
           (this->m_MissionComments).m_allocator.m_num_freed + 1;
      (this->m_MissionComments).m_allocator.m_size = sVar3 - 1;
      prev2->next = &(this->m_MissionComments).m_end;
      (this->m_MissionComments).m_end.prev = prev2;
    } while (iVar4 != -1);
  }
  return;
}

// 0x18d428 CLifeSystemCommentLog::Step
void CLifeSystemCommentLog::Step() {
  return;
}

// 0x18d430 CLifeSystemCommentLog::MessageDisplaying
bool CLifeSystemCommentLog::MessageDisplaying(struct LocalisedString localisedString) {
	using Node = fuz_inline::node_t<decltype(m_MissionComments)>;
	return fuz_inline::value<Node>(m_MissionComments.m_end.next).localisedString.operator==(localisedString);
}

