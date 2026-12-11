// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_EXPLOSIONCAMERAEFFECT_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_EXPLOSIONCAMERAEFFECT_H

struct ExplosionCameraEffect {
private:
	bool m_running;
	float m_totalTime;
	float m_timeRemaining;
	float m_violence;
	float m_blur;
	float m_xRandom;
	float m_yRandom;
	float m_zRandom;
	
public:
	ExplosionCameraEffect& operator=();
	ExplosionCameraEffect();
	ExplosionCameraEffect();
	bool Reset();
	bool Initilize(float time, float violence, float blur);
	bool Running();
	bool Calculate(float timeElapsed, MAm4 &addativeCameraMatrix);
	float GetBlur();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_EXPLOSIONCAMERAEFFECT_H
