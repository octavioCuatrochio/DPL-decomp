// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERCOLLISIONMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERCOLLISIONMANAGER_H

struct PHCharacterWorldCollisionParams {
	ECollisionQuality m_collision_quality;
	EPhysicsObjectTypes m_object_types;
	PHv3 m_position;
	PHreal m_height;
	PHreal m_radius;
	PHobject *m_exclude;
	PHint m_iMaxResults;
	PHLineCollisionParameters m_in;
};

typedef struct {
	PHstatus m_collision_result;
	PHWorlCollisionResult *m_wcResult;
	PHint m_iValidResults;
	PHLineCollisionResult m_out;
} PHCharacterWorldCollisionResult;

struct SCharacterCollisionParams {
	PHCharacterWorldCollisionParams m_collision_params;
	PHv3 m_position;
	PHv3 m_velocity;
	MAreal m_fBallistic_collision_elasticity;
	bool m_ballistic_collision;
	ECollisionType m_collision_type;
};

typedef struct {
	EPhysicsObjectTypes m_objects_types;
	PHv3 m_position;
	PHreal m_height;
	PHreal m_radius;
	PHWorlCollisionResult *m_collision;
	PHuint m_max_collisions;
} PHCylinderCollisionParams;

typedef struct {
	PHstatus m_result;
	PHWorlCollisionResult *m_collision;
	PHuint m_num_collisions;
} PHCylinderCollisionResult;

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CCharacterCollisionManager g_CharacterCollisionManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
bool characterCollisionManagerDoCollisionSetCharacterGroundInfo(ECollisionType collisionType);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterCollisionManager.cppSDaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERCOLLISIONMANAGER_H
