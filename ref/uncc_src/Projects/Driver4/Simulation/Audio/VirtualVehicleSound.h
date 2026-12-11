// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_VIRTUALVEHICLESOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_VIRTUALVEHICLESOUND_H

struct CAutoPtr<const AIVirtualVehicleClass,int> {
	AIVirtualVehicleClass *m_pPointer;
	
	CAutoPtr<const AIVirtualVehicleClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const AIVirtualVehicleClass,int>& operator=();
	AIVirtualVehicleClass* operator->();
	AIVirtualVehicleClass* operator AIVirtualVehicleClass *();
	bool operator<();
};

struct CVirtualVehicleSound {
private:
	MAv4 m_position;
	MAv4 m_velocity;
	CAutoPtr<const AIVirtualVehicleClass,int> m_piVehicle;
	SVehicleSoundSpec *m_pVSpec;
	CEngineAndGearBox m_cGearbox;
	CSound3DWrapper m_cLoadedEngine[4];
	uint m_nLoadedEngines;
	CNumberSlew m_cMasterVolume;
	bool m_bInUse;
	
public:
	CVirtualVehicleSound& operator=();
	CVirtualVehicleSound();
	CVirtualVehicleSound();
	CVirtualVehicleSound(CVirtualVehicleSound*, int, void);
	bool Activate(CAutoPtr<const AIVirtualVehicleClass,int> piVehicle);
	void Deactivate(bool bStopNow);
	void Reactivate(CAutoPtr<const AIVirtualVehicleClass,int> piVehicle);
	void Update();
	void Commit();
	bool InUse();
private:
	void Start();
	void Stop();
	void InitialiseGearbox(float velocity);
	float CalculateVolume(float rpm, SEngGraph &graph);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CVirtualVehicleSound::~CVirtualVehicleSound(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_VIRTUALVEHICLESOUND_H
