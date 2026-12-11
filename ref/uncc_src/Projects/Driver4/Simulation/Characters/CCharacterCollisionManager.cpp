// STATUS: NOT STARTED

#include "CCharacterCollisionManager.h"

struct CCharacterCollisionManager {
private:
	PHCylinderCollisionParams m_colparams;
	PHCylinderCollisionResult m_colresult;
	PHWorlCollisionResult m_coll[10];
	PHobject *m_collision_objects[10];
	
public:
	CCharacterCollisionManager& operator=();
	CCharacterCollisionManager();
	static CCharacterCollisionManager& Get(/* parameters unknown */);
	CCharacterCollisionManager();
	void Initialise();
	bool DoCollision(CCharacter *character, SCharacterCollisionParams params, SCharacterCollisionResult &result, bool setGroundInfo);
	bool DoCollision();
private:
	bool ResolveTannerCollision(CCharacter *character, SCharacterCollisionParams &params, PHCharacterWorldCollisionResult &collision, bool bUseFloor, MAv3 &resultant_position, MAv3 &resultant_velocity);
	bool ResolvePeasentCollision(CCharacter *character, SCharacterCollisionParams &params, PHCharacterWorldCollisionResult &collision);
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
CCharacterCollisionManager g_CharacterCollisionManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

bool CCharacterCollisionManager::DoCollision(CCharacter *character, SCharacterCollisionParams params, PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, bool setGroundInfo) {
	bool returnValue;
	int result;
	float yPos;
	float yPos;
	MAv3 dummy;
	ECollisionType collisionType;
	GroundInfo ground_info;
	MAv4 world_position;
	MAv4 *this;
}

bool CCharacterCollisionManager::DoCollision(CCharacter *character, SCharacterCollisionParams params, SCharacterCollisionResult &result, bool setGroundInfo) {
	bool returnValue;
	int result;
	MAreal dummy;
	MAv3 resultNormal;
	MAreal x;
	MAreal dummy;
	MAv3 resultNormal;
	MAreal x;
	MAv3 dummy;
	MAreal result;
	ECollisionType collisionType;
	GroundInfo ground_info;
	MAv4 world_position;
	MAv4 *this;
}

bool CCharacterCollisionManager::ResolvePeasentCollision(CCharacter *character, SCharacterCollisionParams &params, PHCharacterWorldCollisionResult &collision) {
	bool bCollisionResolved;
	MAv3 new_position;
	MAv3 new_velocity;
	MAreal frame;
	MAv3 tmp;
	MAv3 v3relative_position;
	MAv4 relative_position;
	MAv4 *this;
	MAv3 dummy;
	MAreal result;
	MAreal fcollision_velocity;
	MAv3 dummy;
	MAreal dummy;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
}

bool CCharacterCollisionManager::ResolveTannerCollision(CCharacter *character, SCharacterCollisionParams &params, PHCharacterWorldCollisionResult &collision, bool bUseFloor, MAv3 &resultant_position, MAv3 &resultant_velocity) {
	bool bCollisionResolved;
	MAv3 new_position;
	MAv3 new_velocity;
	MAreal speed;
	MAreal exposed_line_length;
	bool no_resolution_possible;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 v3relative_position;
	MAv4 relative_position;
	MAv4 *this;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	RuntimeInstRef inst_ref;
	Instance *instance;
	RuntimeInstRef &inst_ref;
	fixed_list_const_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	RuntimeInstRef &inst_ref;
	Instance *instance;
	uint32_t inst_index;
	StaticInstSmashData smash_data;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv3 dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	int i;
	PHWorlCollisionResult &new_collision;
	bool ballistic_collision;
	MAreal fcollision_velocity;
	MAreal fresultant_velocity;
	MAreal fballisticelasticity;
	MAv3 reflection;
	MAreal x;
	MAv3 dummy;
	MAv3 &v;
	MAv3 dummy;
	MAreal x;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAv3 *this;
	MAv3 *this;
	bool add_collision_velocity;
	int obj;
	MAv3 rel_position;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAv3 *this;
	MAv3 *this;
	int j;
	MAv3 dummy;
	MAreal result;
	MAv3 *this;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAv3 *this;
	MAv3 *this;
	MAreal dummy;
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

CCharacterCollisionManager& CCharacterCollisionManager::Get() {}

CCharacterCollisionManager* CCharacterCollisionManager::CCharacterCollisionManager() {
	PHCylinderCollisionParams *this;
}

void CCharacterCollisionManager::Initialise() {}

bool characterCollisionManagerDoCollisionSetCharacterGroundInfo(ECollisionType collisionType) {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterCollisionManager.cppSDaaaa() {}
