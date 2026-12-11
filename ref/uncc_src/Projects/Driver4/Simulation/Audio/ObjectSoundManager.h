// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_OBJECTSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_OBJECTSOUNDMANAGER_H

struct CObjectSoundManager {
private:
	CObjectSound m_channels[16];
	COneTimeSound m_chopper;
	int m_bank;
	int m_sample;
	float m_volume;
	
public:
	CObjectSoundManager& operator=();
	CObjectSoundManager();
	CObjectSoundManager();
	CObjectSoundManager(CObjectSoundManager*, int, void);
	void Initialise(SGameSoundHeader *pHeader);
	void Release();
	void Step();
	void Silence();
	void TriggerSample(SObjectSound &sObject);
	void StartChopper(MAv4ref position);
	void UpdateChopper(MAv4ref position);
	void StopChopper();
};

extern CSingleton<CObjectSoundManager,ESingletonType_ObjectSoundManager,ECageType_End> singleton_ObjectSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<CObjectSoundManager, CObjectSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_ObjectSoundManager.cpptnaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_OBJECTSOUNDMANAGER_H
