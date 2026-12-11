// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_FELONYOVERLAYS_H
#define PROJECTS_DRIVER4_OVERLAYS_FELONYOVERLAYS_H

struct FelonyOverlays {
private:
	COverlays *m_pcOverlays;
	SGameOverlayGraphic *m_pVehicleFG;
	SGameOverlayGraphic *m_pVehicleBG;
	SGameOverlayGraphic *m_pPlayerFG;
	SGameOverlayGraphic *m_pPlayerBG;
	CFelonyDot m_vehicleDots[20];
	CFelonyDot m_characterDots[20];
	
public:
	FelonyOverlays& operator=();
	FelonyOverlays(COverlays *pcOvl, int *pIDs, ESlideDirection vehicleDir, ESlideDirection playerDir);
	FelonyOverlays();
	FelonyOverlays(FelonyOverlays*, int, void);
	void SetValues(float fVehicleFelony, float fCharacterFelony, float fSuspicion, bool bReleventFelonyIsVehicles);
	void Update();
};

enum ESlideDirection {
	ESlide_RightToLeft = 0,
	ESlide_BottomToTop = 1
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
void FelonyOverlays::~FelonyOverlays(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Overlays_FelonyOverlays.cpptDaaaa();

#endif // PROJECTS_DRIVER4_OVERLAYS_FELONYOVERLAYS_H
