// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUND_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUND_H

struct SEngGraph {
	float iRPM;
	float iMin1;
	float iMax1;
	float iMax2;
	float iMin2;
};

struct swheeldamage {
	bool blowntyre;
	bool wheeloff;
};

struct VEHICLE_SOUND_DATA2 {
	MAv4 v4Position;
	MAv4 v4Velocity;
	float fRPM;
	float fLoad;
	float fBraking;
	float fSpeed;
	float fSkidding[2];
	float fSuspensionCompressions[8];
	float fHornVolume;
	int iSurfaceTypes[8];
	float fSlidingDoorFraction;
	float fCargoBayDoorFraction;
	float fHornPitch;
	bool bEngineRunning;
	bool bReversing;
	bool bRequiresNoSound;
	bool bWindowShatter;
	bool bWindowFrost;
	bool bCarDead;
	bool bSirenOn;
	bool bEngineOverheat;
	float fEngineFire;
	float fWake;
	float fWaterImpact;
	ePartSubType panelclose;
	swheeldamage wheeldamage[8];
	bool bNitro;
};

struct CVehicleSound {
private:
	MAv4 m_position;
	MAv4 m_velocity;
	CSound3DWrapper m_cLoadedEngine[4];
	CSound3DWrapper m_cUnloadedEngine[4];
	CSound3DWrapper m_cReverse;
	CSound3DWrapper m_cHorn;
	CSound3DWrapper m_cFire;
	CSound3DWrapper m_cWake;
	CSound3DWrapper m_cNitro;
	COneTimeSound m_cAirBrake;
	COneTimeSound m_cHookUp;
	COneTimeSound m_cDoor;
	COneTimeSound m_cIgnition;
	COneTimeSound m_cBlowout;
	COneTimeSound m_cWindow;
	COneTimeSound m_cWaterImpact;
	CSkidSound m_cSkids;
	CWheelNoiseSound m_cWheelNoises;
	CSuspensionSound m_cSuspension;
	VEHICLE_SOUND_DATA m_prevData;
	CAutoPtr<const IVehicle,int> m_piVehicle;
	SVehicleSoundSpec *m_pVSpec;
	float m_fHornPitch;
	uint32 m_nLoadedEngines;
	uint32 m_nUnloadedEngines;
	int m_brakeDelay;
	bool m_bJustActivated;
	bool m_bChannelsStarted;
	
public:
	CVehicleSound& operator=();
	CVehicleSound();
	CVehicleSound();
	CVehicleSound(CVehicleSound*, int, void);
	bool Activate(CAutoPtr<const IVehicle,int> piVehicle);
	void Deactivate();
	void Update();
	void Commit();
	void HookUp(bool bHooked);
	void DoorOpen(bool bOpened);
private:
	bool Start(VEHICLE_SOUND_DATA &data);
	void Stop();
	float CalculateVolume(float rpm, SEngGraph &graph);
	void StartEngine();
	void StopEngine();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CVehicleSound::~CVehicleSound(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
VEHICLE_SOUND_DATA2* VEHICLE_SOUND_DATA2::VEHICLE_SOUND_DATA2();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSound.cppRTaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUND_H
