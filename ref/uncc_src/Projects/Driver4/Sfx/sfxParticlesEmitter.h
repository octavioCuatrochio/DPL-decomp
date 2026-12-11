// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXPARTICLESEMITTER_H
#define PROJECTS_DRIVER4_SFX_SFXPARTICLESEMITTER_H

typedef struct {
	float fX;
	float fY;
	float fZ;
} tParticlesVector;

enum tParticlesType {
	PARTICLES_SPRITE = 0,
	PARTICLES_LINE = 1
};

typedef struct {
	float fLifeEndTime;
} tParticle;

enum tParticlesEmitterType {
	PARTICLES_EMITTER_POINT = 0,
	PARTICLES_EMITTER_LINE = 1,
	PARTICLES_EMITTER_CIRCLE = 2,
	PARTICLES_EMITTER_QUAD = 3
};

typedef uint8 tParticlesColourType;

struct CParticlesEmitter {
private:
	CAutoPtr<IModelContainer,int> m_pModelContainer;
	SParticleGroup m_sParticleGroup;
	PI_MODEL_HANDLE m_hParticleModel;
	tParticle *m_pParticlePool;
	unsigned int m_uiParticlePoolIndex;
	tParticlesEmitterType m_tEmitterType;
	tParticlesVector m_vEmitterPosition[4];
	tParticlesVector m_vEmitterPositionVariation;
	float m_fEmitterDiameter;
	float m_fEmitterOrientation;
	tParticlesVector m_vEmitterAcceleration;
	float m_fEmitterYaw;
	float m_fEmitterYawVariation;
	float m_fEmitterPitch;
	float m_fEmitterPitchVariation;
	float m_fEmitterSpeed;
	float m_fEmitterSpeedVariation;
	tParticlesVector m_vEmitterVelocity;
	float m_fEmitterCurrentTime;
	float m_fEmitterGameTime;
	bool m_bEmitterIsEmitting;
	bool m_bEmitterIsMoving;
	bool m_bEmitterIsBeingMovedExternally;
	bool m_bEmitterIsFollowingAnotherEmitter;
	CParticlesEmitter *m_pEmitterToFollow;
	unsigned int m_uiParticlesMaximumNumber;
	unsigned int m_uiParticlesCurrentNumber;
	float m_fParticlesEmissionCounter;
	tParticlesType m_tParticlesType;
	tParticlesVector m_vParticlesAcceleration;
	float m_fParticlesYaw;
	float m_fParticlesYawVariation;
	float m_fParticlesPitch;
	float m_fParticlesPitchVariation;
	float m_fParticlesStartSpeed;
	float m_fParticlesStartSpeedVariation;
	float m_fParticlesEndSpeed;
	float m_fParticlesEndSpeedVariation;
	bool m_bParticlesEndSizeEqualStartSize;
	float m_fParticlesStartSizeX;
	float m_fParticlesStartSizeY;
	float m_fParticlesStartSizeVariationX;
	float m_fParticlesStartSizeVariationY;
	float m_fParticlesStartSizeVariationXY;
	float m_fParticlesEndSizeX;
	float m_fParticlesEndSizeY;
	float m_fParticlesEndSizeVariationX;
	float m_fParticlesEndSizeVariationY;
	float m_fParticlesEndSizeVariationXY;
	bool m_bParticlesEndColorEqualStartColor;
	tParticlesColourType m_fParticlesStartColorR;
	tParticlesColourType m_fParticlesStartColorG;
	tParticlesColourType m_fParticlesStartColorB;
	tParticlesColourType m_fParticlesStartColorA;
	tParticlesColourType m_fParticlesStartColorVariationR;
	tParticlesColourType m_fParticlesStartColorVariationG;
	tParticlesColourType m_fParticlesStartColorVariationB;
	tParticlesColourType m_fParticlesStartColorVariationRGB;
	tParticlesColourType m_fParticlesStartColorVariationA;
	tParticlesColourType m_fParticlesEndColorR;
	tParticlesColourType m_fParticlesEndColorG;
	tParticlesColourType m_fParticlesEndColorB;
	tParticlesColourType m_fParticlesEndColorA;
	tParticlesColourType m_fParticlesEndColorVariationR;
	tParticlesColourType m_fParticlesEndColorVariationG;
	tParticlesColourType m_fParticlesEndColorVariationB;
	tParticlesColourType m_fParticlesEndColorVariationRGB;
	tParticlesColourType m_fParticlesEndColorVariationA;
	tParticlesColourType m_fParticlesBrightnessR;
	tParticlesColourType m_fParticlesBrightnessG;
	tParticlesColourType m_fParticlesBrightnessB;
	tParticlesColourType m_fParticlesBrightnessRGB;
	float m_fParticlesEmittingRate;
	float m_fParticlesEmittingRateVariation;
	float m_fParticlesLife;
	float m_fParticlesLifeVariation;
	
public:
	CParticlesEmitter& operator=();
	CParticlesEmitter(CAutoPtr<IModelContainer,int> pModelContainer, PI_MATERIAL_HANDLE hTextureHandle, tParticlesType ParticlesType, unsigned int uiMaximumParticlesNumber);
	CParticlesEmitter();
	CParticlesEmitter(CParticlesEmitter*, int, void);
	tParticlesVector GetEmitterPosition();
	void SetEmitterType();
	void SetEmitterPosition();
	void SetEmitterPosition();
	void SetEmitterPosition();
	void SetEmitterPosition();
	void SetEmitterPosition();
	void SetEmitterPosition();
	void SetEmitterPositionVariation();
	void SetEmitterPositionVariation();
	void SetEmitterPositionVariation();
	void SetEmitterDiameter();
	void SetEmitterOrientation();
	void SetEmitterAcceleration();
	void SetEmitterYaw();
	void SetEmitterYawVariation();
	void SetEmitterPitch();
	void SetEmitterPitchVariation();
	void SetEmitterSpeed();
	void SetEmitterSpeedVariation();
	void InitMovementParameters();
	void StartEmittingParticles();
	void StopEmittingParticles();
	void StartMovingEmitter();
	void StopMovingEmitter();
	void EmitterPositionWillBeUpdatedExternally();
	void EmitterPositionWillNotBeUpdatedExternally();
	void FollowEmitter();
	void StopFollowingEmitter();
	void BounceEmitter();
	void SetParticlesAcceleration();
	void SetParticlesYaw();
	void SetParticlesYawVariation();
	void SetParticlesPitch();
	void SetParticlesPitchVariation();
	void SetParticlesStartSpeed();
	void SetParticlesStartSpeedVariation();
	void SetParticlesEndSpeed();
	void SetParticlesEndSpeedVariation();
	void SetParticlesEndSizeEqualStartSize();
	void SetParticlesStartSizeX();
	void SetParticlesStartSizeY();
	void SetParticlesStartSizeVariationX();
	void SetParticlesStartSizeVariationY();
	void SetParticlesStartSizeVariationXY();
	void SetParticlesEndSizeX();
	void SetParticlesEndSizeY();
	void SetParticlesEndSizeVariationX();
	void SetParticlesEndSizeVariationY();
	void SetParticlesEndSizeVariationXY();
	void SetParticlesLineLenght();
	void SetParticlesLineLenghtVariation();
	void SetParticlesStartColorR();
	void SetParticlesStartColorG();
	void SetParticlesStartColorB();
	void SetParticlesStartColorA();
	void SetParticlesStartColorVariationR();
	void SetParticlesStartColorVariationG();
	void SetParticlesStartColorVariationB();
	void SetParticlesStartColorVariationRGB();
	void SetParticlesStartColorVariationA();
	void SetParticlesEndColorR();
	void SetParticlesEndColorG();
	void SetParticlesEndColorB();
	void SetParticlesEndColorA();
	void SetParticlesEndColorVariationR();
	void SetParticlesEndColorVariationG();
	void SetParticlesEndColorVariationB();
	void SetParticlesEndColorVariationRGB();
	void SetParticlesEndColorVariationA();
	void SetParticlesEndColorEqualStartColor();
	void SetParticlesBrightnessR();
	void SetParticlesBrightnessG();
	void SetParticlesBrightnessB();
	void SetParticlesBrightnessRGB();
	void SetParticlesEmitsPerFrame();
	void SetParticlesEmitsPerFrameVariation();
	void SetParticlesLife();
	void SetParticlesLifeVariation();
	void SetVelocity();
	void EmitParticles();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction, uint &uiSubstance);
	void Reset();
	unsigned int GetActiveParticleNumber();
	void CheckParametersValidity();
};

struct SLineParticle {
	MAv4 initialPosition;
	MAv4 initialVelocity;
	MAv4 initialAcceleration;
	MAv4 startingColour;
	MAv4 endingColour;
	float startingLife;
	float endingLife;
	float length;
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CParticlesEmitter::~CParticlesEmitter(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXPARTICLESEMITTER_H
