// STATUS: NOT STARTED

#include "gamestate_vedit.h"

enum eSpecialParts {
	eNitro = 0,
	eBulletproofTyres = 1,
	eBulletproofGlass = 2,
	eTintedGlass = 3,
	eNumSpecialParts = 4
};

enum Type_info {
	Commercial = 0,
	Utility = 1,
	Muscle = 2,
	FourDoorSaloon = 3,
	TwoDoorSaloon = 4,
	Sports = 5,
	Bike = 6,
	Race = 7,
	NumVehicleGroups = 8
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb15134;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct fade_from_vedit : IWipe {
	float m_alpha;
	float m_duration;
	
	fade_from_vedit& operator=();
	fade_from_vedit();
	/* vtable[1] */ virtual fade_from_vedit(fade_from_vedit*, int, void);
	fade_from_vedit();
	/* vtable[2] */ virtual bool Step();
	/* vtable[3] */ virtual void Draw(WipeDrawHelper &helper);
};

struct cGarageCamera : ICamera {
private:
	MAm4 m_CacheMat;
	CAutoPtr<IVehicle,int> m_piVehicle;
	MAv4 m_Origin;
	MAreal m_H;
	MAreal m_E;
	MAreal m_Z;
	MAv4 m_tOrigin;
	MAreal m_tH;
	MAreal m_tE;
	MAreal m_tZ;
	MAreal m_Frac;
	MAreal m_EO;
	MAreal m_HO;
	eGarages m_Garage;
public:
	MAm4 m_GameCacheMat;
	
	cGarageCamera& operator=();
	cGarageCamera();
	/* vtable[1] */ virtual cGarageCamera(cGarageCamera*, int, void);
	cGarageCamera();
	void Initialise(eGarages garage);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &data);
	void SetGarage();
	void SetVehicle(CAutoPtr<IVehicle,int> piVehicle);
	void RecalculateMatrix();
	void SyncCoords();
	MAv4 GetDisplayPosition();
	MAreal GetDisplayHeading();
	void SetElevationOffset();
	void SetHeadingOffset();
};

struct InserterNearestPred<SAttractorParkedVehicle> {
	MAv4 m_search_centre;
	
	InserterNearestPred<SAttractorParkedVehicle>& operator=();
	InserterNearestPred();
	InserterNearestPred();
	bool operator()(SAttractorParkedVehicle *&lhs, SAttractorParkedVehicle *&rhs);
	bool operator()();
};

struct ArrayInserterNearest<SAttractorParkedVehicle> : ICollector {
	InserterNearestPred<SAttractorParkedVehicle> m_pred;
	bool m_is_sorted;
	SAttractorParkedVehicle **m_array;
	uint m_num_elements;
	uint m_max_elements;
	
	ArrayInserterNearest<SAttractorParkedVehicle>& operator=();
	ArrayInserterNearest();
	/* vtable[1] */ virtual ArrayInserterNearest(ArrayInserterNearest<SAttractorParkedVehicle>*, int, void);
	ArrayInserterNearest();
	/* vtable[2] */ virtual void AddResult(Base &attractor, float distSq_2d);
};

struct cCatchModVehicleDeletion : IInformOnDeletion {
	cCatchModVehicleDeletion& operator=();
	cCatchModVehicleDeletion();
	cCatchModVehicleDeletion();
	/* vtable[1] */ virtual cCatchModVehicleDeletion(cCatchModVehicleDeletion*, int, void);
	/* vtable[2] */ virtual void DeletionNotification();
};

struct sGetTuningLimits {
	float limits[5];
	
	sGetTuningLimits& operator=();
	sGetTuningLimits();
	sGetTuningLimits();
	void GetAll(CAutoPtr<const IVehicleSpecification,int> piSpec);
	static uint Match(/* parameters unknown */);
	static eVPropID Match(/* parameters unknown */);
};

enum EPriceTag {
	ePriceTag_None = 0,
	ePriceTag_MaskId = 1,
	ePriceTag_Repair = 2,
	ePriceTag_BaseColourPalette = 3,
	ePriceTag_PartsColourPalette = 4,
	ePriceTag_BulletProofGlass = 5,
	ePriceTag_TintedGlass = 6,
	ePriceTag_BulletProofTyres = 7,
	ePriceTag_EngineS1 = 8,
	ePriceTag_EngineS2 = 9,
	ePriceTag_EngineS3 = 10,
	ePriceTag_NitroKit = 11,
	ePriceTag_Springs = 12,
	ePriceTag_Dampers = 13,
	ePriceTag_RideHeight = 14,
	ePriceTag_UpratedBrake = 15,
	ePriceTag_SmallNitro = 16,
	ePriceTag_MediumNitro = 17,
	ePriceTag_LargeNitro = 18,
	ePriceTag_CustomBody1 = 19,
	ePriceTag_CustomBody2 = 20,
	ePriceTag_CustomBody3 = 21,
	ePriceTag_CustomBody4 = 22,
	ePriceTag_Magnum = 23,
	ePriceTag_AR10 = 24,
	ePriceTag_Service9 = 25,
	ePriceTag_Shotgun = 26,
	ePriceTag_Grenade = 27,
	ePriceTag_DesertEagle = 28,
	ePriceTag_P90 = 29,
	ePriceTag_MP7 = 30,
	ePriceTag_StyerAug = 31,
	ePriceTag_NowShotgun = 32,
	ePriceTag_RPGs = 33,
	ePriceTag_MiniGunMagazine = 34,
	ePriceTag_End = 35
};

enum EBuyGroup {
	eBuyGroup_None = 0,
	eBuyGroup_PhysicalKitPart = 1,
	eBuyGroup_TuningParts = 2,
	eBuyGroup_SpecialParts = 3,
	eBuyGroup_NitroShots = 4,
	eBuyGroup_Repair = 5,
	eBuyGroup_MaskId = 6,
	eBuyGroup_Respray = 7,
	eBuyGroup_CustomBody = 8,
	eBuyGroup_Ammo = 9,
	eBuyGroup_End = 10
};

enum EAmmo {
	eAmmo_Magnum = 0,
	eAmmo_AR10 = 1,
	eAmmo_Service9 = 2,
	eAmmo_Shotgun = 3,
	eAmmo_Grenade = 4,
	eAmmo_DesertEagle = 5,
	eAmmo_P90 = 6,
	eAmmo_MP7 = 7,
	eAmmo_StyerAug = 8,
	eAmmo_NowShotgun = 9,
	eAmmo_RPGs = 10,
	eAmmo_MiniGunMagazine = 11,
	eAmmo_End = 12
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EInternalState {
	eRunning = 0,
	eShuttingDown = 1,
	eLoading = 2
};

struct CGameState_VEdit : CStateImpl<IState>, IUserCommand, IInformOnDeletion {
	UTF16 *m_VName;
private:
	char m_DialogTriggerMessage[64];
	tVehicleModelUID m_VehicleInNameBuffer;
	sGetTuningLimits m_TuningLimits;
	CAutoPtr<IVehicle,int> m_piEntryVehicle;
	CAutoPtr<IVehicle,int> m_piDisplayVehicle;
	MAv4 m_DisplayPosition;
	float m_DisplayHeading;
	float m_DisplayRotate;
	float m_DisplayElevate;
	cGarageCamera m_GarageCam;
	EInternalState m_eCurrentState;
	eGarages m_Garage;
	tVehicleModelUID m_SelectedVehicle;
	MAreal m_SelectVehicleTimer;
	int32 m_nVariationOnEnter;
	tVehicleModelUID m_LastVehicleLoaded;
	tVehicleModelUID m_EntryVehicleType;
	ePartSubType m_CurPST;
	int32 m_nCurrentSelectedKit;
	tVehicleModelUID m_SavedSelectedVehicleOnEnter;
	uint32 m_SavedModKitPartsOnEnter;
	uint32 m_SavedSelectedSlotOnEnter;
	bool m_bSavedEntryVehicleSelectedOnEnter;
	bool m_bDroppingBack;
	bool m_bTeleporting;
	bool m_showMenus;
	bool m_bModernEra;
	bool m_bNoController;
	bool m_bCustomColourMode;
	bool m_bLaunchOverwriteScreen;
	int32 m_nEnableInputCountDown;
	int32 m_nTutorialStartDelay;
	bool m_bModsChanged;
	bool m_bDialogReturn;
	bool m_bEntryVehicleSelected;
	uint m_EntryVehicleSlot;
	sRGBtint m_SavedColour;
	bool m_bColourSaved;
	bool m_bSaveNoTint;
	int32 m_PanelColourSaved;
	bool m_bLoadingOn;
	float m_fStartTime;
	bool m_bTutorialRunthroughEnded;
	bool m_bDurationOver;
	uint m_nNegativeSpeechCycle;
	char m_cSubtitleText[64];
	int32 m_nPartsToConfirm;
	EBuyGroup m_eBuyGroupToConfirm;
	EPriceTag m_ePriceToConfirm;
	COneTimeSound m_cSound;
	SPlayList m_playList;
	SPlayListEntry m_entry[1];
	EPlayList m_oldList;
	int m_oldFlags;
	bool m_bTriggerPlaylist;
	int m_nCurSpeechIndex;
	char *m_szSpeech[14];
	char *m_szBackgroundMusic;
	
public:
	CGameState_VEdit& operator=();
	CGameState_VEdit();
	CGameState_VEdit();
	/* vtable[1] */ virtual CGameState_VEdit(CGameState_VEdit*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand, char *szParameters);
private:
	bool StartsWith(char *str, char *start);
	void ProcessTutorialCommand(char *szCommand, char *szParameters, EBuyGroup _eBuyGroup);
	void ProcessBuyCommand(char *szCommand, char *szParameters);
	void ProcessAccessoriesCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessPerformancePartsCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessCustomBodyCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessResprayCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessCustomResprayCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessProgressBarsCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessVehicleSelectCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessNoControllerCommand(char *szCommand, char *szParameters);
	void ProcessAmmoCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessTeleportCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void ProcessCategoryIconsCommand(char *szCommand, char *szParameters, bool isdisplaymsg);
	void HandleNoControllerDetection();
	/* vtable[2] */ virtual void DeletionNotification(uint observer);
	void SavePlayerEntryCar();
	void DisappearPlayer(bool bcoming, bool leavinginadifferentcar);
	void CloseDoor(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door);
	uint GarageSlotFromVehicleID(tVehicleModelUID findid, bool overwriting);
	uint FindCarInGarage(tVehicleModelUID findid);
	CAutoPtr<IVehicle,int> GetCurrentPlayerCar();
	bool SpawnDisplayVehicle();
	void SpawnDisplayVehicle();
	void UnSpawnDisplayVehicle();
	bool SpawnExitVehicle();
	void LoadVehicleForGarage(tVehicleModelUID make);
	void ReleaseVehicleForGarage();
	bool EnterConfirmOrCancelDialog(char *szCommand, char *szParameters);
	void SaveColourIfNecessary(sCustomCar *pmods, int32 panel);
	void RestoreColour(sCustomCar *pmods);
	void StartExitSequence();
	void FinishExitSequence();
	ePartSubType GetPanelFromMenuString(char *pstr);
	bool GetColourFromMenuMessage(char *pstr, MAv4 &col);
	void WriteColour(MAv4ref col, sRGBtint &here);
	MAreal GetModVehiclePerformance(eVPropID prop);
	void UpdateVehicleNameIfNecessary();
	uint8 GetCurrentColourComponent(uint index);
	void UpdateDisplayVehicleTransform();
	MAv4 GetExitLocation();
	bool EnterGarageOnFoot();
	bool IsAnyCarStored();
	bool IsAnyCarStoredinThisCategory(Type_info eCat);
	bool IsAnyBodyworkAvailableForThisVehicle(tVehicleModelUID nID);
	bool IsThisBodyworkAvailableForThisVehicle(uint nVariation, tVehicleModelUID nID);
	bool EnterBodykitOrVehicleSelectScreen();
	void ExitBodykitOrVehicleSelectScreen();
	bool HaveAllSuspensionPartsBeenBoughtOrFactoryFitted();
	bool IsGapBetweenEngineStages();
	bool HaveAllEnginePartsBeenBoughtOrFactoryFitted();
	bool AllNitroBottlesNotAvailable();
	bool IsPanelExistedAndResprayable(eGarageOptionFlags eOption, sCustomCar *pMods);
	EWeapons ConvertEAmmoToEWeapons(EAmmo eAmmo);
	bool IsWeaponCarried(EAmmo eAmmo);
	bool IsAnyWeaponCarriedAtAll();
	void AddScreenAccordingAmmoAvailability(EAmmo eAmmo, EPriceTag ePriceTag);
	int32 GetAmmoShotsPerMagazine(EAmmo eAmmo);
	void SaveWeaponAmmo();
	bool CheckNitroBottleAvailabilty(sCustomCar *pMods, uint nIndex);
	bool ShouldRepairOptionBeDisabled();
	bool IsBodyworkOptionAvailable();
	bool IsResprayOptionAvailable();
	bool IsPerformancePartsOptionAvailable();
	bool IsAccessoriesOptionAvailable();
	float GetNitroMultiplier();
	int32 GetCost(EPriceTag ePart);
	bool CheckAndSubtractCost(EPriceTag ePart);
	void EnterBuyConfirmScreen(EBuyGroup eGroup, int32 nParts, EPriceTag ePriceTag);
};

struct SHamsterObject_OnHeap<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState> {
	SHamsterObject_OnHeap<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState>,hamster::SHamsterObject_InCage<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState,ECageType_End> > : SHamsterObject_OnHeap<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState> {
};

struct CHamsterObject<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState>,hamster::SHamsterObject_InCage<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState,ECageType_End> > {
};

struct CSingleton<CGameState_VEdit,EStateType_VEdit,ECageType_End> : CHamsterObject<CGameState_VEdit,hamster::ESingletonType,EStateType_VEdit,IState,ECageType_End> {
};

struct sSimpleInstruction<eMsgResetWheels> : sVehicleMessage {
};

struct sSimpleInstruction<eMsgResetPanelRelativeTransforms> : sVehicleMessage {
};

struct sSimpleInstruction<eMsgDrawVirtualShadowOn> : sVehicleMessage {
};

struct sSimpleInstruction<eMsgDrawVirtualShadowOff> : sVehicleMessage {
};

struct sSimpleInstruction<eMsgRefreshTintFromCustomData> : sVehicleMessage {
};

enum EPartsAvailability {
	ePartsAvailability_Error = -1,
	ePartsAvailability_NotAvailable = 0,
	ePartsAvailability_Available = 1,
	ePartsAvailability_FactoryFitted = 2,
	ePartsAvailability_BeenBought = 3
};

bool fromveditwipe::bPendingGameRunning = false;
bool g_bMenuSFXDrawOverride = true;
uint garage_store::MVgarageslot = 0;
int garage_store::SSgarageslot = -1;
cVehicleProperties *garage_store::pModBaseVO3 = NULL;
tVehicleModelUID garage_store::lastout = tVehicleModelUID_Invalid;
bool garage_store::bTutorial = false;
bool garage_store::bFreeOfCharge = false;
bool garage_store::bBypassCharacterDraw = false;
bool garage_store::bDontPlayAcceptSound = false;
bool garage_store::bInGarageMode = false;
bool garage_store::bentryvehicleexit = false;
bool garage_store::bTTA = false;

int g_nPriceTag[35] = {
	/* [0] = */ 0,
	/* [1] = */ 100,
	/* [2] = */ 5,
	/* [3] = */ 40,
	/* [4] = */ 20,
	/* [5] = */ 300,
	/* [6] = */ 100,
	/* [7] = */ 150,
	/* [8] = */ 200,
	/* [9] = */ 500,
	/* [10] = */ 1000,
	/* [11] = */ 500,
	/* [12] = */ 200,
	/* [13] = */ 200,
	/* [14] = */ 200,
	/* [15] = */ 200,
	/* [16] = */ 100,
	/* [17] = */ 200,
	/* [18] = */ 400,
	/* [19] = */ 1000,
	/* [20] = */ 1000,
	/* [21] = */ 1000,
	/* [22] = */ 1000,
	/* [23] = */ 15,
	/* [24] = */ 25,
	/* [25] = */ 20,
	/* [26] = */ 25,
	/* [27] = */ 50,
	/* [28] = */ 15,
	/* [29] = */ 20,
	/* [30] = */ 20,
	/* [31] = */ 25,
	/* [32] = */ 25,
	/* [33] = */ 50,
	/* [34] = */ 50
};

bool g_bEngStage2Swap = false;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CGameState_VEdit::IInformOnDeletion virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::~CGameState_VEdit,
		/* .__delta2 = */ -5864
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::DeletionNotification,
		/* .__delta2 = */ -4248
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGameState_VEdit::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::~CGameState_VEdit,
		/* .__delta2 = */ -5864
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::ProcessCommand,
		/* .__delta2 = */ 28112
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGameState_VEdit virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::~CGameState_VEdit,
		/* .__delta2 = */ -5864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::GetParentStateHandler,
		/* .__delta2 = */ -12880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::SetParentStateHandler,
		/* .__delta2 = */ -12544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::Step,
		/* .__delta2 = */ 22992
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::OnEnterState,
		/* .__delta2 = */ 13432
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameState_VEdit::OnLeaveState,
		/* .__delta2 = */ 22792
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::CheckForStateChange,
		/* .__delta2 = */ -12536
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::ArrayInserterNearest<SAttractorParkedVehicle> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserterNearest<SAttractorParkedVehicle>::~ArrayInserterNearest,
		/* .__delta2 = */ -4304
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserterNearest<SAttractorParkedVehicle>::AddResult,
		/* .__delta2 = */ -6888
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type cGarageCamera virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cGarageCamera::~cGarageCamera,
		/* .__delta2 = */ -4664
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cGarageCamera::GetMatrix,
		/* .__delta2 = */ -4544
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cGarageCamera::Step,
		/* .__delta2 = */ -4504
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cGarageCamera::Draw,
		/* .__delta2 = */ -4384
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::fade_from_vedit virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_vedit::~fade_from_vedit,
		/* .__delta2 = */ -4872
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_vedit::Step,
		/* .__delta2 = */ -4824
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_vedit::Draw,
		/* .__delta2 = */ -4744
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::fade_from_colour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::~fade_from_colour,
		/* .__delta2 = */ -10360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Step,
		/* .__delta2 = */ -10312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Draw,
		/* .__delta2 = */ -10248
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CAutoPtr<IVehicle,int> garage_store::piModVehicle;
cVehicleProperties garage_store::modprops;
cCatchModVehicleDeletion garage_store::shortstop;
CSingleton<CGameState_VEdit,EStateType_VEdit,ECageType_End> state_gameVEdit;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type garage_store::cCatchModVehicleDeletion virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &garage_store::cCatchModVehicleDeletion::~cCatchModVehicleDeletion,
		/* .__delta2 = */ -4096
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &garage_store::cCatchModVehicleDeletion::DeletionNotification,
		/* .__delta2 = */ -4048
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void cGarageCamera::RecalculateMatrix() {
	float lF;
	MAreal tH;
	MAreal tE;
	MAreal tZ;
	MAv4 tO;
	PHobject *phIgnore;
	PHLineCollisionParameters params;
	PHLineCollisionResult intersect;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void cGarageCamera::SetVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	cVehicleProperties *pProps;
	cGarageCamera *this;
	cVehicleProperties *this;
	uint128_t t1;
	uint128_t t2;
	MAreal y;
	MAreal y;
	uint128_t t1;
	cGarageCamera *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
}

void D4SafeDeleteSomebodyElsesVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	Enum AIManagerVehicleType;
	CAutoPtr<CCharacter,int> playerCharacterPtr;
}

void ParkVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	bool typesToConsiderArray[4];
	SAttractorParkedVehicle *parkingspaces[16];
	Search search;
	ArrayInserterNearest<SAttractorParkedVehicle> attractorInserter;
	uint attempts;
	uint128_t t2;
	uint128_t t1;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	AccessorObject<attractor::pred::AlwaysTrue> *this;
	AccessorObjectBase *this;
	uint i;
	cMaskedSnapshot snap;
	MAm4 ori;
	CAutoPtr<IVehicle,int> dummy;
	uint128_t t1;
	uint128_t t2;
	SAttractorParkedVehicle *this;
	AIVehicleAutoPtrClass dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
}

void garage_store::SaveModVehicleFelonyToSlot() {
	int garageID;
}

void garage_store::RestoreModVehicleFelonyFromSlot() {
	int garageID;
}

void garage_store::SetCurrentModCar(CAutoPtr<IVehicle,int> piVehicle, uint gslot, bool saving) {
	int garageID;
	uint base_vehicle_UID;
	uint vehicle_UID;
	static eVPropID colourlist[16] = {
		/* [0] = */ eVProp_Colour1RGBA,
		/* [1] = */ eVProp_Colour2RGBA,
		/* [2] = */ eVProp_Colour3RGBA,
		/* [3] = */ eVProp_Colour4RGBA,
		/* [4] = */ eVProp_Colour5RGBA,
		/* [5] = */ eVProp_Colour6RGBA,
		/* [6] = */ eVProp_Colour7RGBA,
		/* [7] = */ eVProp_Colour8RGBA,
		/* [8] = */ eVProp_Colour9RGBA,
		/* [9] = */ eVProp_Colour10RGBA,
		/* [10] = */ eVProp_Colour11RGBA,
		/* [11] = */ eVProp_Colour12RGBA,
		/* [12] = */ eVProp_Colour13RGBA,
		/* [13] = */ eVProp_Colour14RGBA,
		/* [14] = */ eVProp_Colour15RGBA,
		/* [15] = */ eVProp_Colour16RGBA
	};
	MAv4 tint;
	uint128_t t1;
	uint128_t t2;
}

void garage_store::RefreshModVehicle() {
	sCustomCar *pMods;
}

void garage_store::SeverModVehicleConnectionToProfile() {}

int32 garage_store::HowManyVehiclesPlayerCollected() {
	int32 nCount;
	uint i;
	int garageID;
}

void garage_store::SetRestoredSoftSavedVehicle(CAutoPtr<IVehicle,int> piVehicle) {}

void sGetTuningLimits::GetAll(CAutoPtr<const IVehicleSpecification,int> piSpec) {
	cVehicleProperties temp;
	sCustomCar maxx0r;
	uint i;
	MAreal t;
	MAreal l;
	MAreal x;
}

CGameState_VEdit* CGameState_VEdit::CGameState_VEdit() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
	uint i;
}

bool SetupJumpToGarage() {
	bool teleportrequired;
	eGarages whichgarage;
}

void CGameState_VEdit::OnEnterState() {
	int ret;
	bool bUseSR;
	char *szMenuName;
	cGarageCamera *this;
	eGarages garage;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<CCharacter,int> playerCharacterPtr;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	CGameState_VEdit *pToCopy;
	CGameState_VEdit *from;
	CGameState_VEdit *p;
	char *szFilename;
	char *szFilename;
}

void CGameState_VEdit::SavePlayerEntryCar() {
	sSimpleInstruction<eMsgResetWheels> msg;
	int garageID;
	CGameState_VEdit *pToCopy;
	CGameState_VEdit *from;
	CGameState_VEdit *p;
	uint gslot;
}

void DisappearDriverAndPassengers(CAutoPtr<IVehicle,int> piVehicle, bool disappear) {
	ELodHint hint;
	CAutoPtr<ICharacter,int> passengers[8];
	uint numpassengers;
}

void CGameState_VEdit::DisappearPlayer(bool bcoming, bool leavinginadifferentcar) {
	CAutoPtr<IVehicle,int> vehicles[32];
	uint nvehicles;
	uint i;
	sSimpleInstruction<eMsgDrawVirtualShadowOn> msg;
	sSimpleInstruction<eMsgDrawVirtualShadowOff> msg;
	cMaskedSnapshot snap;
	uint128_t t1;
	uint128_t t2;
	CGameState_VEdit *pToCopy;
	CGameState_VEdit *from;
	CGameState_VEdit *p;
	CAutoPtr<CCharacter,int> playerCharacterPtr;
}

void CGameState_VEdit::UnSpawnDisplayVehicle() {
	CAutoPtr<ICreateVehicle,int> piDelete;
	CGameState_VEdit *pToCopy;
	CGameState_VEdit *from;
	CGameState_VEdit *p;
	ICreateVehicle *result;
	CAutoPtr<const IVehicle,int> piToDelete1;
	IVehicle *p;
	IVehicle *from;
}

bool CGameState_VEdit::SpawnDisplayVehicle(tVehicleModelUID make, MAv4ref pos, MAreal facing) {
	MAv4 npos;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
	sSimpleInstruction<eMsgResetPanelRelativeTransforms> msg;
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	CAutoPtr<ICreateVehicle,int> piCreate;
	MAv4 npos;
	uint tryme;
	sSimpleInstruction<eMsgResetWheels> msg;
	uint gslot;
	ICreateVehicle *result;
	MAv4 *this;
	MAv4 *this;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
	CGameState_VEdit *pToCopy;
	CGameState_VEdit *from;
	CGameState_VEdit *p;
	int garageID;
	uint base_vehicle_UID;
	MAv4 npos;
	MAv4 *this;
	MAv4 *this;
	sSimpleInstruction<eMsgDrawVirtualShadowOn> msg;
	sSimpleInstruction<eMsgDrawVirtualShadowOff> msg;
}

bool CGameState_VEdit::SpawnExitVehicle() {
	MAv4 exitpos;
	MAreal exitheading;
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	bool success;
	CGameState_VEdit *this;
	CAutoPtr<const IVehicleSpecification,int> piSpec;
	CAutoPtr<IVehicle,int> piVehicleInTheWay;
	uint abort;
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	CAutoPtr<CCharacter,int> playerCharacterPtr;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<IVehicle,int> piVehicle;
	cMaskedSnapshot snap;
	uint gslot;
	uint128_t t1;
	uint128_t t2;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	CAutoPtr<CCharacter,int> playerCharacterPtr;
	bool camerahack;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	IVehicleInstanceSettings *this;
}

void CGameState_VEdit::UpdateDisplayVehicleTransform() {
	float ha;
	MAq Q;
	cMaskedSnapshot snap;
	uint128_t t1;
	uint128_t t2;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
}

uint CGameState_VEdit::GarageSlotFromVehicleID(tVehicleModelUID findid, bool overwriting) {
	uint id;
	uint free;
	uint i;
	int garageID;
	uint base_vehicle_UID;
}

uint CGameState_VEdit::FindCarInGarage(tVehicleModelUID findid) {
	uint id;
	uint i;
	int garageID;
	uint base_vehicle_UID;
}

CAutoPtr<IVehicle,int> CGameState_VEdit::GetCurrentPlayerCar() {
	CAutoPtr<CCharacter,int> playerCharacterPtr;
}

void CGameState_VEdit::StartExitSequence() {
	bool playerhandled;
	CGameState_VEdit *pToCopy;
	CGameState_VEdit *from;
	CGameState_VEdit *p;
	CGameState_VEdit *this;
}

void CGameState_VEdit::OnLeaveState() {}

void CGameState_VEdit::Step() {
	CAutoPtr<CCharacter,int> playerCharacterPtr;
	CGameState_VEdit *this;
	tVehicleModelUID make;
	CGameState_VEdit *this;
	CGameState_VEdit *this;
	tVehicleModelUID make;
	CGameState_VEdit *this;
	CGameState_VEdit *this;
	MAreal facing;
	float fstick;
	float fstick2;
	MAreal x;
	MAreal x;
	MAreal x;
	float fMoveBy;
	float fMoveDir;
	MAreal x;
	MAreal y;
	MAreal HO;
}

ePartSubType CGameState_VEdit::GetPanelFromMenuString(char *pstr) {
	char *str;
	char *str;
	char *str;
	char *str;
	char *str;
	char *str;
	char *str;
}

bool CGameState_VEdit::GetColourFromMenuMessage(char *pstr, MAv4 &col) {
	char *tpstr;
	MAreal C;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
}

MAreal CGameState_VEdit::GetModVehiclePerformance(eVPropID prop) {
	MAreal f1;
	MAreal f2;
	MAreal f3;
	MAreal f4;
	eVPropID id;
	eVPropID id;
	eVPropID prop;
	uint i;
	MAreal x;
	MAreal x;
	MAreal y;
}

void CGameState_VEdit::UpdateVehicleNameIfNecessary() {
	uint base_vehicle_UID;
	uint base_vehicle_UID;
}

uint8 CGameState_VEdit::GetCurrentColourComponent(uint index) {
	sCustomCar *pmods;
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
}

void CGameState_VEdit::RestoreColour(sCustomCar *pmods) {
	sSimpleInstruction<eMsgRefreshTintFromCustomData> msg;
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	sCustomCar *this;
	int32 panel;
}

bool ModVehicleHasPart(eVPropID group, eGarageOptionFlags option) {}

bool CarDoesNotHaveOption(eVPropID group, eGarageOptionFlags option) {}

bool PartsIsFactoryFitted(eVPropID group, eGarageOptionFlags option) {}

EPartsAvailability GetPartsAvailability(eVPropID group, eGarageOptionFlags option) {}

bool CGameState_VEdit::ShouldRepairOptionBeDisabled() {
	uint i;
}

void CGameState_VEdit::ProcessCommand(char *szCommand, char *szParameters) {
	char *tszCommand;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	uint gslot;
	char *str1;
	CGameState_VEdit *this;
	char *szCommand;
	char *szParameters;
	CGameState_VEdit *this;
	char *str1;
	CGameState_VEdit *this;
	char *szCommand;
	char *szParameters;
	char *str1;
	char *str1;
	CGameState_VEdit *this;
	char *szCommand;
	char *szParameters;
	CGameState_VEdit *this;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	CGameState_VEdit *this;
	char *str;
	char *str1;
	char *str1;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
}

void CGameState_VEdit::ProcessCategoryIconsCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	Type_info eCat;
	tVSCTEntry *pVSCT;
}

void CGameState_VEdit::ProcessVehicleSelectCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	tVehicleModelUID nCarId;
	uint gslot;
	uint base_vehicle_UID;
	int garageID;
}

void CGameState_VEdit::ProcessProgressBarsCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *pmods;
	MAreal fval;
	cVehicleProperties *pParams;
	char *str1;
	MAreal y;
	char *str1;
	MAcubic zx;
	float a;
	float b;
	float d;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal a;
	MAreal b;
	MAreal d;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	char *str1;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal y;
	char *str1;
	int value;
	char *str1;
	int value;
	char *str1;
	int value;
	char *str1;
	MAreal f;
	MAreal y;
	char *str1;
	char *str1;
	CGameState_VEdit *this;
}

void CGameState_VEdit::ProcessCustomResprayCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *pmods;
	int cpnt;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	char *str1;
	char *str1;
	int dir;
	char *str1;
	char *str1;
	int temp;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	sCustomCar *this;
	sSimpleInstruction<eMsgRefreshTintFromCustomData> msg;
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	int temp;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	int32 panel;
	int32 panel;
	sCustomCar *this;
	sCustomCar *this;
	int32 panel;
}

void CGameState_VEdit::ProcessResprayCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *pmods;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	ePartSubType pst;
	MAv4 col;
	uint128_t t1;
	uint128_t t2;
	CGameState_VEdit *this;
	MAreal result;
	MAreal result;
	MAreal result;
	sSimpleInstruction<eMsgRefreshTintFromCustomData> msg;
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	MAv4 col;
	uint128_t t1;
	uint128_t t2;
	CGameState_VEdit *this;
	sRGBtint &here;
	MAreal result;
	MAreal result;
	MAreal result;
	sCustomCar *this;
	int32 panel;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	sCustomCar *this;
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	int32 panel;
	int32 panel;
	sCustomCar *this;
}

void CGameState_VEdit::ProcessCustomBodyCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *pmods;
	char *str1;
	int32 nBody;
	bool bTriggerBodyworkLoad;
	char *str1;
	char *str1;
	uint variation;
}

void CGameState_VEdit::ProcessPerformancePartsCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *pmods;
	char *str1;
	CGameState_VEdit *this;
	char *str;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	CGameState_VEdit *this;
	char *str;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	CGameState_VEdit *this;
	char *str;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
}

void CGameState_VEdit::ProcessAccessoriesCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *pmods;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
}

int32 CGameState_VEdit::GetCost(EPriceTag ePart) {
	int32 nCost;
	float fTemp;
}

void CGameState_VEdit::EnterBuyConfirmScreen(EBuyGroup eGroup, int32 nParts, EPriceTag ePriceTag) {}

void CGameState_VEdit::ProcessBuyCommand(char *szCommand, char *szParameters) {
	char *str1;
	CGameState_VEdit *this;
	sSimpleInstruction<eMsgRefreshTintFromCustomData> msg;
	int garageID;
	CGameState_VEdit *this;
	MAreal facing;
	int garageID;
	sCustomCar *pmods;
	sCustomCar *this;
	ePhysicalKitPart part;
	sCustomCar *pmods;
	sCustomCar *this;
	eTuningPart part;
	sCustomCar *pmods;
	sCustomCar *this;
	eSpecialParts part;
	MAreal fAmount;
	sCustomCar *pmods;
	float multiplier;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	sCustomCar *this;
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	int32 panel;
	int32 panel;
	sCustomCar *this;
	IPlayer *piPlayer;
	CAutoPtr<CCharacterWeapons,int> cw;
	CAutoPtr<IWeapon,int> w;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
}

void CGameState_VEdit::ProcessAmmoCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
	char *str1;
}

void CGameState_VEdit::ProcessTutorialCommand(char *szCommand, char *szParameters, EBuyGroup _eBuyGroup) {
	CAutoPtr<IMenuGUI,int> pGui;
	int nSpeechStartTime;
	int nSpeechDuration;
	float fTimeGone;
	int nDisableDuration;
	float fTimeGone;
	char *szFilename;
	char *szFilename;
	char *szFilename;
}

void CGameState_VEdit::ProcessTeleportCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	char *str1;
	char *str1;
	CGameState_VEdit *this;
	char *str1;
	CGameState_VEdit *this;
	char *str1;
	CGameState_VEdit *this;
	char *str1;
	CGameState_VEdit *this;
}

void CGameState_VEdit::HandleNoControllerDetection() {}

void CGameState_VEdit::ProcessNoControllerCommand(char *szCommand, char *szParameters) {
	char *str1;
	char *str1;
}

bool CGameState_VEdit::IsAnyCarStoredinThisCategory(Type_info eCat) {
	uint i;
	int garageID;
	tVSCTEntry *pVSCT;
}

bool CGameState_VEdit::EnterBodykitOrVehicleSelectScreen() {}

bool CGameState_VEdit::HaveAllSuspensionPartsBeenBoughtOrFactoryFitted() {}

bool CGameState_VEdit::HaveAllEnginePartsBeenBoughtOrFactoryFitted() {}

bool CGameState_VEdit::IsPanelExistedAndResprayable(eGarageOptionFlags eOption, sCustomCar *pMods) {
	int32 dpid;
	CNewVehicleHierarchyWalker walker;
	CNewVehicleHierarchyWalker *this;
	ePartSubType stype;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
	CGameState_VEdit *this;
	sCustomCar *pmods;
	int32 panel;
	int32 panel;
	sCustomCar *this;
}

bool CGameState_VEdit::IsWeaponCarried(EAmmo eAmmo) {
	EWeapons eWeapon;
	IPlayer *piPlayer;
	EAmmo eAmmo;
}

bool CGameState_VEdit::IsAnyWeaponCarriedAtAll() {}

void CGameState_VEdit::AddScreenAccordingAmmoAvailability(EAmmo eAmmo, EPriceTag ePriceTag) {
	EWeapons eWeapon;
	IPlayer *piPlayer;
	CAutoPtr<IWeapon,int> w;
	CGameState_VEdit *this;
	EAmmo eAmmo;
}

int32 CGameState_VEdit::GetAmmoShotsPerMagazine(EAmmo eAmmo) {
	EWeapons eWeapon;
	IPlayer *piPlayer;
	CAutoPtr<IWeapon,int> w;
	EAmmo eAmmo;
}

void CGameState_VEdit::SaveWeaponAmmo() {
	CAutoPtr<IPlayerDriverBehaviour,int> pDB;
	CAutoPtr<CCharacterWeapons,int> gb;
	int i;
	CAutoPtr<IWeapon,int> pW;
}

bool CGameState_VEdit::CheckNitroBottleAvailabilty(sCustomCar *pMods, uint nIndex) {
	sCustomCar *this;
}

bool CGameState_VEdit::IsPerformancePartsOptionAvailable() {
	CGameState_VEdit *this;
	sCustomCar *pmods;
}

bool CGameState_VEdit::IsResprayOptionAvailable() {
	sCustomCar *pmods;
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

Physical* fragment::Physical::Physical(Physical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

NonPhysical* fragment::NonPhysical::NonPhysical(NonPhysical &_ctor_arg) {
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment) {
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val) {
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	StaticNonPhysical &from;
	void *place;
	StaticNonPhysical &val;
	StaticNonPhysical &_ctor_arg;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	StaticNonPhysical &from;
	void *place;
	StaticNonPhysical &val;
	StaticNonPhysical &_ctor_arg;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment) {
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val) {
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment) {
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val) {
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &val;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment) {
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val) {
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &val;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment) {
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val) {
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &val;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment) {
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_colour &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
}

fade_from_vedit* hamster::CManualPtrImpl::ptr<wipe::fade_from_vedit>::type CWipeManager::AddWipe<wipe::fade_from_vedit>(fade_from_vedit &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_vedit &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
}

bool attractor::InserterNearestPred<SAttractorParkedVehicle>::operator()(SAttractorParkedVehicle *&lhs, SAttractorParkedVehicle *&rhs) {
	MAv4 diff1;
	MAv4 diff2;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
	MAreal result;
}

void void __make_heap<SAttractorParkedVehicle **, attractor::InserterNearestPred<SAttractorParkedVehicle>, SAttractorParkedVehicle *, int>(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp) {
	ptrdiff_t __parent;
	SAttractorParkedVehicle **__first;
	int __holeIndex;
	SAttractorParkedVehicle *__value;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	int __secondChild;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle *__value;
	int __holeIndex;
	SAttractorParkedVehicle **__first;
	int __parent;
}

void void __pop_heap_aux<SAttractorParkedVehicle **, SAttractorParkedVehicle *, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp) {
	SAttractorParkedVehicle *__value;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle *__value;
	int __holeIndex;
	int __secondChild;
	int __holeIndex;
	SAttractorParkedVehicle *__value;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	int __parent;
}

void void __partial_sort<SAttractorParkedVehicle **, SAttractorParkedVehicle *, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__middle, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp) {
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__i;
	SAttractorParkedVehicle **__first;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__result;
	SAttractorParkedVehicle *__value;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle *__value;
	int __holeIndex;
	SAttractorParkedVehicle **__first;
	int __secondChild;
	SAttractorParkedVehicle **__first;
	int __holeIndex;
	SAttractorParkedVehicle *__value;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	int __parent;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__last;
}

void void __introsort_loop<SAttractorParkedVehicle **, SAttractorParkedVehicle *, int, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, int __depth_limit, InserterNearestPred<SAttractorParkedVehicle> __comp) {
	SAttractorParkedVehicle **__middle;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *&__a;
	SAttractorParkedVehicle *&__b;
	SAttractorParkedVehicle *&__c;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__first;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *__pivot;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__b;
	SAttractorParkedVehicle **__b;
	SAttractorParkedVehicle *__tmp;
}

void void __final_insertion_sort<SAttractorParkedVehicle **, attractor::InserterNearestPred<SAttractorParkedVehicle> >(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, InserterNearestPred<SAttractorParkedVehicle> __comp) {
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__i;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *__val;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__result;
	SAttractorParkedVehicle **__result;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *__val;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__next;
	SAttractorParkedVehicle **__last;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__i;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *__val;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__next;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__i;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *__val;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__result;
	SAttractorParkedVehicle **__result;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle **__last;
	SAttractorParkedVehicle *__val;
	InserterNearestPred<SAttractorParkedVehicle> __comp;
	SAttractorParkedVehicle **__next;
}

SAttractorParkedVehicle** SAttractorParkedVehicle ** __lower_bound<SAttractorParkedVehicle **, float, attractor::InserterNearestPred<SAttractorParkedVehicle>, int>(SAttractorParkedVehicle **__first, SAttractorParkedVehicle **__last, float &__val, InserterNearestPred<SAttractorParkedVehicle> __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	float rhs;
	MAv4 diff1;
	MAreal result;
}

void attractor::ArrayInserterNearest<SAttractorParkedVehicle>::AddResult(Base &attractor, float distSq_2d) {
	Base &rhs;
	SAttractorParkedVehicle **__first;
	SAttractorParkedVehicle **__last;
	int __n;
	int __k;
	SAttractorParkedVehicle *&lhs;
	float rhs;
	MAv4 diff1;
	MAreal result;
	SAttractorParkedVehicle **where;
	SAttractorParkedVehicle **i;
	Base &rhs;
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

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAint maSolveCubic(MAcubic *eqn) {
	MAreal q;
	MAreal r;
	MAreal a0;
	MAreal a1;
	MAreal a2;
	MAreal temp;
	MAreal mag;
	MAreal theta;
	MAreal s1re;
	MAreal s1im;
	MAreal s2re;
	MAreal s2im;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal guess;
	union {
		MAreal F;
		uint32_t I;
	} as;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal guess;
	union {
		MAreal F;
		uint32_t I;
	} as;
	MAcubic *cube;
	MAcubic *cube;
	MAreal x;
	MAreal x;
	MAreal guess;
	union {
		MAreal F;
		uint32_t I;
	} as;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
	MAcubic *cube;
}

void SPlayList::GeneratePlayOrder(bool bShuffle) {
	bool bSelected[48];
	uint i;
	bool bFound;
	uint count;
	uint8 index;
	uint8 j;
	uint8 i;
}

void wipe::fade_from_colour::~fade_from_colour(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_colour::Step() {}

void wipe::fade_from_colour::Draw(WipeDrawHelper &helper) {}

void wipe::fade_from_vedit::~fade_from_vedit(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_vedit::Step() {}

void wipe::fade_from_vedit::Draw(WipeDrawHelper &helper) {
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
}

void cGarageCamera::~cGarageCamera(int __in_chrg) {
	ICamera *this;
	IInterface *this;
}

void cGarageCamera::Initialise(eGarages garage) {}

MAm4 cGarageCamera::GetMatrix() {}

void cGarageCamera::Step() {}

void cGarageCamera::Draw(SCameraDrawData &data) {}

void cGarageCamera::SyncCoords() {}

bool MenuSFXDrawOverride() {}

void attractor::ArrayInserterNearest<SAttractorParkedVehicle>::~ArrayInserterNearest(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

bool garage_store::InGarageMode() {}

void garage_store::SaveModVehicleDamage() {
	int garageID;
}

bool garage_store::IsEntryVehicle() {}

void garage_store::SetEntryVehicleFlag(bool b) {}

bool garage_store::TestTrackActive() {}

void garage_store::SetTestTrackActive(bool b) {}

void garage_store::SetTutorial(bool b) {}

void garage_store::SetFreeOfCharge(bool b) {}

bool garage_store::IsTutorial() {}

bool garage_store::IsFreeOfCharge() {}

void garage_store::UnlockAllVehiclesInGarage() {
	int32 id;
}

void garage_store::SetSoftSavedVehicle(CAutoPtr<IVehicle,int> piSSV) {}

sGetTuningLimits* sGetTuningLimits::sGetTuningLimits() {}

uint sGetTuningLimits::Match(eVPropID prop) {
	uint i;
}

eVPropID sGetTuningLimits::Match(uint i) {
	static eVPropID match[6] = {
		/* [0] = */ eVProp_thrust_fwd,
		/* [1] = */ eVProp_TopSpeed,
		/* [2] = */ eVProp_Flfriction,
		/* [3] = */ eVProp_Rlfriction,
		/* [4] = */ eVProp_WSeffect,
		/* [5] = */ eVPropTerminator
	};
}

bool CGameState_VEdit::StartsWith(char *str, char *start) {}

void CGameState_VEdit::DeletionNotification(uint observer) {}

float CGameState_VEdit::GetNitroMultiplier() {}

void CGameState_VEdit::~CGameState_VEdit(int __in_chrg) {
	CStateImpl<IState> *this;
	int __in_chrg;
	int __in_chrg;
	IState *this;
	IInterface *this;
	int __in_chrg;
}

void CGameState_VEdit::SpawnDisplayVehicle() {
	MAreal facing;
}

void DisappearPhysicalPanels(CAutoPtr<IVehicle,int> piVehicle, bool disappear) {
	sSimpleInstruction<eMsgResetPanelRelativeTransforms> msg;
}

void CGameState_VEdit::CloseDoor(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door) {}

bool IsARigCab(tVehicleModelUID type) {
	tVSCTEntry *pVSCT;
}

void CGameState_VEdit::ReleaseVehicleForGarage() {}

void CGameState_VEdit::LoadVehicleForGarage(tVehicleModelUID make) {
	CGameState_VEdit *this;
}

MAv4 CGameState_VEdit::GetExitLocation() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CGameState_VEdit::FinishExitSequence() {}

void CGameState_VEdit::WriteColour(MAv4ref col, sRGBtint &here) {
	MAreal result;
	MAreal result;
	MAreal result;
}

bool CGameState_VEdit::EnterConfirmOrCancelDialog(char *szCommand, char *szParameters) {}

void CGameState_VEdit::SaveColourIfNecessary(sCustomCar *pmods, int32 panel) {
	sCustomCar *this;
	int32 panel;
}

void SetGarageMenuOptionEnable(eVPropID group, eGarageOptionFlags option, CAutoPtr<IGameMenuLink_Actions,int> piLink) {}

bool StringEqualsInsensitive(char *str1, char *str2) {}

bool DoesVehicleHavePoppedTyre(CAutoPtr<IVehicle,int> piVehicle) {
	uint i;
}

bool CGameState_VEdit::CheckAndSubtractCost(EPriceTag ePart) {
	int32 nMoney;
}

bool CGameState_VEdit::EnterGarageOnFoot() {}

bool CGameState_VEdit::IsAnyCarStored() {
	uint i;
	int garageID;
}

void CGameState_VEdit::ExitBodykitOrVehicleSelectScreen() {}

bool CGameState_VEdit::IsAnyBodyworkAvailableForThisVehicle(tVehicleModelUID nID) {
	uint i;
}

bool CGameState_VEdit::IsThisBodyworkAvailableForThisVehicle(uint nVariation, tVehicleModelUID nID) {}

EWeapons CGameState_VEdit::ConvertEAmmoToEWeapons(EAmmo eAmmo) {}

bool CGameState_VEdit::AllNitroBottlesNotAvailable() {
	sCustomCar *pmods;
}

bool CGameState_VEdit::IsGapBetweenEngineStages() {}

bool CGameState_VEdit::IsAccessoriesOptionAvailable() {}

bool CGameState_VEdit::IsBodyworkOptionAvailable() {
	CGameState_VEdit *this;
	tVehicleModelUID nID;
	uint i;
}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<CGameState_VEdit, IState>::Create() {}

void garage_store::cCatchModVehicleDeletion::~cCatchModVehicleDeletion(int __in_chrg) {
	IInformOnDeletion *this;
	IInterface *this;
}

void garage_store::cCatchModVehicleDeletion::DeletionNotification() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_gamestate_vedit.cpphGaaaa() {}
