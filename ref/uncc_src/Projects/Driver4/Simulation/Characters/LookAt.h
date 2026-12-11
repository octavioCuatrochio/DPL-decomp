// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_LOOKAT_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_LOOKAT_H

typedef long long int long128;
typedef MAq MAqref;

struct MAq {
private:
	long128 m_Quaternion;
	
public:
	MAq& operator=(MAm3 m);
	MAq();
	static MAq construct(/* parameters unknown */);
	static MAq construct(/* parameters unknown */);
	static MAq construct(/* parameters unknown */);
	static MAq construct(/* parameters unknown */);
	static MAq construct(/* parameters unknown */);
	static MAq construct(/* parameters unknown */);
	MAq();
	MAq();
	MAq();
	MAq();
	MAq();
	MAq();
	void setId();
	void initFromVector();
	void setVector();
	void setReal();
	void getConjugate();
	MAreal normSquared();
	MAq lerp();
	MAq slerp(MAq &end, MAreal t);
	bool isUnit();
	bool isUnit();
	void getNormal();
	bool approxEqual();
	MAreal& operator[]();
	MAreal operator[]();
	MAq operator+();
	MAq& operator+=();
	MAq operator*();
	MAq& operator*=();
	MAq operator*();
	MAq& operator*=();
	MAq& operator=();
	static MAq& importFromFloatArray(/* parameters unknown */);
};

struct CLookAt {
	static CTarget s_cNoTarget;
	static MAreal s_fForever;
	static MAreal s_fNever;
	static MAreal s_fZero;
	static MAreal s_fDefaultStepTime;
	static MAreal s_fDefaultFromTime;
	static MAreal s_fDefaultToTime;
	static MAq s_qDefault;
	static MAreal s_fDefaultBound;
private:
	CAutoPtr<CTarget,int> m_pTarget;
	bool m_bBound;
	MAreal m_duration;
	MAreal m_durationTo;
	MAreal m_durationFrom;
	MAv4 m_lookat;
	MAm4 m_looking;
	MAq m_lookFrom;
	MAq m_lookIdle;
	MAv4 m_lookIdleFacing;
	MAv4 m_lookIdleUp;
	MAreal m_time;
	MAreal m_timeToFrom;
	MAreal m_fMaxBound;
	MAreal m_fCosMaxBound;
	
public:
	CLookAt& operator=();
	CLookAt();
	CLookAt();
	CLookAt(CLookAt*, int, void);
	bool IsValid(bool bReset);
	bool IsBound();
	CAutoPtr<const CTarget,int> GetTarget();
	MAv4ref GetLookAt();
	MAq GetLookFrom();
	MAq GetLookIdle();
	MAm4ref GetLooking();
	MAreal GetDuration();
	MAreal GetTime();
	MAreal GetBoundAngle();
	void Initialise(MAv4ref position, MAqref lookFrom, MAqref lookIdle, MAreal duration, bool bound, MAreal boundAng);
	void Initialise();
	void Reset(bool bFull);
	void Release();
	void Step(MAv4ref facing, MAv4ref up, MAreal dt);
	MAv4 LookAt(MAm4ref m, MAv4ref off, MAqref ori, MAqref animOri);
	MAm4 Looking(MAm4ref m, MAv4ref off, MAqref ori, MAqref anim);
};

extern MAreal CLookAt::s_fForever;
extern MAreal CLookAt::s_fNever;
extern MAreal CLookAt::s_fZero;
extern MAreal CLookAt::s_fDefaultStepTime;
extern MAreal CLookAt::s_fDefaultFromTime;
extern MAreal CLookAt::s_fDefaultToTime;
extern MAreal CLookAt::s_fDefaultBound;
extern CTarget CLookAt::s_cNoTarget;
extern MAq CLookAt::s_qDefault;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLookAt::~CLookAt(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_LookAt.cppRGaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_LOOKAT_H
