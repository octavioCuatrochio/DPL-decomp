// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_ONETIMESOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_ONETIMESOUND_H

struct COneTimeSound {
private:
	CAutoPtr<ISound3D,int> m_piChannel;
	MAv4 m_pos;
	MAv4 m_vel;
	
public:
	COneTimeSound& operator=();
	COneTimeSound();
private:
	static void SoundCallback(/* parameters unknown */);
public:
	COneTimeSound();
	COneTimeSound(COneTimeSound*, int, void);
	bool InUse();
	void Trigger(int bank, int sample, float pitch, float volume, MAv4ref position, MAv4ref velocity);
	void Trigger();
	void Trigger();
	void Stop();
	void SetVolume();
	void SetPitch();
	void SetPosition();
	void SetVelocity();
	MAv4 GetPosition();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void COneTimeSound::~COneTimeSound(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_ONETIMESOUND_H
