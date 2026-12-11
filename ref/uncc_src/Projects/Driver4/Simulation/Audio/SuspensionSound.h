// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_SUSPENSIONSOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_SUSPENSIONSOUND_H

typedef VEHICLE_SOUND_DATA2 VEHICLE_SOUND_DATA;

struct CSuspensionSound {
private:
	SSuspensionSpec *m_psSuspensionSpec;
	COneTimeSound m_cSuspension[2];
	MAv4 m_position;
	MAv4 m_velocity;
	
public:
	CSuspensionSound& operator=();
	CSuspensionSound();
private:
	void TriggerSuspension(int side, int index);
public:
	CSuspensionSound();
	CSuspensionSound(CSuspensionSound*, int, void);
	bool Start(SVehicleSoundSpec *pVSpec, VEHICLE_SOUND_DATA data);
	void Stop();
	void Update(VEHICLE_SOUND_DATA data, VEHICLE_SOUND_DATA prevData);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_SUSPENSIONSOUND_H
