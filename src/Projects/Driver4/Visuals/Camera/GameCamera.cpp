// STATUS: PORTED untested: 0x29ff98(PS2 crashes on null mocked CreateObject singleton every trial) fails: 0x2a0f70(tester: InputManager::Step arg = null singleton + member offset, PS2 0x4 vs PC 0x10) note: C3rdPersonCamera::Initialise dpl.h signature has extra leading param (PS2 passes char, 0.0f, bReset) | 0x29ff98 asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/GameCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/GameCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>
#include <string.h>

// float from its IEEE bits (exact PS2 constants)
static inline float gc_f(uint32_t bits) {
	float f;
	memcpy(&f, &bits, 4);
	return f;
}

// raw byte of a bool field (the PS2 code tests the byte, lbu + beqz / sltiu)
static inline unsigned char gc_raw(const bool &b) {
	return *(const unsigned char *)&b;
}

static inline float *gc_col(struct MAm4 &m, int c) {
	return (float *)&m.m_Matrix.col[c];
}

static inline void gc_identity(struct MAm4 &m) {
	for (int c = 0; c < 4; c++) {
		float *d = gc_col(m, c);
		for (int r = 0; r < 4; r++) {
			d[r] = (r == c) ? 1.0f : 0.0f;
		}
	}
}

static inline struct MAv4 gc_v4(const float v[4]) {
	struct MAv4 r;
	memcpy(&r.m_Vector, v, 16);
	return r;
}

// GameCamera::EnsureSafeMatrix body (inlined by the PS2 compiler into Draw)
static inline void gc_ensure_safe(struct GameCamera *self) {
	bool safe = true;
	for (int c = 0; c < 4; c++) {
		const unsigned char *col = (const unsigned char *)&self->m_BlendedCameraMatrix.m_Matrix.col[c];
		for (int r = 0; r < 4; r++) {
			uint32_t w;
			memcpy(&w, col + r * 4, 4);
			if ((w & 0x7f800000u) == 0x7f800000u) {
				safe = false;
			}
		}
	}
	if (safe) {
		self->m_SafeMatrix = self->m_BlendedCameraMatrix;
	}
}

// m_firstCameraMatrix = m_SafeMatrix, restart the 60-frame blend (inlined several times in Step)
static inline void gc_start_blend(struct GameCamera *self) {
	self->m_firstCameraMatrix = self->m_SafeMatrix;
	self->m_CurrentBlendTime = 0;
	if (self->m_piOverrideCamera.m_pPointer == nullptr) {
		self->m_BlendTime = 0x3c;
	} else {
		self->m_BlendTime = 0;
	}
}

static inline void gc_delete_camera(struct ICamera *p) {
	void_hamster__SHamsterDelete d;
	d(p);
}

static inline void gc_white_fade_wipe() {
	alignas(wipe__fade_from_colour) unsigned char storage[sizeof(wipe__fade_from_colour)];
	wipe__fade_from_colour &wipe = *new (storage) wipe__fade_from_colour();
	const float colour[4] = {1.0f, 1.0f, 1.0f, 1.0f};
	memcpy(&wipe.m_colour.m_Vector, colour, 16);
	wipe.m_duration = 0.5f;
	wipe.m_bAdditive = false;
	((CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager])->AddWipe(wipe, EAddWipe_Replace, true);
}

static inline IRenderer *gc_renderer() {
	return (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
}

static inline VisualsInputManager *gc_vim() {
	return (VisualsInputManager *)_7hamster_g_aSingletons[ESingletonType_InputManager_Visuals];
}

static inline CProfileSettings *gc_profile() {
	return (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
}

// 0x29ff98 GameCamera::GameCamera
GameCamera::GameCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// unsigned int n;
	// struct ContiguousActionArray_EInputAction_Camera_Change_EInputAction_Camera_LookLeft_ESingletonType_InputManager_Visuals_ &val;
	// size_t size;
	// size_t index;
	// struct ContiguousActionArray_EInputAction_Camera_Change_EInputAction_Camera_LookLeft_ESingletonType_InputManager_Visuals_ &from;
	// m_cameraExplosions / m_cameraNitros constructors run as C++ member construction.
	(this->m_inputs).m_size = 0;
	_7hamster_g_aSingletons[ESingletonType_InputManager_Visuals] = hamster__CreateObject(ESingletonType_InputManager_Visuals);
	gc_vim()->Initialise();
	ContiguousActionArray_EInputAction_Camera_Change_EInputAction_Camera_LookLeft_ESingletonType_InputManager_Visuals_ val;
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Visuals];
	for (int i = 0; i < 4; i++) {
		val.inputs[i].input_ = manager->get_input((EInputAction)(EInputAction_Camera_Change + i));
		val.inputs[i].was_pressed_ = false;
	}
	// fixed_vector::assign(1, val)
	size_t size = (this->m_inputs).m_size;
	if (1 < size) {
		(this->m_inputs).m_size = 1;
	} else if (size == 0) {
		for (size_t index = size; index < 1; index++) {
			(this->m_inputs).m_array[index] = val;
		}
		(this->m_inputs).m_size = 1;
	}
	// identity matrices
	gc_identity(this->m_SafeMatrix);
	gc_identity(this->m_BlendedCameraMatrix);
	(this->m_piCurrentCamera).m_pPointer = nullptr;
	(this->m_piOverrideCamera).m_pPointer = nullptr;
	(this->m_piPlayerCharacter).m_pPointer = nullptr;
	this->m_CurrentBlendTime = 0;
	this->m_BlendTime = 0;
	EFactoryType camType = gc_profile()->m_current.sCamera.eVehicleCamera;
	this->m_InCarCamType = camType;
	if (camType != EFactoryType_Camera_Bonnet && camType != EFactoryType_VehicleChaseCamera) {
		this->m_InCarCamType = EFactoryType_VehicleChaseCamera;
	}
	this->m_bCameraReset = true;
	this->m_previousIGCSFovMultiplier = 1.0f;
	AP_SET4((this->m_LastVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);   // vsub vf0 - vf0
	this->m_OverrideCounter = 1;
	(this->m_piPreviousLodHint).m_pPointer = nullptr;
	(this->m_piPlayersLastVehicle).m_pPointer = nullptr;
	this->m_SpecialCams = 0;
	(this->m_piInterest).m_pPointer = nullptr;
	this->m_blur = 0.0f;
	this->m_FOVAdjust = 0.0f;
	this->m_IGCSFovMultiplier = 1.0f;
	this->m_smoothedFOVAdjust = 0.0f;
	this->m_FOVCounter = 0.0f;
	this->m_ignoringBlur = false;
	this->m_isFirstCameraMatrixSet = false;
	this->m_bLastHitched = false;
	this->m_bThrillCamOn = false;
	this->m_SpeedBlurTarget = 0.0f;
	this->m_SpeedBlurCurrent = 0.0f;
}

// 0x2a0298 GameCamera::~GameCamera
GameCamera::~GameCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// size_t size;
	gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
	// fixed_vector::clear(): element destructors are empty
	(this->m_inputs).m_size = 0;
	void_hamster__DeleteSingletonObjectVar_IInputManager_detail_(ESingletonType_InputManager_Visuals);
	// fixed_vector destructor: empty element destructors only
}

// 0x2a0370 GameCamera::SetOverrideCamera
void GameCamera::SetOverrideCamera(struct CAutoPtr_ICamera_int_ piCamera, int blendtime) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 skymatrix;
	// struct MAm4 matrixToUse;
	// float step_fraction;
	// MAreal CurrentBlendTime;
	// MAreal BlendTime;
	MAm4 skymatrix = this->m_SafeMatrix;
	this->m_firstCameraMatrix = skymatrix;
	this->ResetLODHint();
	this->m_BlendTime = (unsigned int)blendtime;
	(this->m_piOverrideCamera).m_pPointer = piCamera.m_pPointer;
	this->m_CurrentBlendTime = 0;
	CAutoPtr_ICamera_int_ *selected = &this->m_piCurrentCamera;
	if (piCamera.m_pPointer != nullptr) {
		selected = &this->m_piOverrideCamera;
	}
	ICamera *camera = selected->m_pPointer;
	if (camera == nullptr) {
		return;
	}
	MAm4 matrixToUse = camera->GetMatrix();
	if (this->m_BlendTime == 0) {
		skymatrix = matrixToUse;
	} else {
		float step_fraction = ((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_fStepFraction;
		float CurrentBlendTime = (float)this->m_CurrentBlendTime;
		float BlendTime = (float)this->m_BlendTime;
		skymatrix = LinearInterpolate(this->m_firstCameraMatrix, matrixToUse, (CurrentBlendTime + step_fraction) / BlendTime, 1, 2);
	}
	((CSkyManager *)_7hamster_g_aSingletons[ESingletonType_SkyManager])->CameraTeleportReset(skymatrix);
	this->m_OverrideCounter = 2;
}

// 0x2a0528 GameCamera::Reset
void GameCamera::Reset(bool _resetblur) {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	this->ResetLODHint();
	(this->m_piOverrideCamera).m_pPointer = nullptr;
	gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
	(this->m_piCurrentCamera).m_pPointer = nullptr;
	(this->m_piInterest).m_pPointer = nullptr;
	this->m_SpecialCams = 0;
	this->m_CurrentBlendTime = 0;
	this->m_BlendTime = 0;
	this->m_blur = 0.0f;
	this->m_ignoringBlur = false;
	this->m_isFirstCameraMatrixSet = false;
	this->m_bLastHitched = false;
	this->m_bThrillCamOn = false;
	this->m_previousIGCSFovMultiplier = 1.0f;
	this->m_CurrentCameraType = EFactoryType_End;
	this->m_bCameraReset = true;
	AP_SET4((this->m_LastVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);   // vsub vf0 - vf0
	this->m_IGCSFovMultiplier = 1.0f;
	if ((this->m_cameraExplosions).Running()) {
		(this->m_cameraExplosions).Reset();
	}
	if (_resetblur) {
		this->m_FOVAdjust = 0.0f;
		this->m_smoothedFOVAdjust = 0.0f;
	}
	this->m_OverrideCounter = 2;
}

// 0x2a05f8 GameCamera::UpdateMatrix
void GameCamera::UpdateMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matrixToUse;
	// float step_fraction;
	// MAreal CurrentBlendTime;
	// MAreal BlendTime;
	CAutoPtr_ICamera_int_ *selected = &this->m_piCurrentCamera;
	if ((this->m_piOverrideCamera).m_pPointer != nullptr) {
		selected = &this->m_piOverrideCamera;
	}
	ICamera *camera = selected->m_pPointer;
	if (camera == nullptr) {
		return;
	}
	MAm4 matrixToUse = camera->GetMatrix();
	if (this->m_BlendTime == 0) {
		this->m_BlendedCameraMatrix = matrixToUse;
	} else {
		float step_fraction = ((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_fStepFraction;
		float CurrentBlendTime = (float)this->m_CurrentBlendTime;
		float BlendTime = (float)this->m_BlendTime;
		this->m_BlendedCameraMatrix = LinearInterpolate(this->m_firstCameraMatrix, matrixToUse, (CurrentBlendTime + step_fraction) / BlendTime, 1, 2);
	}
	this->EnsureSafeMatrix();
	((CSkyManager *)_7hamster_g_aSingletons[ESingletonType_SkyManager])->CameraTeleportReset(this->m_BlendedCameraMatrix);
	this->m_OverrideCounter = 2;
}

// 0x2a0768 GameCamera::Draw
void GameCamera::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float step_fraction;
	// struct SCameraDrawData sCameraDrawData;
	// float IGCSFovMultiplierToUse;
	// struct MAm4 NewMatrix;
	// struct MAm4 matrixToUse;
	// MAreal CurrentBlendTime;
	// MAreal BlendTime;
	// bool safe;
	// int r;
	// int c;
	// MAint i;
	// float fovadjust;
	// struct CAutoPtr_IVehicle_int_ playersvehicle;
	// MAreal dummy;
	// MAreal fovAdjust;
	// float result;
	// int128_t vec1;
	// float tempval;
	// float smoothedFovAdjust;
	// struct MAm4 shakeTransformation;
	CAutoPtr_ICamera_int_ *selected = &this->m_piCurrentCamera;
	if ((this->m_piOverrideCamera).m_pPointer != nullptr) {
		selected = &this->m_piOverrideCamera;
	}
	float step_fraction = ((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_fStepFraction;
	ICamera *camera = selected->m_pPointer;
	// PC: zeroed storage under the constructor (no PS2 behaviour change; keeps a mocked ctor deterministic)
	alignas(16) unsigned char drawDataStorage[sizeof(SCameraDrawData)] = {};
	SCameraDrawData &sCameraDrawData = *new (drawDataStorage) SCameraDrawData(EPlayer1);
	float IGCSFovMultiplierToUse = this->m_IGCSFovMultiplier;
	sCameraDrawData.blur = 0.0f;
	sCameraDrawData.fov = gc_f(0x3fa76c8b);   // 1.308
	if (camera != nullptr) {
		camera->Draw(sCameraDrawData);
		this->ResetLODHint();
		if (sCameraDrawData.fixed_lod.ptr != nullptr) {
			(this->m_piPreviousLodHint).m_pPointer = sCameraDrawData.fixed_lod.ptr;
			this->m_ePreviousLodHint = sCameraDrawData.fixed_lod.ptr->GetLodHint();
			(this->m_piPreviousLodHint).m_pPointer->SetLodHint(sCameraDrawData.fixed_lod.hint);
		}
		speed__SetCameraSpeedMultiplier(sCameraDrawData.speed_multiplier);
		float master = speed__GetMasterSpeedMultiplier();
		float blur = 0.0f;
		if (!(master == 0.0f)) {
			blur = sCameraDrawData.blur;
		}
		sCameraDrawData.blur = blur;
		if (gc_raw(this->m_ignoringBlur) != 0) {
			if (this->m_blur < gc_f(0x3dcccccd)) {   // 0.1
				this->m_ignoringBlur = false;
			} else {
				sCameraDrawData.blur = this->m_blur;
			}
		}
		if (this->m_BlendTime == 0) {
			this->m_BlendedCameraMatrix = sCameraDrawData.matrix;
		} else {
			MAm4 matrixToUse;
			if ((this->m_piOverrideCamera).m_pPointer != nullptr) {
				matrixToUse = (this->m_piOverrideCamera).m_pPointer->GetMatrix();
			} else {
				matrixToUse = (this->m_piCurrentCamera).m_pPointer->GetMatrix();
			}
			float CurrentBlendTime = (float)this->m_CurrentBlendTime;
			float BlendTime = (float)this->m_BlendTime;
			this->m_BlendedCameraMatrix = LinearInterpolate(this->m_firstCameraMatrix, matrixToUse, (CurrentBlendTime + step_fraction) / BlendTime, 1, 2);
		}
		gc_ensure_safe(this);   // inlined EnsureSafeMatrix
		if (0 < this->m_OverrideCounter) {
			this->m_OverrideCounter = this->m_OverrideCounter - 1;
		}
	}
	sCameraDrawData.fov = sCameraDrawData.fov * IGCSFovMultiplierToUse;
	if (((CDebugOptions *)_7hamster_g_aSingletons[ESingletonType_DebugOptions])->GetNamedOptionValueI32((char *)"PAD2 DPAD controls zoom") != 0) {
		CGamepad *pad = (CGamepad *)_7hamster_g_aSingletons[ESingletonType_Gamepad];
		const float step = gc_f(0x39800000);   // 1/4096
		unsigned int up = pad->GetButtonU8(GAMEPAD2, BUTTON_DPAD_UP);
		GameCamera__Draw__fovadjust = GameCamera__Draw__fovadjust + (float)(int)up * step;
		unsigned int down = pad->GetButtonU8(GAMEPAD2, BUTTON_DPAD_DOWN);
		GameCamera__Draw__fovadjust = GameCamera__Draw__fovadjust - (float)(int)down * step;
		if (GameCamera__Draw__fovadjust < -5.0f) {
			GameCamera__Draw__fovadjust = -5.0f;
		}
		if (5.0f < GameCamera__Draw__fovadjust) {
			GameCamera__Draw__fovadjust = 5.0f;
		}
		sCameraDrawData.fov = sCameraDrawData.fov + GameCamera__Draw__fovadjust;
	}
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	NitrosCameraEffect *nitros = &this->m_cameraNitros;
	MAm4 NewMatrix = this->m_BlendedCameraMatrix;
	if (lifeSystem != nullptr) {
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player != nullptr) {
			IVehicle *playersvehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
			if (playersvehicle != nullptr) {
				MAv4 pos = ((IMovingObject *)playersvehicle)->GetPosition();
				const float *p = AP_F4(pos.m_Vector);
				const float *camPos = gc_col(this->m_BlendedCameraMatrix, 3);
				float rel[4];
				for (int i = 0; i < 4; i++) {
					rel[i] = camPos[i] - p[i];
				}
				float poiShift = nitros->GetPOIShift();
				float fovShift = nitros->GetFOVShift();
				sCameraDrawData.fov = sCameraDrawData.fov + fovShift;
				float scaled[4];
				for (int i = 0; i < 4; i++) {
					scaled[i] = rel[i] * poiShift;
				}
				MAv4 pos2 = ((IMovingObject *)playersvehicle)->GetPosition();
				const float *p2 = AP_F4(pos2.m_Vector);
				const float *shift = AP_F4((this->m_cameraNitros).m_CamShift.m_Vector);
				float *dst = gc_col(NewMatrix, 3);
				for (int i = 0; i < 4; i++) {
					dst[i] = (p2[i] + scaled[i]) + shift[i];
				}
			}
		}
	}
	float fovAdjust = this->m_FOVAdjust;
	float smoothedFovAdjust = this->m_smoothedFOVAdjust;
	if (fovAdjust == 0.0f) {
		if (0.0f < smoothedFovAdjust) {
			float v = smoothedFovAdjust - gc_f(0x3b03126f);   // 0.002
			if (v < 0.0f) {
				v = 0.0f;
			}
			this->m_smoothedFOVAdjust = v;
		}
	} else {
		float diff = fovAdjust - smoothedFovAdjust;
		if (gc_f(0x3ba3d70a) < diff) {   // 0.005
			this->m_smoothedFOVAdjust = smoothedFovAdjust + gc_f(0x3b03126f);
		} else if (diff < gc_f(0xbba3d70a)) {
			this->m_smoothedFOVAdjust = smoothedFovAdjust - gc_f(0x3b03126f);
		}
		float counter = this->m_FOVCounter + gc_f(0x3e051eb8);   // 0.13
		this->m_FOVCounter = counter;
		float sine = vu0_sin(counter * gc_f(0x3ecccccd));   // vcallms 0x478, 0.4
		float result = this->m_smoothedFOVAdjust * (sine * gc_f(0x3e4ccccd));   // 0.2
		sCameraDrawData.fov = sCameraDrawData.fov + result;
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		IVehicle *playersvehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
		if (playersvehicle != nullptr) {
			MAv4 pos = ((IMovingObject *)playersvehicle)->GetPosition();
			const float *p = AP_F4(pos.m_Vector);
			float *dst = gc_col(NewMatrix, 3);
			float k = result * 0.75f;
			for (int i = 0; i < 4; i++) {
				dst[i] = dst[i] + (p[i] - dst[i]) * k;
			}
			dst[3] = 1.0f;
			dst[1] = dst[1] + result * gc_f(0x3f4ccccd);   // 0.8
		}
	}
	float tempval = this->m_smoothedFOVAdjust * gc_f(0x3f4ccccd);
	gc_renderer()->SetMoodPrivate(ERendererMood_Tripotron, &tempval);
	if ((this->m_cameraExplosions).Running()) {
		MAm4 shakeTransformation;
		gc_identity(shakeTransformation);
		(this->m_cameraExplosions).Calculate(gc_f(0x3d086595), shakeTransformation);   // 0.0333
		NewMatrix = NewMatrix * shakeTransformation;
	}
	piViewport.m_pPointer->SetAspectRatio(gc_f(0x3fe38e39));   // 16/9
	piViewport.m_pPointer->SetFOV(sCameraDrawData.fov);
	piViewport.m_pPointer->SetCameraToWorldTransform(NewMatrix);
	piViewport.m_pPointer->SetMotionBlur(sCameraDrawData.blur);
	nitros->Draw(piViewport, step_fraction);
}

// 0x2a0f70 GameCamera::Step
void GameCamera::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float fThrillPressure;
	// bool switch_thrill_cam;
	// struct ThrillCamDisabler disabler;
	// bool bCamChange;
	// EDriverEmbarkationState embarkationstate;
	// MAreal dummy;
	// bool &bThrillCamOn;
	// float &__b;
	// unsigned int n;
	// struct void_hamster__SHamsterDelete d;
	// creator_function_return_type p;
	// struct CAutoPtr_const_IGetPosition_int_ piToTrack;
	// float boundingRadius;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct ICamera *p;
	// struct CAutoPtr_CCharacter_int_ character;
	// struct CAutoPtr_IVehicle_int_ vehicle;
	// struct sQueryNitroState nitrosMsg;
	// struct CAutoPtr_IVehicle_int_ playersvehicle;
	// struct sReturnJoinedVehicleWithoutCrashingCamera msg;
	// float speed;
	// float scale;
	// struct sCustomCar *piMod;
	// struct MAm4 matOffset;
	// struct MAm4 rotationY180Matrix;
	// MAreal s;
	// MAreal x;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// EVehicleDoor edoor;
	// struct MAm4 tm;
	// struct MAv4 relplayerpos;

	// --- speed blur ---
	if (*(const unsigned char *)&gc_profile()->m_current.sCamera.bSpeedEffects == 0) {
		this->m_SpeedBlurCurrent = 0.0f;
		this->m_SpeedBlurTarget = 0.0f;
	}
	{
		float current = this->m_SpeedBlurCurrent;
		float target = this->m_SpeedBlurTarget;
		if (current < target) {
			float v = current + 0.5f;
			this->m_SpeedBlurCurrent = v;
			if (target < v) {
				this->m_SpeedBlurCurrent = target;
			}
			current = this->m_SpeedBlurCurrent;
			target = this->m_SpeedBlurTarget;
		} else {
			current = this->m_SpeedBlurCurrent;
		}
		if (target < current) {
			float v = current - gc_f(0x3ba3d70a);   // 0.005
			this->m_SpeedBlurCurrent = v;
			if (v < target) {
				this->m_SpeedBlurCurrent = target;
			}
		}
	}
	{
		float zoomSpeedThreshold = gc_f(0x358637bd);   // 1e-6
		gc_renderer()->SetMoodPrivate(ERendererMood_ZoomSpeedThreshold, &zoomSpeedThreshold);
		float zoomSpeedAmount = 1.0f;
		gc_renderer()->SetMoodPrivate(ERendererMood_ZoomSpeedAmount, &zoomSpeedAmount);
		alignas(16) float velocity[4];
		{
			const float *lv = AP_F4((this->m_LastVelocity).m_Vector);
			float s = this->m_SpeedBlurCurrent;
			for (int i = 0; i < 4; i++) {
				velocity[i] = lv[i] * s;
			}
		}
		gc_renderer()->SetMoodPrivate(ERendererMood_ZoomCameraVelocity, velocity);
		if ((this->m_piOverrideCamera).m_pPointer != nullptr) {
			this->m_SpeedBlurCurrent = 0.0f;
			alignas(16) float velocity2[4];
			const float *lv = AP_F4((this->m_LastVelocity).m_Vector);
			float s = this->m_SpeedBlurCurrent;
			for (int i = 0; i < 4; i++) {
				velocity2[i] = lv[i] * s;
			}
			gc_renderer()->SetMoodPrivate(ERendererMood_ZoomCameraVelocity, velocity2);
		}
		float zoomRadius = 1.0f - this->m_SpeedBlurCurrent * gc_f(0x3f4ccccd);   // 0.8
		gc_renderer()->SetMoodPrivate(ERendererMood_ZoomRadius, &zoomRadius);
		gc_renderer()->SetMoodPrivate(ERendererMood_ZoomAmountOverride, &this->m_SpeedBlurCurrent);
	}
	this->m_SpeedBlurTarget = 0.0f;
	((InputManager *)&gc_vim()->m_manager)->Step();

	// --- blend / override camera ---
	if (this->m_BlendTime != 0) {
		unsigned int n = this->m_CurrentBlendTime + 1;
		this->m_CurrentBlendTime = n;
		if (!(n < this->m_BlendTime)) {
			this->m_CurrentBlendTime = 0;
			this->m_BlendTime = 0;
		}
	}
	if ((this->m_piOverrideCamera).m_pPointer != nullptr) {
		(this->m_piOverrideCamera).m_pPointer->Step();
	}

	// --- inputs ---
	Input *inputs = (this->m_inputs).m_array[0].inputs;
	if (gc_vim()->IsActionEnabled(EInputAction_Camera_Thrill_Toggle)) {
		bool toggle = false;
		if (inputs[2].input_.m_pPointer->IsPressed()) {
			toggle = gc_raw(inputs[2].was_pressed_) == 0;
		}
		this->m_bThrillCamOn = (((unsigned char)toggle ^ gc_raw(this->m_bThrillCamOn)) != 0);
	}
	// ThrillCamDisabler disabler(m_bThrillCamOn): turns the thrill cam off on exit unless KeepThrillCamEnabled()
	bool *bThrillCamOn = &this->m_bThrillCamOn;
	bool disableThrillCam = true;
	bool switch_thrill_cam = false;
	float fThrillPressure = 0.0f;
	if (gc_raw(this->m_bThrillCamOn) != 0) {
		float pressure = inputs[1].input_.m_pPointer->value_;
		const float minPressure = gc_f(0x3727c5ac);   // 1e-5
		fThrillPressure = (pressure < minPressure) ? minPressure : pressure;
		if (inputs[3].input_.m_pPointer->IsPressed()) {
			switch_thrill_cam = gc_raw(inputs[3].was_pressed_) == 0;
		}
	}
	bool bCamChange = false;
	if (gc_vim()->IsActionEnabled(EInputAction_Camera_Change)) {
		if (inputs[0].input_.m_pPointer->IsPressed()) {
			bCamChange = gc_raw(inputs[0].was_pressed_) == 0;
		}
	}
	for (int i = 0; i < 4; i++) {
		inputs[i].was_pressed_ = inputs[i].input_.m_pPointer->IsPressed();
	}

	// --- player ---
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	IPlayer *player;
	CCharacter *character;
	EDriverEmbarkationState embarkationstate;
	if (lifeSystem == nullptr) {
		goto done;
	}
	player = lifeSystem->GetPlayer(EPlayer1);
	if (player == nullptr) {
		goto done;
	}
	character = player->GetCharacter().m_pPointer;
	if (character == nullptr) {
		goto done;
	}
	if ((this->m_cameraNitros).m_NumEffects != 0) {
		if (character->GetVehicle().m_pPointer == nullptr) {
			(this->m_cameraNitros).m_NumEffects = 0;
		}
	}
	if (gc_profile()->IsCheatActive(eCheat_FarOut)) {
		this->m_ignoringBlur = true;
		this->m_blur = gc_f(0x3f4ccccd);   // 0.8
		this->m_FOVAdjust = gc_f(0x3f4ccccd);
		faroutcheatreset = true;
	} else if (gc_raw(faroutcheatreset) != 0) {
		faroutcheatreset = false;
		this->m_FOVAdjust = 0.0f;
		this->m_blur = 0.0f;
		this->m_ignoringBlur = false;
	}
	{
		bool deadOrArrested = false;
		if (player->GetCharacter().m_pPointer->IsDead()) {
			if (!player->GetCharacter().m_pPointer->IsMeleed()) {
				deadOrArrested = true;
			} else if (player->GetCharacter().m_pPointer->IsArrested()) {
				deadOrArrested = true;
			}
		} else if (player->GetCharacter().m_pPointer->IsArrested()) {
			deadOrArrested = true;
		}
		if (deadOrArrested) {
			ICamera *camera = (this->m_piCurrentCamera).m_pPointer;
			if (this->m_CurrentCameraType != EFactoryType_Camera_Character_Dead_Player) {
				this->m_CurrentBlendTime = 0;
				this->m_BlendTime = 0;
				gc_delete_camera(camera);
				bool bActuallyDead = player->GetCharacter().m_pPointer->IsDead();
				CDeadPlayerCamera *created = (CDeadPlayerCamera *)hamster__CreateObject(EFactoryType_Camera_Character_Dead_Player);
				hamster__GetFactoryName(EFactoryType_Camera_Character_Dead_Player);
				(this->m_piCurrentCamera).m_pPointer = created->Initialise(CAutoPtr_const_ICharacter_int_{(ICharacter *)character}, 0.0f, bActuallyDead);
				this->m_CurrentCameraType = EFactoryType_Camera_Character_Dead_Player;
				(this->m_piInterest).m_pPointer = (IMovingObject *)character;
				this->m_SpeedBlurCurrent = 0.0f;
				(this->m_piPlayerCharacter).m_pPointer = (ICharacter *)character;
				this->m_SpeedBlurTarget = 0.0f;
				camera = (this->m_piCurrentCamera).m_pPointer;
			}
			camera->Step();
			goto done;
		}
	}
	embarkationstate = character->GetEmbarkationState();

	// --- special cameras ---
	if (this->m_SpecialCams == 1) {
		// thrill cam
		if (embarkationstate == EDriverEmbarkationState_OutOfVehicle) {
			gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
			this->m_BlendTime = 0;
			(this->m_piCurrentCamera).m_pPointer = nullptr;
			(this->m_piInterest).m_pPointer = nullptr;
			this->m_SpecialCams = 0;
			goto done;
		}
		if ((this->m_piCurrentCamera).m_pPointer == nullptr) {
			(this->m_piInterest).m_pPointer = nullptr;
			CThrillCamTM *created = (CThrillCamTM *)hamster__CreateObject(EFactoryType_ThrillCamTM);
			hamster__GetFactoryName(EFactoryType_ThrillCamTM);
			IVehicle *vehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
			IThrillCamTM *thrill = created->Initialise(CAutoPtr_const_IVehicle_int_{vehicle}, fThrillPressure);
			this->m_CurrentCameraType = EFactoryType_ThrillCamTM;
			disableThrillCam = false;   // disabler.KeepThrillCamEnabled()
			(this->m_piCurrentCamera).m_pPointer = thrill;
			thrill->Step();
			MAm4 tm = (this->m_piCurrentCamera).m_pPointer->GetMatrix();
			MAv4 vpos = ((IMovingObject *)player->GetCharacter().m_pPointer->GetVehicle().m_pPointer)->GetPosition();
			const float *camPos = gc_col(tm, 3);
			const float *vp = AP_F4(vpos.m_Vector);
			float rel[4];
			for (int i = 0; i < 4; i++) {
				rel[i] = camPos[i] - vp[i];
			}
			IVehicleSpecification *spec = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer->GetSpecification().m_pPointer;
			float boundingRadius = spec->m_BoundingRadius + 1.5f;
			float dist2 = rel[0] * rel[0] + rel[1] * rel[1] + rel[2] * rel[2];
			this->m_thrillCamWasCloseOnLastFrame = dist2 < boundingRadius * boundingRadius;
			goto done;
		}
		{
			bool close = true;
			MAm4 tm = (this->m_piCurrentCamera).m_pPointer->GetMatrix();
			MAv4 vpos = ((IMovingObject *)player->GetCharacter().m_pPointer->GetVehicle().m_pPointer)->GetPosition();
			const float *camPos = gc_col(tm, 3);
			const float *vp = AP_F4(vpos.m_Vector);
			float rel[4];
			for (int i = 0; i < 4; i++) {
				rel[i] = camPos[i] - vp[i];
			}
			IVehicleSpecification *spec = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer->GetSpecification().m_pPointer;
			float boundingRadius = spec->m_BoundingRadius;
			float limit = boundingRadius * boundingRadius + 2.25f;
			float dist2 = rel[0] * rel[0] + rel[1] * rel[1] + rel[2] * rel[2];
			if (!(dist2 < limit)) {
				close = false;
			}
			bool leaveThrillCam;
			if (fThrillPressure == 0.0f) {
				leaveThrillCam = true;
			} else {
				tm = (this->m_piCurrentCamera).m_pPointer->GetMatrix();
				if (this->camera_too_far_from_spool_centre(gc_v4(gc_col(tm, 3)))) {
					leaveThrillCam = true;
				} else if (switch_thrill_cam) {
					leaveThrillCam = true;
				} else if (close && gc_raw(this->m_thrillCamWasCloseOnLastFrame) == 0) {
					leaveThrillCam = true;
				} else {
					leaveThrillCam = false;
				}
			}
			if (leaveThrillCam) {
				gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
				(this->m_piCurrentCamera).m_pPointer = nullptr;
				(this->m_piInterest).m_pPointer = nullptr;
				this->m_SpecialCams = 0;
				disableThrillCam = false;
				gc_white_fade_wipe();
			} else {
				((IThrillCamTM *)(this->m_piCurrentCamera).m_pPointer)->SetPressure(fThrillPressure);
				disableThrillCam = false;
				(this->m_piCurrentCamera).m_pPointer->Step();
				CCharacter *c = player->GetCharacter().m_pPointer;
				if (c == nullptr) {
					this->m_thrillCamWasCloseOnLastFrame = close;
					goto done;
				}
				IVehicle *vehicle = c->GetVehicle().m_pPointer;
				if (vehicle != nullptr) {
					sQueryNitroState nitrosMsg;
					nitrosMsg.msgid = eMsgQueryNitroState;
					nitrosMsg.data.ftemp = 0.0f;
					nitrosMsg.data.bnitro = false;
					vehicle->SendVehicleMessage(nitrosMsg);
					(this->m_cameraNitros).Update(gc_raw(nitrosMsg.data.bnitro) != 0);
				}
			}
			this->m_thrillCamWasCloseOnLastFrame = close;
			goto done;
		}
	}
	if (this->m_SpecialCams == 2) {
		// free camera
		if ((this->m_piCurrentCamera).m_pPointer == nullptr) {
			(this->m_piInterest).m_pPointer = nullptr;
			CFreeCamera *created = (CFreeCamera *)hamster__CreateObject(EFactoryType_Camera_Free);
			hamster__GetFactoryName(EFactoryType_Camera_Free);
			(this->m_piCurrentCamera).m_pPointer = created->Initialise(this->m_BlendedCameraMatrix, GAMEPAD2);
			this->m_CurrentCameraType = EFactoryType_Camera_Free;
		}
		(this->m_piCurrentCamera).m_pPointer->Step();
		if (bCamChange) {
			gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
			(this->m_piCurrentCamera).m_pPointer = nullptr;
			this->m_SpecialCams = 3;
			(this->m_piInterest).m_pPointer = nullptr;
		}
		goto done;
	}
	if (this->m_SpecialCams == 3) {
		// tracking camera
		if ((this->m_piCurrentCamera).m_pPointer == nullptr) {
			(this->m_piInterest).m_pPointer = nullptr;
			IGetPosition *piToTrack = (IGetPosition *)player;
			bool inVehicle = false;
			if (player->GetCharacter().m_pPointer != nullptr) {
				inVehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer != nullptr;
			}
			if (inVehicle) {
				piToTrack = nullptr;
				IVehicle *vehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
				if (vehicle != nullptr) {
					piToTrack = (IGetPosition *)(IMovingObject *)vehicle;
				}
			}
			CTrackingCamera *created = (CTrackingCamera *)hamster__CreateObject(EFactoryType_Camera_Tracking);
			hamster__GetFactoryName(EFactoryType_Camera_Tracking);
			MAv4 position = gc_v4(gc_col(this->m_BlendedCameraMatrix, 3));
			(this->m_piCurrentCamera).m_pPointer = created->Initialise(position, CAutoPtr_const_IGetPosition_int_{piToTrack}, 2.0f, 0.0f, 1.0f, 0.0f,
			                                                           CAutoPtr_const_ILodHint_int_{nullptr}, ELodHint_Whatever, 1);
			this->m_CurrentCameraType = EFactoryType_Camera_Tracking;
		}
		(this->m_piCurrentCamera).m_pPointer->Step();
		if (bCamChange) {
			gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
			this->m_SpecialCams = 0;
			(this->m_piCurrentCamera).m_pPointer = nullptr;
			(this->m_piInterest).m_pPointer = nullptr;
		}
		goto done;
	}

	// --- normal cameras ---
	{
		bool inVehicle = false;
		if (embarkationstate != EDriverEmbarkationState_OutOfVehicle && embarkationstate != EDriverEmbarkationState_GettingIn &&
		    embarkationstate != EDriverEmbarkationState_AttemptingToGetIn) {
			inVehicle = embarkationstate != EDriverEmbarkationState_AttemptingToGetOut;
		}
		if (!inVehicle) {
			// on foot: 3rd person camera
			if (bCamChange) {
				this->m_BlendTime = 0;
				this->m_SpecialCams = 2;
				gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
				(this->m_piInterest).m_pPointer = nullptr;
				(this->m_piCurrentCamera).m_pPointer = nullptr;
				goto done;
			}
			if (character->GetVehicle().m_pPointer == nullptr) {
				bool reset;
				if ((CCharacter *)(this->m_piPlayerCharacter).m_pPointer != character) {
					reset = (this->m_piCurrentCamera).m_pPointer != nullptr;
				} else if (this->m_CurrentCameraType == EFactoryType_Camera_Character_3rdPerson) {
					reset = false;
				} else {
					reset = (this->m_piCurrentCamera).m_pPointer != nullptr;
				}
				if (reset) {
					gc_start_blend(this);
					gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
					(this->m_piCurrentCamera).m_pPointer = nullptr;
					(this->m_piInterest).m_pPointer = nullptr;
				}
				(this->m_piPlayerCharacter).m_pPointer = (ICharacter *)character;
			}
			if ((this->m_piCurrentCamera).m_pPointer == nullptr) {
				C3rdPersonCamera *created = (C3rdPersonCamera *)hamster__CreateObject(EFactoryType_Camera_Character_3rdPerson);
				hamster__GetFactoryName(EFactoryType_Camera_Character_3rdPerson);
				// PS2: Initialise(character, 0.0f, m_bCameraReset) through vtable slot 5
				(this->m_piCurrentCamera).m_pPointer = created->Initialise(CAutoPtr_const_ICharacter_int_{(ICharacter *)character}, 0.0f,
				                                                           gc_raw(this->m_bCameraReset) != 0);
				this->m_CurrentCameraType = EFactoryType_Camera_Character_3rdPerson;
				(this->m_piInterest).m_pPointer = (IMovingObject *)character;
				(this->m_piPlayerCharacter).m_pPointer = (ICharacter *)character;
			}
			(this->m_piCurrentCamera).m_pPointer->Step();
			this->m_bCameraReset = false;
			goto done;
		}
		if (embarkationstate != EDriverEmbarkationState_GettingOut && embarkationstate != EDriverEmbarkationState_Driving &&
		    embarkationstate != EDriverEmbarkationState_Passenger) {
			// other states (embarkation camera)
			if (embarkationstate == EDriverEmbarkationState_AttemptingToGetOut) {
				this->m_bCameraReset = false;
				goto done;
			}
			IVehicle *piVehicle = nullptr;
			if (embarkationstate == EDriverEmbarkationState_GettingIn) {
				piVehicle = character->GetEnteringVehicle().m_pPointer;
			} else if (embarkationstate == EDriverEmbarkationState_GettingOut) {
				piVehicle = character->GetVehicle().m_pPointer;
			}
			if (piVehicle != nullptr) {
				bool create = true;
				if ((this->m_piCurrentCamera).m_pPointer != nullptr) {
					if (this->m_CurrentCameraType != EFactoryType_Camera_Tracking) {
						gc_start_blend(this);
						gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
						(this->m_piCurrentCamera).m_pPointer = nullptr;
						(this->m_piInterest).m_pPointer = nullptr;
					}
					create = (this->m_piCurrentCamera).m_pPointer == nullptr;
				}
				if (create) {
					EVehicleDoor edoor = player->GetCharacter().m_pPointer->GetRequestedVehicleDoor();
					if (edoor == EVehicleDoor_Undef) {
						MAm4 vehicleMatrix = ((IMovingObject *)piVehicle)->GetMatrix();
						edoor = (EVehicleDoor)0;
						MAm4 tm;
						tm.invertRotateTranslate(vehicleMatrix);
						MAv4 playerPos = ((IMovingObject *)character)->GetPosition();
						const float *pp = AP_F4(playerPos.m_Vector);
						float relplayerpos[4];
						for (int r = 0; r < 4; r++) {
							relplayerpos[r] = gc_col(tm, 0)[r] * pp[0] + gc_col(tm, 1)[r] * pp[1] + gc_col(tm, 2)[r] * pp[2] + gc_col(tm, 3)[r] * pp[3];
						}
						if (relplayerpos[0] < 0.0f) {
							edoor = (EVehicleDoor)1;
						}
					}
					(this->m_piInterest).m_pPointer = nullptr;
					CCharacter *c = player->GetCharacter().m_pPointer;
					(this->m_piCurrentCamera).m_pPointer = camera__CreateDefaultEmbarkationCamera(CAutoPtr_const_CCharacter_int_{c}, edoor);
					this->m_CurrentCameraType = EFactoryType_Camera_Tracking;
				}
			}
			(this->m_piCurrentCamera).m_pPointer->Step();
			goto done;
		}

		// in a vehicle
		{
			bool startThrill = false;
			if (!(fThrillPressure == 0.0f)) {
				if (embarkationstate != EDriverEmbarkationState_GettingOut) {
					startThrill = player->GetEnabled();
				}
			}
			if (startThrill) {
				this->m_SpecialCams = 1;
				this->m_BlendTime = 0;
				gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
				(this->m_piInterest).m_pPointer = nullptr;
				(this->m_piCurrentCamera).m_pPointer = nullptr;
				disableThrillCam = false;
				gc_white_fade_wipe();
				goto done;
			}
		}
		if (bCamChange) {
			EFactoryType inCar = this->m_InCarCamType;
			if (inCar == EFactoryType_Camera_Bonnet) {
				this->m_InCarCamType = EFactoryType_Camera_MatrixOffset;
				gc_profile()->m_current.sCamera.eVehicleCamera = EFactoryType_Camera_MatrixOffset;
				this->m_BlendTime = 0;
				this->m_SpecialCams = 2;
				gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
				(this->m_piInterest).m_pPointer = nullptr;
				(this->m_piCurrentCamera).m_pPointer = nullptr;
				goto done;
			}
			if (inCar == EFactoryType_VehicleChaseCamera) {
				this->m_InCarCamType = EFactoryType_Camera_Bonnet;
				gc_profile()->m_current.sCamera.eVehicleCamera = EFactoryType_Camera_Bonnet;
			} else if (inCar == EFactoryType_Camera_MatrixOffset) {
				this->m_InCarCamType = EFactoryType_VehicleChaseCamera;
				gc_profile()->m_current.sCamera.eVehicleCamera = EFactoryType_VehicleChaseCamera;
			}
		}
		{
			IVehicle *playersvehicle = player->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
			sQueryNitroState nitrosMsg;
			nitrosMsg.msgid = eMsgQueryNitroState;
			nitrosMsg.data.ftemp = 0.0f;
			nitrosMsg.data.bnitro = false;
			playersvehicle->SendVehicleMessage(nitrosMsg);
			(this->m_cameraNitros).Update(gc_raw(nitrosMsg.data.bnitro) != 0);
			if (this->m_InCarCamType == EFactoryType_Camera_Bonnet) {
				(this->m_cameraNitros).m_NumEffects = 0;
			}
			if (gc_profile()->IsCheatActive(eCheat_InfiniteNitro)) {
				sCustomCar *piMod = playersvehicle->GetCustomCarData();
				if (piMod != nullptr) {
					if (gc_profile()->IsCheatActive(eCheat_DoubleNitro)) {
						piMod->nitro = 80.0f;
					} else {
						piMod->nitro = 40.0f;
					}
				}
			}
			sReturnJoinedVehicleWithoutCrashingCamera msg;
			msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
			msg.ret.m_pPointer = nullptr;
			playersvehicle->SendVehicleMessage(msg);
			bool hitched = msg.ret.m_pPointer == nullptr;
			bool hitchChanged = ((unsigned char)hitched ^ gc_raw(this->m_bLastHitched)) != 0;
			this->m_bLastHitched = hitched;
			if ((this->m_piCurrentCamera).m_pPointer != nullptr) {
				EFactoryType currentType = this->m_CurrentCameraType;
				bool keep;
				if (currentType == this->m_InCarCamType && !hitchChanged && (this->m_piPlayersLastVehicle).m_pPointer == playersvehicle &&
				    embarkationstate != EDriverEmbarkationState_GettingOut) {
					keep = true;
				} else if (embarkationstate == EDriverEmbarkationState_GettingOut && currentType == EFactoryType_VehicleChaseCamera) {
					keep = true;
				} else {
					keep = false;
				}
				if (!keep) {
					gc_start_blend(this);
					gc_delete_camera((this->m_piCurrentCamera).m_pPointer);
					(this->m_piCurrentCamera).m_pPointer = nullptr;
					(this->m_piInterest).m_pPointer = nullptr;
				}
			}
			if ((this->m_piCurrentCamera).m_pPointer == nullptr) {
				if (embarkationstate == EDriverEmbarkationState_GettingOut) {
					if (this->m_CurrentCameraType != EFactoryType_VehicleChaseCamera) {
						CChaseCamera_LookAround *created = (CChaseCamera_LookAround *)hamster__CreateObject(EFactoryType_VehicleChaseCamera);
						hamster__GetFactoryName(EFactoryType_VehicleChaseCamera);
						CCharacter *c = player->GetCharacter().m_pPointer;
						(this->m_piCurrentCamera).m_pPointer = created->Initialise(CAutoPtr_const_ICharacter_int_{(ICharacter *)c}, GAMEPAD1, 0.0f);
						this->m_CurrentCameraType = EFactoryType_VehicleChaseCamera;
					}
				} else {
					EFactoryType inCar = this->m_InCarCamType;
					if (inCar == EFactoryType_Camera_Bonnet) {
						CBonnetCamera *created = (CBonnetCamera *)hamster__CreateObject(EFactoryType_Camera_Bonnet);
						hamster__GetFactoryName(EFactoryType_Camera_Bonnet);
						(this->m_piCurrentCamera).m_pPointer = created->Initialise(CAutoPtr_const_IVehicle_int_{playersvehicle}, GAMEPAD1);
						this->m_CurrentCameraType = inCar;
					} else if (inCar == EFactoryType_VehicleChaseCamera) {
						CChaseCamera_LookAround *created = (CChaseCamera_LookAround *)hamster__CreateObject(EFactoryType_VehicleChaseCamera);
						hamster__GetFactoryName(EFactoryType_VehicleChaseCamera);
						CCharacter *c = player->GetCharacter().m_pPointer;
						(this->m_piCurrentCamera).m_pPointer = created->Initialise(CAutoPtr_const_ICharacter_int_{(ICharacter *)c}, GAMEPAD1, 0.0f);
						this->m_CurrentCameraType = inCar;
					} else {
						MAm4 matOffset;
						gc_identity(matOffset);
						MAm4 rotationY180Matrix;
						gc_identity(rotationY180Matrix);
						rotationY180Matrix.setYRotation(gc_f(0x40490e56));   // 3.1415
						IVehicleSpecification *spec = playersvehicle->GetSpecification().m_pPointer;
						memcpy(&matOffset.m_Matrix.col[3], &spec->m_CameraPositions[5].m_Vector, 16);
						matOffset = matOffset * rotationY180Matrix;
						CMatrixOffsetCamera *created = (CMatrixOffsetCamera *)hamster__CreateObject(EFactoryType_Camera_MatrixOffset);
						hamster__GetFactoryName(EFactoryType_Camera_MatrixOffset);
						IGetMatrix *attach = (playersvehicle != nullptr) ? (IGetMatrix *)(IMovingObject *)playersvehicle : nullptr;
						(this->m_piCurrentCamera).m_pPointer = created->Initialise(attach, matOffset);
						this->m_CurrentCameraType = EFactoryType_Camera_MatrixOffset;
					}
				}
				if (bCamChange) {
					this->m_BlendTime = 0;
				}
				(this->m_piPlayersLastVehicle).m_pPointer = playersvehicle;
				(this->m_piInterest).m_pPointer = (playersvehicle != nullptr) ? (IMovingObject *)playersvehicle : nullptr;
			}
			// speed blur from the vehicle velocity
			MAv4 velocity = ((IMovingObject *)playersvehicle)->GetVelocity();
			const float *v = AP_F4(velocity.m_Vector);
			this->m_LastVelocity = velocity;
			float speed = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3]);
			if (gc_f(0x3727c5ac) < speed) {   // 1e-5
				float inv = 1.0f / speed;
				float *lv = AP_F4((this->m_LastVelocity).m_Vector);
				for (int i = 0; i < 4; i++) {
					lv[i] = v[i] * inv;
				}
			}
			if (55.0f < speed) {
				speed = 55.0f;
			}
			float scale = speed;
			if (speed < 6.0f) {
				this->m_SpeedBlurTarget = 0.0f;
			} else {
				scale = speed - 6.0f;
				this->m_SpeedBlurTarget = scale * gc_f(0x3ca72f05);   // 1/49
			}
			if (gc_raw(nitrosMsg.data.bnitro) != 0) {
				if (27.5f <= scale) {
					this->m_SpeedBlurTarget = 1.0f;
				} else if (0.0f < scale) {
					this->m_SpeedBlurTarget = scale * gc_f(0x3d14f209);   // 1/27.5
				}
			}
			float forward[4];
			for (int r = 0; r < 4; r++) {
				forward[r] = gc_col(this->m_SafeMatrix, 0)[r] * 0.0f + gc_col(this->m_SafeMatrix, 1)[r] * 0.0f + gc_col(this->m_SafeMatrix, 2)[r] * -1.0f +
				             gc_col(this->m_SafeMatrix, 3)[r] * 0.0f;
			}
			float *lv = AP_F4((this->m_LastVelocity).m_Vector);
			float lastVel[4] = {lv[0], lv[1], lv[2], lv[3]};
			float x = lastVel[0] * forward[0] + lastVel[1] * forward[1] + lastVel[2] * forward[2] + lastVel[3] * forward[3];
			if (x < 0.0f) {
				for (int i = 0; i < 4; i++) {
					lv[i] = lastVel[i] * -1.0f;
				}
			}
			x = fabsf(x);
			if (x < gc_f(0x3f7ef9db)) {   // 0.996
				float s = this->m_SpeedBlurTarget * fabsf(x);
				this->m_SpeedBlurTarget = s;
				if (s < this->m_SpeedBlurCurrent) {
					this->m_SpeedBlurCurrent = s;
				}
			}
			(this->m_piCurrentCamera).m_pPointer->Step();
		}
	}

done:
	// ~ThrillCamDisabler
	*bThrillCamOn = (*(unsigned char *)bThrillCamOn != 0) ? !disableThrillCam : false;
}

// 0x2a2700 GameCamera::camera_too_far_from_spool_centre
bool GameCamera::camera_too_far_from_spool_centre(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 centre_v2;
	// MAreal result;
	// uint128_t t2;
	// uint128_t t1;
	SpoolCentre *centre = ((SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager])->spoolManagerPrimarySpoolCentre().m_pPointer;
	MAv2 centre_v2 = centre->GetSpoolCentre();
	const float *p = AP_F4(pos.m_Vector);
	const float *c = (const float *)&centre_v2.m_Vector;
	// t2 = (centre.x, pos.y, centre.y, 1.0)
	float d[4] = {c[0] - p[0], p[1] - p[1], c[1] - p[2], 1.0f - p[3]};
	float result = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
	return 160.0f < result;
}

// 0x2a27c0 GameCamera::ExplosionEffect
void GameCamera::ExplosionEffect(bool Flash, struct MAv4 *position, float violence, bool rumble, float duration) {
	// locals in the PS2 build (incl. inlined callees):
	// float color;
	// float shakeTime;
	// float length;
	// MAreal result;
	// float whiteOutTime;
	// struct MAm4 cameraRotation;
	// uint128_t t1;
	// uint128_t t2;
	// float r;
	// float g;
	// float b;
	// float duration;
	// MAreal z;
	// MAreal y;
	// MAreal x;
	float color = 1.0f;
	float shakeTime = duration;
	float finalViolence = violence;
	if (position != nullptr) {
		const float *p = AP_F4(position->m_Vector);
		const float *camPos = gc_col(this->m_BlendedCameraMatrix, 3);
		float d[4];
		for (int i = 0; i < 4; i++) {
			d[i] = p[i] - camPos[i];
		}
		float length = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
		if (100.0f < length) {
			return;
		}
		if (length <= 10.0f) {
			shakeTime = 0.75f;
			finalViolence = color;
		} else {
			if (length < 50.0f) {
				color = (color - (length - 10.0f) * gc_f(0x3ccccccd)) * gc_f(0x3f4ccccd) + gc_f(0x3e4ccccd);   // 0.025, 0.8, 0.2
			} else {
				color = (color - (length - 50.0f) * gc_f(0x3ca3d70a)) * gc_f(0x3e4ccccd);   // 0.02, 0.2
			}
			finalViolence = color;
			shakeTime = finalViolence * 0.25f + 0.5f;
		}
	}
	(this->m_cameraExplosions).Initilize(shakeTime, finalViolence, 0.0f);
	if (Flash && g_ScriptScreenFadeCount <= 0) {
		if (position == nullptr) {
			color = 1.0f;
			alignas(wipe__crashwipe) unsigned char storage[sizeof(wipe__crashwipe)];
			wipe__crashwipe &wipe = *new (storage) wipe__crashwipe();
			wipe.m_scale = color;
			wipe.m_alpha = gc_f(0x3f333333);   // 0.7
			wipe.m_EffectTime = 0.0f;
			wipe.m_Speed = gc_f(0x3dcccccd);   // 0.1
			((CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager])->AddWipe(wipe, EAddWipe_Replace, true);
			if (color <= g_TutSimSpeed) {
				speed__SetMasterSpeedMultiplier(color);
			}
		} else {
			// only flash if the explosion is in front of the camera
			const float *p = AP_F4(position->m_Vector);
			const float *camPos = gc_col(this->m_BlendedCameraMatrix, 3);
			float dir[4];
			for (int i = 0; i < 4; i++) {
				dir[i] = p[i] - camPos[i];
			}
			float len2 = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] + dir[3] * dir[3];
			float q = 1.0f / sqrtf(len2);   // vrsqrt
			for (int i = 0; i < 4; i++) {
				dir[i] = dir[i] * q;
			}
			// cameraRotation = m_BlendedCameraMatrix with translation (0,0,0,w); view = cameraRotation * (0,0,-1,1)
			MAm4 cameraRotation = this->m_BlendedCameraMatrix;
			gc_col(cameraRotation, 3)[0] = 0.0f;
			gc_col(cameraRotation, 3)[1] = 0.0f;
			gc_col(cameraRotation, 3)[2] = 0.0f;
			float view[4];
			for (int r = 0; r < 4; r++) {
				view[r] = gc_col(cameraRotation, 0)[r] * 0.0f + gc_col(cameraRotation, 1)[r] * 0.0f + gc_col(cameraRotation, 2)[r] * -1.0f +
				          gc_col(cameraRotation, 3)[r] * 1.0f;
			}
			float result = dir[0] * view[0] + dir[1] * view[1] + dir[2] * view[2] + dir[3] * view[3];
			if (gc_f(0x3f4631f9) < result) {   // 0.7742
				alignas(wipe__fade_from_colour) unsigned char storage[sizeof(wipe__fade_from_colour)];
				wipe__fade_from_colour &wipe = *new (storage) wipe__fade_from_colour();
				const float colour[4] = {color, color, color, 1.0f};
				memcpy(&wipe.m_colour.m_Vector, colour, 16);
				wipe.m_duration = gc_f(0x3f4ccccd);   // 0.8
				wipe.m_bAdditive = true;
				((CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager])->AddWipe(wipe, EAddWipe_Replace, true);
			}
		}
	}
	if (rumble) {
		((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->SetShot(EPlayer1);
	}
}

// 0x2a2b30 GameCamera::ExplosionNodeEffect
void GameCamera::ExplosionNodeEffect(struct MAv4 *position, float violence, float duration, bool rumble) {
	// locals in the PS2 build (incl. inlined callees):
	// float shakeTime;
	// float finalViolence;
	// float length;
	// MAreal result;
	float shakeTime = duration;
	float finalViolence = violence;
	if (position != nullptr) {
		const float *p = AP_F4(position->m_Vector);
		const float *camPos = gc_col(this->m_BlendedCameraMatrix, 3);
		float d[4];
		for (int i = 0; i < 4; i++) {
			d[i] = p[i] - camPos[i];
		}
		float length = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
		if (100.0f < length) {
			return;
		}
		float scale;
		if (length <= 10.0f) {
			scale = 1.0f;
			shakeTime = 0.75f * duration;
		} else {
			if (length < 50.0f) {
				scale = (1.0f - (length - 10.0f) * gc_f(0x3ccccccd)) * gc_f(0x3f4ccccd) + gc_f(0x3e4ccccd);
			} else {
				scale = (1.0f - (length - 50.0f) * gc_f(0x3ca3d70a)) * gc_f(0x3e4ccccd);
			}
			shakeTime = (scale * 0.25f + 0.5f) * duration;
		}
		finalViolence = scale * violence;
	}
	(this->m_cameraExplosions).Initilize(shakeTime, finalViolence, 0.0f);
	if (rumble) {
		((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->SetShot(EPlayer1);
	}
}

// 0x2a2dc0 GameCamera::CreateInstance
struct GameCamera *GameCamera::CreateInstance() {
	if (_10GameCamera_m_GameCameraInstance == nullptr) {
		hamster__CreateCageObject(ECageType_Cameras, 0x10);
		// PS2 size 0x310; the PC object is larger
		void *mem = operator_new((unsigned int)sizeof(GameCamera), (char *)"z:/Projects/Driver4/Visuals/Camera/GameCamera.cpp", 0xb4);
		_10GameCamera_m_GameCameraInstance = new (mem) GameCamera();
	}
	return _10GameCamera_m_GameCameraInstance;
}

// 0x2a2e20 GameCamera::DestroyInstance
void GameCamera::DestroyInstance() {
	GameCamera *instance = _10GameCamera_m_GameCameraInstance;
	if (instance == nullptr) {
		return;
	}
	// deleting destructor (__in_chrg = 3)
	delete instance;
	hamster__DeleteCageObject(ECageType_Cameras);
	_10GameCamera_m_GameCameraInstance = nullptr;
}

// 0x2a2e60 GameCamera::GetInstance
struct GameCamera *GameCamera::GetInstance() {
	return _10GameCamera_m_GameCameraInstance;
}

// 0x2a2e70 GameCamera::GetCameraMatrix
struct MAm4 GameCamera::GetCameraMatrix() {
	return this->m_SafeMatrix;
}

// 0x2a2e98 GameCamera::GetCamera
struct CAutoPtr_ICamera_int_ GameCamera::GetCamera() {
	CAutoPtr_ICamera_int_ *selected = &this->m_piCurrentCamera;
	if ((this->m_piOverrideCamera).m_pPointer != nullptr) {
		selected = &this->m_piOverrideCamera;
	}
	return CAutoPtr_ICamera_int_{selected->m_pPointer};
}

// 0x2a2eb0 GameCamera::GetInterest
struct CAutoPtr_IMovingObject_int_ GameCamera::GetInterest() {
	return CAutoPtr_IMovingObject_int_{(this->m_piInterest).m_pPointer};
}

// 0x2a2eb8 GameCamera::GetOverrideCamera
struct CAutoPtr_ICamera_int_ GameCamera::GetOverrideCamera() {
	return CAutoPtr_ICamera_int_{(this->m_piOverrideCamera).m_pPointer};
}

// 0x2a2ec0 GameCamera::EnsureSafeMatrix
void GameCamera::EnsureSafeMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// bool safe;
	// int r;
	// int c;
	// MAint i;
	gc_ensure_safe(this);
}

// 0x2a2f40 GameCamera::ResetLODHint
void GameCamera::ResetLODHint() {
	ILodHint *previous = (this->m_piPreviousLodHint).m_pPointer;
	if (previous != nullptr) {
		previous->SetLodHint(this->m_ePreviousLodHint);
		(this->m_piPreviousLodHint).m_pPointer = nullptr;
	}
}

// 0x2a2f88 GameCamera::CrashEffect
void GameCamera::CrashEffect(bool Flash, float violence, float _scale, bool rumble) {
	// locals in the PS2 build (incl. inlined callees):
	// float _scale;
	(this->m_cameraExplosions).Initilize(gc_f(0x3ecccccd), violence, 0.0f);   // 0.4
	if (Flash) {
		alignas(wipe__crashwipe) unsigned char storage[sizeof(wipe__crashwipe)];
		wipe__crashwipe &wipe = *new (storage) wipe__crashwipe();
		wipe.m_scale = _scale;
		wipe.m_alpha = gc_f(0x3f333333);   // 0.7
		wipe.m_EffectTime = 0.0f;
		wipe.m_Speed = gc_f(0x3dcccccd);   // 0.1
		((CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager])->AddWipe(wipe, EAddWipe_Replace, true);
		if (1.0f <= g_TutSimSpeed) {
			speed__SetMasterSpeedMultiplier(1.0f);
		}
	}
	if (rumble) {
		((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->SetShot(EPlayer1);
	}
}

// 0x2a3090 GameCamera::SetIGCSFovMultiplier
void GameCamera::SetIGCSFovMultiplier(float value) {
	float previous = this->m_IGCSFovMultiplier;
	this->m_IGCSFovMultiplier = value;
	this->m_previousIGCSFovMultiplier = previous;
}
