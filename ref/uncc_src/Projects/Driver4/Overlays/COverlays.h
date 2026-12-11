// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_COVERLAYS_H
#define PROJECTS_DRIVER4_OVERLAYS_COVERLAYS_H

enum PursuerTypeEnum {
	E_PURSUERTYPE_CHARACTER = 0,
	E_PURSUERTYPE_VIRTUAL_VEHICLE = 1,
	E_PURSUERTYPE_HELICOPTER = 2,
	E_PURSUERTYPE_NUMOF = 3,
	E_PURSUERTYPE_UNINITIALISED = 4
};

enum PursuerStatusEnum {
	E_PURSUERSTATUS_DRIVING = 0,
	E_PURSUERSTATUS_PASSENGER = 1,
	E_PURSUERSTATUS_ON_FOOT = 2,
	E_PURSUERSTATUS_DEAD = 3,
	E_PURSUERSTATUS_NUM_OF = 4,
	E_PURSUESTATUS_UNINITIALISED = 5
};

struct AIChasePursuerClass {
private:
	CAutoPtr<CCharacter,int> m_piPursuerCharacter;
	CAutoPtr<IVirtualVehicle,int> m_piPursuerVirtualVehicle;
	CAutoPtr<AIHelicopterClass,int> m_piPursuerHelicopter;
	PursuerTypeEnum ePursuerType;
	AIFelonySystemChaseCarTypeEnum eChaseCarType;
	PursuerStatusEnum m_ePursuerStatus;
	bool m_bCanChase;
	bool m_bAtTarget;
	bool m_bDriveAsCiv;
	AICivilianCarAutoPtrClass m_pCivilianCarPtr;
	uint8 m_ui8StepsSinceDevirtualisationCountdown;
	MAreal m_rDesiredChaseSpeed;
	MAreal m_rDesiredChaseDistance;
	uint8 m_ui8PermittedRoadTypeFlags;
	MAreal m_rAccelerationMultiplier;
	MAreal m_rTractionMultiplier;
	MAreal m_rHOGMultiplier;
	eCheatSettings m_eCheatSettings;
	
public:
	AIChasePursuerClass& operator=();
	AIChasePursuerClass();
	AIChasePursuerClass();
	AIChasePursuerClass();
	AIChasePursuerClass();
	AIChasePursuerClass();
	PursuerTypeEnum GetPursuerType();
	AIFelonySystemChaseCarTypeEnum GetChaseCarType();
	void SetChaseCarType();
	PursuerStatusEnum GetPursuerStatus();
	void SetPursuerStatus();
	CAutoPtr<CCharacter,int> GetPursuerCharacter();
	void SetPursuerCharacter();
	CAutoPtr<IVirtualVehicle,int> GetPursuerVirtualVehicle();
	void SetPursuerVirtualVehicle();
	CAutoPtr<AIHelicopterClass,int> GetPursuerHelicopter();
	void SetPursuerHelicopter();
	MAv4 GetPursuerPosition();
	MAreal GetPursuerHeading();
	MAv4 GetPursuerHeadingVector();
	MAv4 GetPursuerVelocity();
	MAreal GetPursuerSpeed();
	bool GetCanChase();
	void SetCanChase();
	bool GetAtTarget();
	void SetAtTarget();
	bool GetDriveAsCiv();
	void SetDriveAsCiv();
	AICivilianCarAutoPtrClass GetCivilianCarPointer();
	void SetCivilianCarPointer();
	uint8 GetStepsSinceDevirtualisationCountdown();
	void SetStepsSinceDevirtualisationCountdown();
	bool DecrementStepsSinceDevirtualisationCountdown();
	MAreal GetDesiredChaseSpeed();
	void SetDesiredChaseSpeed();
	MAreal GetDesiredChaseDistance();
	void SetDesiredChaseDistance();
	bool GetPermittedRoadTypeFlag();
	uint8 GetPermittedRoadTypeFlags();
	void SetPermittedRoadTypeFlag();
	MAreal GetAccelerationMultiplier();
	void SetAccelerationMultiplier();
	MAreal GetTractionMultiplier();
	void SetTractionMultiplier();
	MAreal GetHOGMultiplier();
	void SetHOGMultiplier();
	eCheatSettings GetCheatSettings();
	void SetCheatSettings();
};

struct SGameOverlayGraphic {
	MAv4 vColour;
	float fX;
	float fY;
	float fW;
	float fH;
	float fU0;
	float fV0;
	float fU1;
	float fV1;
	float texW;
	float texH;
	uint16 texID;
	uint8 centreX;
	uint8 centreY;
	float rotation;
};

struct SGameOverlayText {
	FontSpecs specs;
	uint32 stringID;
	char *pString;
	int args[4];
};

struct SGameOverlaySpec {
	unsigned char buffer[96];
	uint8 enabled;
	uint8 type;
	int16 group;
	int16 overlayId;
	int16 otherId;
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	eState_Opened = 0,
	eState_Reading = 1,
	eState_Idle = 2
};

struct COverlays : ITask {
private:
	bool m_bInitialised;
	EState m_eState;
	RI_HFILE m_handle;
	void *m_pData;
	int m_dataSize;
	SGameOverlaySpec *m_pOverlays;
	RI_HTEXT m_hText;
	uint32 m_nOverlays;
	float m_fGroupAlpha[32];
	bool m_bGroupsEnabled[32];
	SGameOverlaySpec *m_pChaseArrow;
	
public:
	COverlays& operator=();
	COverlays();
	COverlays();
	/* vtable[1] */ virtual COverlays(COverlays*, int, void);
	void Initialise(char *szFilename);
	void Release();
	SGameOverlaySpec* GetOverlay(int id, int type);
	SGameOverlayGraphic* GetOverlayGraphic(int id);
	SGameOverlayText* GetOverlayText(int id);
	SGameOverlayGraphic* GetOverlayPolygon(int id);
	bool IsGroupEnabled(int group);
	void EnableGroup(int group, bool enabled);
	void SetGroupAlpha(int group, float alpha);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void DrawOverlay(CAutoPtr<IViewport_Draw,int> piViewport, SGameOverlaySpec *pOvl);
private:
	/* vtable[2] */ virtual bool AreYouDoneYet();
	void CalculatePositions(SGameOverlaySpec &overlay, SStripVertexSCT *pVerts);
	void DrawChaseCarIndicators(CAutoPtr<IViewport_Draw,int> piViewport);
};

struct SStripVertexSCT {
	float positionX;
	float positionY;
	MAv4 colour;
	float u;
	float v;
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type COverlays virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void COverlays::~COverlays(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Overlays_COverlays.cppBkaaaa();

#endif // PROJECTS_DRIVER4_OVERLAYS_COVERLAYS_H
