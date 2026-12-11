// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_GAMECAMERA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_GAMECAMERA_H

struct IWipe : IInterface {
	IWipe& operator=();
	IWipe();
	IWipe();
	/* vtable[1] */ virtual IWipe(IWipe*, int, void);
	/* vtable[2] */ virtual bool Step();
	/* vtable[3] */ virtual void Draw();
};

struct CAutoPtr<IMovingObject,int> {
	IMovingObject *m_pPointer;
	
	CAutoPtr<IMovingObject,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMovingObject,int>& operator=();
	IMovingObject* operator->();
	IMovingObject* operator IMovingObject *();
	bool operator<();
};

struct CAutoPtr<ICamera,int> {
	ICamera *m_pPointer;
	
	CAutoPtr<ICamera,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICamera,int>& operator=();
	ICamera* operator->();
	ICamera* operator ICamera *();
	bool operator<();
};

struct fixed_vector<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>,1,ri::fuz_container_failure_policy> {
private:
	a4 m_array[8];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>,1,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& at();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& at();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& operator[]();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& operator[]();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* begin();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* begin();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* end();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* end();
	reverse_iterator<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *> rbegin();
	reverse_iterator<const ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *> rbegin();
	reverse_iterator<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *> rend();
	reverse_iterator<const ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *> rend();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& front();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& front();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& back();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>& back();
	void push_back();
	void pop_back();
	fixed_vector<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>,1,ri::fuz_container_failure_policy>& operator=();
	void assign();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* erase();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* erase();
	void clear();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* typed_array();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* typed_array();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* indexed_pointer();
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct GameCamera {
private:
	static GameCamera *m_GameCameraInstance;
public:
	MAm4 m_BlendedCameraMatrix;
	MAm4 m_SafeMatrix;
	MAm4 m_firstCameraMatrix;
	bool m_isFirstCameraMatrixSet;
	bool m_bLastHitched;
	bool m_bThrillCamOn;
	bool m_bCameraReset;
	CAutoPtr<ICamera,int> m_piCurrentCamera;
	CAutoPtr<ICamera,int> m_piOverrideCamera;
	CAutoPtr<IMovingObject,int> m_piInterest;
	CAutoPtr<IVehicle,int> m_piPlayersLastVehicle;
	CAutoPtr<ICharacter,int> m_piPlayerCharacter;
	CAutoPtr<const ILodHint,int> m_piPreviousLodHint;
	EFactoryType m_CurrentCameraType;
	EFactoryType m_InCarCamType;
	ELodHint m_ePreviousLodHint;
	unsigned int m_CurrentBlendTime;
	unsigned int m_BlendTime;
	int m_SpecialCams;
	float m_FOVCounter;
	int m_OverrideCounter;
	fixed_vector<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>,1,ri::fuz_container_failure_policy> m_inputs;
private:
	float m_blur;
	float m_FOVAdjust;
	float m_smoothedFOVAdjust;
	bool m_ignoringBlur;
	float m_IGCSFovMultiplier;
	float m_previousIGCSFovMultiplier;
	float m_SpeedBlurTarget;
	float m_SpeedBlurCurrent;
	MAv4 m_LastVelocity;
	bool m_thrillCamWasCloseOnLastFrame;
	ExplosionCameraEffect m_cameraExplosions;
	NitrosCameraEffect m_cameraNitros;
	
public:
	GameCamera& operator=();
	GameCamera();
private:
	GameCamera();
	bool camera_too_far_from_spool_centre(MAv4ref pos);
	void ResetLODHint();
public:
	GameCamera(GameCamera*, int, void);
	static GameCamera* CreateInstance(/* parameters unknown */);
	static void DestroyInstance(/* parameters unknown */);
	static GameCamera* GetInstance(/* parameters unknown */);
	void EnsureSafeMatrix();
	CAutoPtr<ICamera,int> GetCamera();
	CAutoPtr<IMovingObject,int> GetInterest();
	MAm4 GetCameraMatrix();
	void SetCameraMatrix(MAm4 *_cammatrix, bool _snap);
	CAutoPtr<ICamera,int> GetOverrideCamera();
	void SetOverrideCamera(CAutoPtr<ICamera,int> piCamera, int blendtime);
	void Draw(CAutoPtr<IViewport,int> piViewport);
	void Reset(bool _resetblur);
	void Step();
	float GetBlur();
	void SetBlur();
	float GetFOVAdjust();
	void SetFOVAdjust();
	float GetSmoothedFOVAdjust();
	void SetSmoothedFOVAdjust();
	bool GetIsExternalBlur();
	void SetIsExternalBlur();
	void ExplosionEffect(bool Flash, MAv4 *position, float violence, bool rumble, float duration);
	void ExplosionNodeEffect(MAv4 *position, float violence, float duration, bool rumble);
	void CrashEffect(bool Flash, float violence, float _scale, bool rumble);
	void SetIGCSFovMultiplier(float value);
	void UpdateMatrix();
private:
	void NitrosEffect();
};

struct fade_from_colour : IWipe {
	MAv4 m_colour;
	float m_duration;
	bool m_bAdditive;
	
	fade_from_colour& operator=();
	fade_from_colour();
	/* vtable[1] */ virtual fade_from_colour(fade_from_colour*, int, void);
	fade_from_colour();
	/* vtable[2] */ virtual bool Step();
	/* vtable[3] */ virtual void Draw(WipeDrawHelper &helper);
};

extern bool wipeactive;
extern GameCamera *GameCamera::m_GameCameraInstance;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type wipe::crashwipe virtual table[5];
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void GameCamera::~GameCamera(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
crashwipe* hamster::CManualPtrImpl::ptr<wipe::crashwipe>::type CWipeManager::AddWipe<wipe::crashwipe>(crashwipe &val, EAddWipe eAddType, bool bSpeedDependent);
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void wipe::crashwipe::~crashwipe(int __in_chrg);
void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer);
void void hamster::DeleteSingletonObjectVar<IInputManager_detail>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_GameCamera.cpppeaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_GAMECAMERA_H
