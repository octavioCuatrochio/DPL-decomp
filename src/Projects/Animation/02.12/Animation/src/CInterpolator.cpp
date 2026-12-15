// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Animation/02.12/Animation/src/CInterpolator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/CInterpolator.cpp
#include "dpl.h"
#include "ee_fpu.h"   // ee_div: div.s rounds to nearest
#include <math.h>

// Flags byte bits (PS2 constants 0x8 / 0x10).
static const uint8_t kRepeatingFlagMask = 0x8;
static const uint8_t kForwardsFlagMask = 0x10;

// PS2 EE FPU: every result is truncated toward zero (the x86 default rounds to nearest).
// Compute in double and force the float result down toward zero.
static inline float ps2Fpu(double d) {
	float f = (float)d;
	if (fabs((double)f) > fabs(d)) {
		f = nextafterf(f, 0.0f);
	}
	return f;
}

static inline float ps2Add(float a, float b) {
	return ps2Fpu((double)a + (double)b);
}

static inline float ps2Sub(float a, float b) {
	return ps2Fpu((double)a - (double)b);
}

static inline float ps2Div(float a, float b) {
	return ee_div(a, b);   // div.s: rounded to nearest, x/0 = +-max
}

// 0x380040 CInterpolator::Initialise
void CInterpolator::Initialise(MAreal duration) {
	this->m_duration = duration;
	this->m_InterpolatorFlags = 0x10;
	this->m_interpolator_time = 0.0f;
}

// 0x380058 CInterpolator::Repeat
void CInterpolator::Repeat() {
	this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags | kRepeatingFlagMask);
}

// 0x380068 CInterpolator::StopRepeating
void CInterpolator::StopRepeating() {
	if ((this->m_InterpolatorFlags & kRepeatingFlagMask) != 0) {
		this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags & 0xf7);
	}
}

// 0x380088 CInterpolator::IsRepeating
bool CInterpolator::IsRepeating() {
	return ((this->m_InterpolatorFlags >> 3) & 1) != 0;
}

// 0x380098 CInterpolator::RunForwards
void CInterpolator::RunForwards() {
	if (!this->IsPlayingForward()) {
		this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags | kForwardsFlagMask);
		if (this->m_interpolator_time == this->m_duration) {
			this->m_interpolator_time = 0.0f;
		}
	}
}

// 0x3800e8 CInterpolator::RunBackwards
void CInterpolator::RunBackwards() {
	if (this->IsPlayingForward()) {
		this->m_InterpolatorFlags = (uint8_t)(this->m_InterpolatorFlags & 0xef);
		if (this->m_interpolator_time == 0.0f) {
			this->m_interpolator_time = this->m_duration;
		}
	}
}

// 0x380138 CInterpolator::IsPlayingForward
bool CInterpolator::IsPlayingForward() {
	return ((this->m_InterpolatorFlags >> 4) & 1) != 0;
}

// 0x380148 CInterpolator::Step
void CInterpolator::Step(MAreal elapsed_time) {
	uint8_t flags = this->m_InterpolatorFlags;
	if ((flags & kForwardsFlagMask) == 0) {
		// Backwards: time decreases, wrapping by +duration while it is still <= 0.
		MAreal zero = 0.0f;
		MAreal time = ps2Sub(this->m_interpolator_time, elapsed_time);
		bool pastStart = time <= zero;
		this->m_interpolator_time = time;
		if (!pastStart) {
			return;
		}
		if ((flags & kRepeatingFlagMask) == 0) {
			return;
		}
		for (;;) {
			MAreal duration = this->m_duration;
			MAreal newTime = ps2Add(this->m_interpolator_time, duration);
			bool stillBeforeStart = newTime <= zero;
			this->m_interpolator_time = newTime;
			if (!stillBeforeStart) {
				return;
			}
			if ((this->m_InterpolatorFlags & kRepeatingFlagMask) == 0) {
				return;
			}
		}
	} else {
		// Forwards: time increases, wrapping by -duration while it is still >= duration.
		MAreal duration = this->m_duration;
		MAreal time = ps2Add(this->m_interpolator_time, elapsed_time);
		bool pastEnd = duration <= time;
		this->m_interpolator_time = time;
		if (!pastEnd) {
			return;
		}
		if ((flags & kRepeatingFlagMask) == 0) {
			return;
		}
		for (;;) {
			MAreal newTime = ps2Sub(this->m_interpolator_time, duration);
			bool stillPastEnd = duration <= newTime;
			this->m_interpolator_time = newTime;
			if (!stillPastEnd) {
				return;
			}
			if ((this->m_InterpolatorFlags & kRepeatingFlagMask) == 0) {
				return;
			}
		}
	}
}

// 0x380218 CInterpolator::GetAlpha
MAreal CInterpolator::GetAlpha() {
	MAreal time = this->m_interpolator_time;
	if (time < 0.0f) {
		return 0.0f;
	}
	if (this->m_duration <= time) {
		return 1.0f;
	}
	return ps2Div(time, this->m_duration);
}
