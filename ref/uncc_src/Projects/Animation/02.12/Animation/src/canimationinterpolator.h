// STATUS: NOT STARTED

#ifndef PROJECTS_ANIMATION_02_12_ANIMATION_SRC_CANIMATIONINTERPOLATOR_H
#define PROJECTS_ANIMATION_02_12_ANIMATION_SRC_CANIMATIONINTERPOLATOR_H

struct CAnimationInterpolator : CInterpolator {
private:
	MAreal m_blendTime;
	MAreal m_blendTimer;
	MAreal m_blendOutTime;
	MAreal m_blendOutTimer;
	MAreal m_inputAlpha;
	MAreal m_inputBlend;
	static uint8 InputDrivenBlendingFlag_Mask;
	static uint8 InputDrivenFlag_Mask;
	static uint8 DisabledFlag_Mask;
	static uint8 StopFlagMask;
	static uint8 BlendingOutFlagMask;
	
public:
	CAnimationInterpolator& operator=();
	CAnimationInterpolator();
	CAnimationInterpolator();
	void Initialise(MAreal duration);
	void SkipBlendIn();
	void SetBlendInTime(MAreal blendTime);
	MAreal GetBlendInTime();
	void SetBlendOutTime(MAreal blendTime);
	MAreal GetBlendOutTime();
	MAreal GetBlendAlpha();
	bool IsDisabled();
	void DisableAnimation();
	MAreal GetAlpha();
	void StopAnimation();
	bool IsAnimationStopped();
	void StartBlendingOut();
	bool IsBlendingOut();
	void SetAlpha(MAreal inputAlpha);
	void SwitchToInputDrivenMode();
	void SwitchToTimeDrivenMode();
	bool IsInInputDrivenMode();
	void SetInputDrivenBlend(MAreal t);
	void SetTimeDrivenBlend();
	bool IsInInputDrivenBlendingMode();
	bool IsBlendingIn();
	void Step(MAreal elapsed_time);
};

#endif // PROJECTS_ANIMATION_02_12_ANIMATION_SRC_CANIMATIONINTERPOLATOR_H
