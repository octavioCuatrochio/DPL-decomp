// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_NITROSCAMERAEFFECT_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_NITROSCAMERAEFFECT_H

enum ENitrosEffectStage {
	ENitrosEffectStage_Finished = 0,
	ENitrosEffectStage_Start = 1,
	ENitrosEffectStage_Catchup = 2,
	ENitrosEffectStage_Maintain = 3,
	ENitrosEffectStage_Relax = 4
};

struct NitrosCameraEffect {
	float m_FOVShift;
	float m_POIShift;
	float m_RumbleVal;
	MAv3 m_Rumble;
	MAv4 m_CamShift;
	unsigned int m_NumEffects;
	PI_HANDLE m_NitroEffectHandle;
	MAv4 m_prevNitroMatrixPos[4];
	MAm4 m_NitroMatrix[4];
	ENitrosEffectStage m_currentState;
	
	NitrosCameraEffect& operator=();
	NitrosCameraEffect();
	NitrosCameraEffect();
	bool Initilize();
	ENitrosEffectStage Update(bool NitroIsRunning);
	float GetFOVShift();
	float GetPOIShift();
	void Draw(CAutoPtr<IViewport,int> piViewport, float step_fraction);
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

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_NitrosCameraEffect.cppUxaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_NITROSCAMERAEFFECT_H
