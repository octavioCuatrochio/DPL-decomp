// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_ONETIMESPOOLEDSOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_ONETIMESPOOLEDSOUND_H

struct COneTimeSpooledSound {
private:
	MAv4 m_position;
	MAv4 m_velocity;
	MAv4 *m_pPosition;
	MAv4 *m_pVelocity;
	CAutoPtr<ISound3D,int> m_piChannel;
	CAutoPtr<const IMovingObject,int> m_piObject;
	int m_iBank;
	int m_iSample;
	float m_fVolume;
	bool m_bRequest;
	bool m_bSpooled;
	bool m_bRegistered;
	bool m_bPresent;
	bool m_bPlaying;
	
public:
	COneTimeSpooledSound& operator=();
	COneTimeSpooledSound();
private:
	void Release();
	static void SoundCallback(/* parameters unknown */);
public:
	COneTimeSpooledSound();
	COneTimeSpooledSound(COneTimeSpooledSound*, int, void);
	void RequestBank(int bank);
	bool IsBankPresent();
	void Trigger3D(int sample, float volume, MAv4ref position, MAv4ref velocity);
	void Trigger3D();
	void Trigger2D(int sample, float volume);
	void TriggerVocal(int sample, float volume);
	void Step();
	void Stop();
	void SetPosition();
	void SetVelocity();
	bool InUse();
	bool HasStarted();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void COneTimeSpooledSound::~COneTimeSpooledSound(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_ONETIMESPOOLEDSOUND_H
