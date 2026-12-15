// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Animation/02.12/Animation/src/canimationinterpolator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/canimationinterpolator.cpp
#include "dpl.h"
#include "ee_fpu.h"   // ee_div: div.s rounds to nearest
#include <math.h>

// m_InterpolatorFlags bits.
static const uint8_t kInputDrivenBlendingFlag = 0x1;  // input-driven blending mode
static const uint8_t kInputDrivenFlag = 0x2;          // input-driven mode
static const uint8_t kForwardsFlag = 0x10;            // CInterpolator: playing forward
static const uint8_t kStopFlag = 0x20;                // animation stopped
static const uint8_t kBlendingOutFlag = 0x40;         // blending out

static const MAreal kEpsilon = 1e-05f;                // 0x3727c5ac

// PS2 EE FPU: every result is truncated toward zero (the x86 default rounds to nearest).
static inline MAreal ps2Fpu(double d) {
	float f = (float)d;
	if (fabs((double)f) > fabs(d)) {
		f = nextafterf(f, 0.0f);
	}
	return f;
}

static inline MAreal ps2Add(MAreal a, MAreal b) {
	return ps2Fpu((double)a + (double)b);
}

static inline MAreal ps2Sub(MAreal a, MAreal b) {
	return ps2Fpu((double)a - (double)b);
}

static inline MAreal ps2Mul(MAreal a, MAreal b) {
	return ps2Fpu((double)a * (double)b);
}

static inline MAreal ps2Div(MAreal a, MAreal b) {
	return ee_div(a, b);   // div.s: rounded to nearest, x/0 = +-max
}

// 0x37fab0 CAnimationInterpolator::Step
void CAnimationInterpolator::Step(MAreal elapsed_time) {
	if ((this->m_InterpolatorFlags & kInputDrivenFlag) == 0) {
		CInterpolator::Step(elapsed_time);
	}
	uint8_t flags = this->m_InterpolatorFlags;
	if (!(kEpsilon <= this->m_blendOutTime) || (flags & kBlendingOutFlag) != 0) {
		// Straight to the final timers.
	} else if ((flags & kInputDrivenBlendingFlag) != 0) {
		return;
	} else {
		if (!this->IsRepeating() && (flags & kInputDrivenFlag) == 0) {
		// Decide whether this frame starts the blend out.
		bool startsBlendOut = false;
		MAreal blendOutTime = 0.0f;
		if (ps2Sub(this->m_duration, kEpsilon) <= this->m_interpolator_time) {
			if (this->IsPlayingForward()) {
				blendOutTime = this->m_blendOutTime;
				startsBlendOut = true;
			}
		}
		if (!startsBlendOut) {
			if (this->m_interpolator_time <= kEpsilon) {
				if (!this->IsPlayingForward()) {
					blendOutTime = this->m_blendOutTime;
					startsBlendOut = true;
				}
			}
		}
		if (startsBlendOut && 0.0f < blendOutTime) {
			this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags | kBlendingOutFlag);
			if (this->IsInInputDrivenBlendingMode()) {
				this->SetTimeDrivenBlend();
				this->m_blendOutTimer = ps2Mul(this->m_blendOutTime, ps2Sub(1.0f, this->m_inputAlpha));
			}
		}
		}
		// asm 0x37fbf0: reached also when IsRepeating() or the input-driven flag skipped the block above
		flags = this->m_InterpolatorFlags;
		if ((flags & kInputDrivenFlag) != 0 && (flags & kStopFlag) != 0 && 0.0f < this->m_blendOutTime) {
			this->m_InterpolatorFlags = (uint8_t)(flags | kBlendingOutFlag);
			if (this->IsInInputDrivenBlendingMode()) {
				this->SetTimeDrivenBlend();
				this->m_blendOutTimer = ps2Mul(this->m_blendOutTime, ps2Sub(1.0f, this->m_inputAlpha));
			}
		}
	}
	flags = this->m_InterpolatorFlags;
	if ((flags & kInputDrivenBlendingFlag) == 0) {
		if (this->m_blendTimer <= ps2Add(this->m_blendTime, kEpsilon)) {
			this->m_blendTimer = ps2Add(this->m_blendTimer, elapsed_time);
		} else if ((flags & kBlendingOutFlag) != 0) {
			this->m_blendOutTimer = ps2Add(this->m_blendOutTimer, elapsed_time);
		}
	}
}

// 0x37fcd8 CAnimationInterpolator::Initialise
void CAnimationInterpolator::Initialise(MAreal duration) {
	this->m_blendTime = 0.0f;
	this->m_inputBlend = -1.0f;
	this->m_blendTimer = 0.0f;
	this->m_blendOutTime = 0.0f;
	this->m_blendOutTimer = 0.0f;
	this->m_inputAlpha = -1.0f;
	CInterpolator::Initialise(duration);
}

// 0x37fd18 CAnimationInterpolator::SkipBlendIn
void CAnimationInterpolator::SkipBlendIn() {
	this->m_blendTimer = this->m_blendTime;
}

// 0x37fd28 CAnimationInterpolator::SetBlendInTime
void CAnimationInterpolator::SetBlendInTime(MAreal blendTime) {
	this->m_blendTime = blendTime;
}

// 0x37fd30 CAnimationInterpolator::SetBlendOutTime
void CAnimationInterpolator::SetBlendOutTime(MAreal blendTime) {
	this->m_blendOutTime = blendTime;
}

// 0x37fd38 CAnimationInterpolator::GetBlendOutTime
MAreal CAnimationInterpolator::GetBlendOutTime() {
	return this->m_blendOutTime;
}

// 0x37fd40 CAnimationInterpolator::GetBlendAlpha
MAreal CAnimationInterpolator::GetBlendAlpha() {
	if (this->IsInInputDrivenBlendingMode()) {
		return this->m_inputBlend;
	}
	MAreal result;
	MAreal blendInEnd = ps2Add(this->m_blendTime, kEpsilon);
	if (this->m_blendTimer <= blendInEnd) {
		result = 1.0f;
		if (this->m_blendTime != 0.0f) {
			result = ps2Div(this->m_blendTimer, blendInEnd);
		}
	} else {
		result = 1.0f;
		if (0.0f < this->m_blendOutTime) {
			result = ps2Sub(1.0f, ps2Div(this->m_blendOutTimer, this->m_blendOutTime));
		}
	}
	if (result < 0.0f) {
		result = 0.0f;
	}
	return result;
}

// 0x37fe10 CAnimationInterpolator::SetAlpha
void CAnimationInterpolator::SetAlpha(MAreal inputAlpha) {
	uint8_t flags;
	if (this->m_inputAlpha <= inputAlpha && this->IsPlayingForward()) {
		flags = (uint8_t)(this->m_InterpolatorFlags | kForwardsFlag);
	} else {
		flags = (uint8_t)(this->m_InterpolatorFlags & 0xef);
	}
	this->m_InterpolatorFlags = flags;
	this->m_inputAlpha = inputAlpha;
}

// 0x37fe78 CAnimationInterpolator::StopAnimation
void CAnimationInterpolator::StopAnimation() {
	this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags | kStopFlag);
}

// 0x37fe88 CAnimationInterpolator::IsAnimationStopped
bool CAnimationInterpolator::IsAnimationStopped() {
	return ((this->m_InterpolatorFlags >> 5) & 1) != 0;
}

// 0x37fe98 CAnimationInterpolator::StartBlendingOut
void CAnimationInterpolator::StartBlendingOut() {
	if (0.0f < this->m_blendOutTime) {
		this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags | kBlendingOutFlag);
		if (this->IsInInputDrivenBlendingMode()) {
			this->SetTimeDrivenBlend();
			this->m_blendOutTimer = ps2Mul(this->m_blendOutTime, ps2Sub(1.0f, this->m_inputAlpha));
		}
	}
}

// 0x37ff10 CAnimationInterpolator::IsBlendingOut
bool CAnimationInterpolator::IsBlendingOut() {
	return ((this->m_InterpolatorFlags >> 6) & 1) != 0;
}

// 0x37ff20 CAnimationInterpolator::GetAlpha
MAreal CAnimationInterpolator::GetAlpha() {
	if (this->IsInInputDrivenMode()) {
		return this->m_inputAlpha;
	}
	return CInterpolator::GetAlpha();
}

// 0x37ff60 CAnimationInterpolator::SwitchToInputDrivenMode
void CAnimationInterpolator::SwitchToInputDrivenMode() {
	this->m_inputAlpha = CInterpolator::GetAlpha();
	this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags | kInputDrivenFlag);
}

// 0x37ff98 CAnimationInterpolator::SwitchToTimeDrivenMode
void CAnimationInterpolator::SwitchToTimeDrivenMode() {
	MAreal time = ps2Mul(this->m_inputAlpha, this->m_duration);
	this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags & 0xfd);
	this->m_interpolator_time = time;
}

// 0x37ffb8 CAnimationInterpolator::IsInInputDrivenMode
bool CAnimationInterpolator::IsInInputDrivenMode() {
	return ((this->m_InterpolatorFlags >> 1) & 1) != 0;
}

// 0x37ffd0 CAnimationInterpolator::SetTimeDrivenBlend
void CAnimationInterpolator::SetTimeDrivenBlend() {
	uint8_t flags = this->m_InterpolatorFlags;
	this->m_InterpolatorFlags = (uint8_t)(flags & 0xfe);
	if ((flags & kBlendingOutFlag) == 0) {
		this->m_blendTimer = ps2Mul(this->m_inputBlend, this->m_blendTime);
	} else {
		this->m_blendTimer = ps2Add(this->m_blendTime, kEpsilon);
	}
}

// 0x380020 CAnimationInterpolator::IsInInputDrivenBlendingMode
bool CAnimationInterpolator::IsInInputDrivenBlendingMode() {
	return (this->m_InterpolatorFlags & kInputDrivenBlendingFlag) != 0;
}
