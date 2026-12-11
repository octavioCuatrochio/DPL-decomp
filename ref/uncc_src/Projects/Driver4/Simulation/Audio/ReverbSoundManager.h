// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_REVERBSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_REVERBSOUNDMANAGER_H

struct CReverbSoundManager {
private:
	EReverbMode m_defaultReverb;
	float m_defaultDepth;
	float m_defaultDelay;
	float m_defaultFeedback;
	EReverbMode m_currentReverb;
	CNumberSlew m_currentDepth;
	float m_currentDelay;
	float m_currentFeedback;
	
public:
	CReverbSoundManager& operator=();
	CReverbSoundManager();
	CReverbSoundManager();
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step(MAv4ref camera, uint32 loadBalance);
	void Silence();
	void PausedStep();
};

extern CSingleton<CReverbSoundManager,ESingletonType_ReverbSoundManager,ECageType_End> singleton_ReverbSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<CReverbSoundManager, CReverbSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_ReverbSoundManager.cppKTaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_REVERBSOUNDMANAGER_H
