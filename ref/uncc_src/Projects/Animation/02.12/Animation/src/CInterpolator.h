// STATUS: NOT STARTED

#ifndef PROJECTS_ANIMATION_02_12_ANIMATION_SRC_CINTERPOLATOR_H
#define PROJECTS_ANIMATION_02_12_ANIMATION_SRC_CINTERPOLATOR_H

struct CInterpolator {
protected:
	MAreal m_interpolator_time;
	MAreal m_duration;
	static uint8 RepeatingFlag_Mask;
	static uint8 ForwardsFlagMask;
	uint8 m_InterpolatorFlags;
	
public:
	CInterpolator& operator=();
	CInterpolator();
	CInterpolator();
	bool FinishedLooping();
	void Initialise(MAreal duration);
	MAreal GetDuration();
	void Step(MAreal elapsed_time);
	MAreal GetAlpha();
	void Repeat();
	void StopRepeating();
	bool IsRepeating();
	void RunForwards();
	void RunBackwards();
	bool IsPlayingForward();
};

#endif // PROJECTS_ANIMATION_02_12_ANIMATION_SRC_CINTERPOLATOR_H
