// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_SKIDSOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_SKIDSOUND_H

struct CSkidSound {
private:
	CAutoPtr<IWheelSoundManager,int> m_piManager;
	CSound3DWrapper m_cSkid;
	int m_sample;
	MAv4 m_position;
	MAv4 m_velocity;
	uint32 m_vehicleType;
	
public:
	CSkidSound& operator=();
	CSkidSound();
	CSkidSound();
	CSkidSound(CSkidSound*, int, void);
	bool Start(VEHICLE_SOUND_DATA &data, uint32 vehicleType);
	void Stop();
	void Update(VEHICLE_SOUND_DATA &data);
	void Commit();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSkidSound::~CSkidSound(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_SKIDSOUND_H
