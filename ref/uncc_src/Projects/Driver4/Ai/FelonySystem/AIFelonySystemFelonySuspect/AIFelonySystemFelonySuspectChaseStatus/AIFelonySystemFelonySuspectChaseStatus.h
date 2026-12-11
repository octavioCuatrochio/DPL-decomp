// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYSUSPECT_AIFELONYSYSTEMFELONYSUSPECTCHASESTATUS_AIFELONYSYSTEMFELONYSUSPECTCHASESTATUS_H
#define PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYSUSPECT_AIFELONYSYSTEMFELONYSUSPECTCHASESTATUS_AIFELONYSYSTEMFELONYSUSPECTCHASESTATUS_H

struct FelonySystemChaseStatusClass {
private:
	CAutoPtr<AIChaseTargetClass,int> m_theChaseTarget;
	MAreal m_rCurrentVehiclesFelonyLevel;
	MAreal m_rVehicleFelonyLevel;
	MAreal m_rWeaponFelonyLevel;
	MAreal m_rSuspicionLevel;
	MAreal m_rNearestPatrolEntityDistanceSquared;
	uint16 m_ui16TimeAtLarge;
	uint16 m_ui16MaximumSpeedForCompliance;
	uint16 m_ui16ChasersNotAwareTimer;
	bool m_bIsPriorityCharacter;
	bool m_bIsBeingWatched;
	bool m_bIsBeingHeard;
	bool m_bIsBeingChased;
	bool m_bHasJustGainedFelony;
	bool m_bIsWanted;
	bool m_bRelevantFelonyLevelIsVehicles;
	bool m_bIsImmune;
	
public:
	FelonySystemChaseStatusClass& operator=();
	FelonySystemChaseStatusClass();
	FelonySystemChaseStatusClass();
	FelonySystemChaseStatusClass();
	FelonySystemChaseStatusClass(FelonySystemChaseStatusClass*, int, void);
	void CreateChaseTarget(CAutoPtr<const CCharacter,int> pCharacter);
	CAutoPtr<AIChaseTargetClass,int> GetChaseTarget();
	void SetBehaviourFlag();
	bool GetBehaviourFlag();
	void SetFelonyLevel();
	MAreal GetFelonyLevel();
	void AddFelonyLevel();
	void SetCurrentVehiclesFelonyLevel();
	MAreal GetCurrentVehiclesFelonyLevel();
	void AddCurrentVehiclesFelonyLevel();
	void SetVehicleFelonyLevel();
	MAreal GetVehicleFelonyLevel();
	void AddVehicleFelonyLevel();
	void SetWeaponFelonyLevel();
	MAreal GetWeaponFelonyLevel();
	void AddWeaponFelonyLevel();
	void SetSuspicionLevel();
	MAreal GetSuspicionLevel();
	void UpdateSuspicion();
	void SetTimeAtLarge();
	uint16 GetTimeAtLarge();
	void UpdateTimeAtLarge();
	void SetMaximumSpeedForCompliance();
	uint16 GetMaximumSpeedForCompliance();
	void UpdateMaximumSpeedForCompliance();
	void SetChasersNotAwareTimer();
	uint16 GetChasersNotAwareTimer();
	void DecrementChasersNotAwareTimer();
	void SetNearestPatrolEntityDistanceSquared();
	MAreal GetNearestPatrolEntityDistanceSquared();
	void SetIsPriorityCharacter();
	bool GetIsPriorityCharacter();
	void SetIsBeingWatched();
	bool GetIsBeingWatched();
	void SetIsBeingHeard();
	bool GetIsBeingHeard();
	void SetIsBeingChased();
	bool GetIsBeingChased();
	void SetHasJustGainedFelony();
	bool GetHasJustGainedFelony();
	void SetIsWanted();
	bool GetIsWanted();
	void SetRelevantFelonyLevelIsVehicles();
	bool GetRelevantFelonyLevelIsVehicles();
	bool GetIsImmune();
	void SetIsImmune();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void FelonySystemChaseStatusClass::~FelonySystemChaseStatusClass(int __in_chrg);
void void hamster::SHamsterDelete::operator()<AIChaseTargetClass>(AIChaseTargetClass *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonySuspect_AIFelonySystemFelonySuspectChaseStatus_AIFelonySystemFelonySuspectChaseStatus.cppnMaaaa();

#endif // PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMFELONYSUSPECT_AIFELONYSYSTEMFELONYSUSPECTCHASESTATUS_AIFELONYSYSTEMFELONYSUSPECTCHASESTATUS_H
