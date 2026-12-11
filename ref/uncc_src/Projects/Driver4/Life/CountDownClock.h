// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_COUNTDOWNCLOCK_H
#define PROJECTS_DRIVER4_LIFE_COUNTDOWNCLOCK_H

struct CCountdownClock {
private:
	float m_fReferenceTime;
	bool m_bEnabled;
	bool m_bPaused;
	bool m_bCountUp;
	bool m_bTimeIsUpFlushed;
	bool m_bPersisted;
	
public:
	CCountdownClock& operator=();
	CCountdownClock();
	CCountdownClock();
	void Initialise();
	void Enable(bool bEnable);
	bool IsEnabled();
	void Pause(bool bPause);
	void CountUp(bool bCountUp);
	void CountDown();
	void SetTime(float fTime);
	float GetTime(float fGameTime);
	float GetTime();
	void SetRefTime(float fPausedTime, float fCurrTime);
	bool FlushTimeIsUp();
	bool IsPersisted();
	void Persisted(bool bYesNo);
};

extern CSingleton<CCountdownClock,ESingletonType_CountdownClock,ECageType_End> singleton_countdownClock;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<CCountdownClock, CCountdownClock>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_CountDownClock.cppCGaaaa();

#endif // PROJECTS_DRIVER4_LIFE_COUNTDOWNCLOCK_H
