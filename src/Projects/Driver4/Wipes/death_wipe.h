// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Wipes/death_wipe.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Wipes/death_wipe.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// PS2 min.s / max.s
static float psMin(float a, float b) { return (a < b) ? a : b; }
static float psMax(float a, float b) { return (a > b) ? a : b; }

static void issuePlayerDead() {
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = nullptr;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"playerDead", noSender); // vtable[5]
}

// 0x3c2e90 wipe::deathwipe::~deathwipe
wipe__deathwipe::~wipe__deathwipe() {
	g_bDisallowPauseMenuOnly = false;
	speed__SetMasterSpeedMultiplier(1.0f);
	_Q24wipe9deathwipe_static_instancecount = _Q24wipe9deathwipe_static_instancecount - 1;
	if (this->m_bComplete == false && _Q24wipe9deathwipe_static_instancecount == 0) {
		this->m_bComplete = true;
		issuePlayerDead();
	}
}

// 0x3c2f48 wipe::deathwipe::Step
bool wipe__deathwipe::Step() {
	if (g_bNoController) {
		return true;
	}
	float time = this->m_fTime + 0.008333334f;
	this->m_fTime = time;
	this->m_fAlpha = psMax(psMin(time * 0.165f, 0.5f), 0.0f);
	this->m_fBlur = psMax(psMin((3.0f - time) * 0.33333334f, 1.0f), 0.0f);
	CDeadPlayerCamera_bAllowStep = true;
	GameCamera *camera = GameCamera::GetInstance();
	camera->Step();
	CDeadPlayerCamera_bAllowStep = false;
	if (this->m_bDead == false) {
		CDeadPlayerCamera_fMotionBlur = 0.0f;
	} else {
		CDeadPlayerCamera_fMotionBlur = this->m_fBlur * 0.9f;
	}
	CDeadPlayerCamera_fSpeed = psMax(psMin(0.5f - this->m_fTime * 0.1f, 0.5f), 0.1f);
	if (3.0f <= this->m_fTime && this->m_bComplete == false) {
		this->m_bComplete = true;
		g_bDisallowPauseMenuOnly = false;
		issuePlayerDead();
	}
	if (3.0f < this->m_fTime) {
		this->m_fBlur = 0.0f;
		g_bDisallowPauseMenuOnly = false;
		speed__SetMasterSpeedMultiplier(1.0f);
	} else {
		g_bDisallowPauseMenuOnly = true;
		speed__SetMasterSpeedMultiplier(psMax(psMin(1.0f - this->m_fTime * 0.33333334f, 1.0f), 0.0f));
	}
	return true;
}

// 0x3c3138 wipe::deathwipe::Draw
void wipe__deathwipe::Draw(struct WipeDrawHelper &helper) {
	// black block, alpha = m_fAlpha
	MAv4ref colour;
	AP_SET4(colour.m_Vector, 0.0f, 0.0f, 0.0f, this->m_fAlpha);
	helper.DrawColouredBlock(0.0f, 0.0f, 1.0f, 1.0f, colour, false);
}

