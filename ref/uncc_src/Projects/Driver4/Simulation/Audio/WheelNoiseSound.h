// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_WHEELNOISESOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_WHEELNOISESOUND_H

struct CSound3DWrapper {
private:
	CAutoPtr<ISound3D,int> m_piChannel;
public:
	MAv4 m_position;
	MAv4 m_velocity;
	MAv4 *m_pPosition;
	MAv4 *m_pVelocity;
	float m_pitch;
	float m_volume;
	int m_sample;
	int m_desiredSample;
	
	CSound3DWrapper& operator=();
	CSound3DWrapper();
private:
	static void SoundCallback(/* parameters unknown */);
public:
	CSound3DWrapper();
	CSound3DWrapper(CSound3DWrapper*, int, void);
	bool Get3DChannel();
	void Play();
	void Release();
	void Commit();
	void SetPitch();
	void SetVolume();
	bool InUse();
	void ChangeLoopingSample(CSound3DWrapper*, int, void);
};

struct CWheelNoiseSound {
private:
	CAutoPtr<IWheelSoundManager,int> m_piManager;
	CSound3DWrapper m_cWheelNoise;
	int m_sample;
	MAv4 m_position;
	MAv4 m_velocity;
	
public:
	CWheelNoiseSound& operator=();
	CWheelNoiseSound();
	CWheelNoiseSound();
	CWheelNoiseSound(CWheelNoiseSound*, int, void);
	bool Start(VEHICLE_SOUND_DATA &data);
	void Stop();
	void Update(VEHICLE_SOUND_DATA &data);
	void Commit();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CWheelNoiseSound::~CWheelNoiseSound(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_WHEELNOISESOUND_H
