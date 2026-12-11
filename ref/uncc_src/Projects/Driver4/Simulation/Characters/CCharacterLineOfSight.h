// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERLINEOFSIGHT_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERLINEOFSIGHT_H

struct CCharacterLineOfSight {
	static float MaxLOSAngle;
private:
	MAv4 m_v4LineOfSight;
	MAv4 m_v4LineOfSightLast;
	MAreal m_desiredPitch;
	MAreal m_fCurrentLOSPitch;
	MAreal m_fMaxLOSPitch;
	MAreal m_fLastStepTime;
	
public:
	CCharacterLineOfSight& operator=();
	CCharacterLineOfSight();
	static MAreal GetDefaultMaxPitch(/* parameters unknown */);
	CCharacterLineOfSight();
	void Initialise(MAreal fMaxPitch);
	void Step(MAreal fHeading);
	void Update(MAreal fHeading);
	void SetDesiredPitch(MAreal fPitch);
	MAreal GetCurrentPitch();
	MAreal GetDesiredPitch();
	MAreal GetCurrentPitch();
	MAreal GetDesiredPitch();
	MAreal GetMaximumPitch();
	MAv4& GetLineOfSight(float fStepFraction);
	MAv4 GetLineOfSight();
	MAv4 GetLineOfSightInterp();
};

extern float CCharacterLineOfSight::MaxLOSAngle;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERLINEOFSIGHT_H
