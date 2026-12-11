// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUNDMANAGER_H

struct SFullFatVehicleSound {
	CAutoPtr<const IVehicle,int> piVehicle;
	CVehicleSound sound;
	int32 iPingOutDelay;
	bool bHighPriority;
};

struct SVirtualVehicleSound {
	CAutoPtr<const AIVirtualVehicleClass,int> piVehicle;
	CVirtualVehicleSound sound;
};

struct CVehicleSoundManager {
private:
	SFullFatVehicleSound m_sFullFatSounds[8];
	SVirtualVehicleSound m_sVirtualSounds[8];
	uint32 m_scanDelay;
	
public:
	CVehicleSoundManager& operator=();
	CVehicleSoundManager();
	CVehicleSoundManager();
	CVehicleSoundManager(CVehicleSoundManager*, int, void);
	void Step(MAv4 &camPos, uint32 loadBalanceFrame);
	void Silence();
	void RemoveVehicle(CAutoPtr<const IVehicle,int> piVehicle);
	void RemoveVirtualVehicle(CAutoPtr<const AIVirtualVehicleClass,int> piVehicle);
	void HookUp(CAutoPtr<const IVehicle,int> piVehicle);
	void UnHook(CAutoPtr<const IVehicle,int> piVehicle);
	void OpenDoor(CAutoPtr<const IVehicle,int> piVehicle);
	void CloseDoor(CAutoPtr<const IVehicle,int> piVehicle);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<CVehicleSoundManager,ESingletonType_VehicleSoundManager,ECageType_End> singleton_VehicleSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CVehicleSoundManager::~CVehicleSoundManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSoundManager, CVehicleSoundManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_VehicleSoundManager.cppSLaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_VEHICLESOUNDMANAGER_H
