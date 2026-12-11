// STATUS: NOT STARTED

#include "AIFelonySystemCopRadioSampleManager.h"

enum CopRadioEventEnum {
	E_CRE_START_CHASE = 0,
	E_CRE_RESUME_CHASE = 1,
	E_CRE_VEHICLE_CHECK = 2,
	E_CRE_LOSE_CONTACT = 3,
	E_CRE_PLAYER_FELONY_WIPED = 4,
	E_CRE_PLAYER_ARRESTED = 5,
	E_CRE_PLAYER_KILLED = 6,
	E_CRE_VEHICLE_FELONY = 7,
	E_CRE_WEAPON_FELONY = 8,
	E_CRE_INCAR_WEAPON_FELONY = 9,
	E_CRE_CHANGE_HEADING = 10,
	E_CRE_CHANGE_LOCATION = 11,
	E_CRE_CHANGE_VEHICLE = 12,
	E_CRE_UNIT_DEPLOYED = 13,
	E_CRE_BACKUP_UNITS_DEPLOYED = 14,
	E_CRE_SWAT_DEPLOYED = 15,
	E_CRE_HELIPCOPTER_DEPLOYED = 16,
	E_CRE_ROADBLOCK = 17,
	E_CRE_COP_CAR_DESTROYED = 18,
	E_CRE_HELICOPTER_DESTROYED = 19,
	E_CRE_CHATTER_REQUIRED = 20,
	E_CRE_NUM_OF = 21,
	E_CRE_NONE = 22
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
AIFelonySystemCopRadioEventDataClass AIFelonySystemCopRadioSampleManagerClass::m_CopRadioEventDataClassArray[21];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void AIFelonySystemCopRadioSampleManagerClass::GenerateEventReportage(CopRadioEventEnum eCopRadioEvent) {
	ECopSpeech copRadioStatement[10];
	uint8 copRadioStatementInsertIndex;
	bool playerIsHidingInVehicle;
	AIFelonySystemCopRadioSampleManagerClass *this;
	CopRadioEventEnum eCopRadioEvent;
	uint32 inTimeOfLastEventReportage;
	AIFelonySystemCopRadioEventStatusClass *this;
}

void AIFelonySystemCopRadioSampleManagerClass::AppendDirectionPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {}

void AIFelonySystemCopRadioSampleManagerClass::AppendLocationPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {}

void AIFelonySystemCopRadioSampleManagerClass::AppendVehiclePhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
	CAutoPtr<CCharacter,int> pCharacter;
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<const IVehicleSpecification,int> piSpecification;
}

void AIFelonySystemCopRadioSampleManagerClass::AppendSuspectDescriptionPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex, bool locationAllowed, bool directionAllowed, bool vehicleAllowed) {
	unsigned int permutation[3];
	uint8 permutationIndex;
}

void AIFelonySystemCopRadioSampleManagerClass::AppendCurrentVehicleFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {}

void AIFelonySystemCopRadioSampleManagerClass::AppendCurrentWeaponFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {}

void AIFelonySystemCopRadioSampleManagerClass::AppendCurrentInCarWeaponFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {}

void AIFelonySystemCopRadioSampleManagerClass::Step() {
	MAreal timeSinceLastReportage;
	MAreal probDueToRecencyOfReportage;
	CopRadioEventEnum copRadioEventWithGreatestProbOfEventReportage;
	MAreal greatestProbOfEventReportage;
	AIFelonySystemCopRadioSampleManagerClass *this;
	uint32 inTimeOfLastEventOccurance;
	uint32 copRadioEventAsInt;
	MAreal timeSinceLastEventOccurance;
	MAreal timeSinceLastEventReportage;
	MAreal probDueToRecencyOfEventOccurance;
	MAreal probDueToRecencyOfEventReportage;
	MAreal overallProbOfEventReportage;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemCopRadioSampleManager_AIFelonySystemCopRadioSampleManager.cppQOaaaa() {}
