// STATUS: NOT STARTED

#include "CountDownClock.h"

struct SHamsterObject_OnHeap<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock> {
	SHamsterObject_OnHeap<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock>,hamster::SHamsterObject_InCage<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock,ECageType_End> > : SHamsterObject_OnHeap<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock> {
};

struct CHamsterObject<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock>,hamster::SHamsterObject_InCage<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock,ECageType_End> > {
};

struct CSingleton<CCountdownClock,ESingletonType_CountdownClock,ECageType_End> : CHamsterObject<CCountdownClock,hamster::ESingletonType,ESingletonType_CountdownClock,CCountdownClock,ECageType_End> {
};

CSingleton<CCountdownClock,ESingletonType_CountdownClock,ECageType_End> singleton_countdownClock;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CCountdownClock::Initialise() {}

void CCountdownClock::Enable(bool bEnable) {}

bool CCountdownClock::IsEnabled() {}

bool CCountdownClock::IsPersisted() {}

void CCountdownClock::Persisted(bool bYesNo) {}

void CCountdownClock::SetRefTime(float fPausedTime, float fCurrTime) {}

void CCountdownClock::Pause(bool bPause) {
	float fCurrTime;
	CCountdownClock *this;
	float fPausedTime;
	float fCurrTime;
}

void CCountdownClock::CountUp(bool bCountUp) {
	float fCurrTime;
	CCountdownClock *this;
	float fPausedTime;
	float fCurrTime;
}

float CCountdownClock::GetTime() {}

float CCountdownClock::GetTime(float fGameTime) {}

void CCountdownClock::SetTime(float fTime) {
	CCountdownClock *this;
	float fPausedTime;
	float fCurrTime;
}

bool CCountdownClock::FlushTimeIsUp() {
	CCountdownClock *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CCountdownClock, CCountdownClock>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_CountDownClock.cppCGaaaa() {}
