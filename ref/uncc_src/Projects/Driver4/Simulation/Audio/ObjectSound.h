// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_OBJECTSOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_OBJECTSOUND_H

struct CObjectSound {
private:
	CAutoPtr<ISound3D,int> m_piChannel;
	MAv4 m_pos;
	
public:
	CObjectSound& operator=();
	CObjectSound();
private:
	static void SoundCallback(/* parameters unknown */);
public:
	CObjectSound();
	CObjectSound(CObjectSound*, int, void);
	void Trigger(SObjectSound &sObject);
	void Stop();
	bool InUse();
};

struct SObjectSound {
	MAv4 pos;
	int16 bank;
	int8 sample;
	int8 unused;
	float volume;
	float pitch;
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CObjectSound::~CObjectSound(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_OBJECTSOUND_H
