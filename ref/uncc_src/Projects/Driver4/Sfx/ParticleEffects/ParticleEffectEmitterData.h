// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTEMITTERDATA_H
#define PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTEMITTERDATA_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Type {
	PointEmitter = 0,
	LineEmitter = 1,
	CircleEmitter = 2,
	QuadEmitter = 3
};

struct SEmitterData {
	int nFrames;
	int nMaterialID;
	Type eEmitterType;
	int nFlags;
	float fEmissionRate;
	float fEmissionRateVar;
	float fEmitterPosX1;
	float fEmitterPosY1;
	float fEmitterPosZ1;
	float fEmitterPosX2;
	float fEmitterPosY2;
	float fEmitterPosZ2;
	float fEmitterPosX3;
	float fEmitterPosY3;
	float fEmitterPosZ3;
	float fEmitterPosX4;
	float fEmitterPosY4;
	float fEmitterPosZ4;
	float fEmitterLifeTime;
	float fEmitterAccelerationX;
	float fEmitterAccelerationY;
	float fEmitterAccelerationZ;
	float fEmitterYaw;
	float fEmitterYawVariation;
	float fEmitterPitch;
	float fEmitterPitchVariation;
	float fEmitterSpeed;
	float fEmitterSpeedVariation;
	float fEmitterRadius;
	float fEmitterOrientationRoll;
	float fEmitterOrientationPitch;
	float fParticleLifetime;
	float fParticleLifetimeVar;
	float fParticleAccelerationX;
	float fParticleAccelerationY;
	float fParticleAccelerationZ;
	float fParticleYaw;
	float fParticleYawVariation;
	float fParticlePitch;
	float fParticlePitchVariation;
	float fParticleStartSpeed;
	float fParticleStartSpeedVar;
	float fParticleEndSpeed;
	float fParticleEndSpeedVar;
	float fParticleStartSizeX;
	float fParticleStartSizeXVar;
	float fParticleStartSizeY;
	float fParticleStartSizeYVar;
	float fParticleEndSizeX;
	float fParticleEndSizeXVar;
	float fParticleEndSizeY;
	float fParticleEndSizeYVar;
	float fParticleStartColourR;
	float fParticleStartColourRVar;
	float fParticleStartColourG;
	float fParticleStartColourGVar;
	float fParticleStartColourB;
	float fParticleStartColourBVar;
	float fParticleStartColourA;
	float fParticleStartColourAVar;
	float fParticleEndColourR;
	float fParticleEndColourRVar;
	float fParticleEndColourG;
	float fParticleEndColourGVar;
	float fParticleEndColourB;
	float fParticleEndColourBVar;
	float fParticleEndColourA;
	float fParticleEndColourAVar;
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Type {
	ChangeProperty = 0,
	Loop = 1
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Type {
	ParticleAccelerationX = 33,
	ParticleAccelerationY = 34,
	ParticleAccelerationZ = 35,
	ParticleLife = 31,
	ParticleLifeVar = 32,
	ParticleYaw = 36,
	ParticlePitch = 38,
	ParticleYawVar = 37,
	ParticlePitchVar = 39,
	ParticleStartSpeed = 40,
	ParticleStartSpeedVar = 41,
	ParticleEndSpeed = 42,
	ParticleEndSpeedVar = 43,
	ParticleStartColourR = 52,
	ParticleStartColourG = 54,
	ParticleStartColourB = 56,
	ParticleStartAlpha = 58,
	ParticleEndColourR = 60,
	ParticleEndColourG = 62,
	ParticleEndColourB = 64,
	ParticleEndAlpha = 66,
	ParticleStartRedVar = 53,
	ParticleStartGreenVar = 55,
	ParticleStartBlueVar = 57,
	ParticleEndRedVar = 61,
	ParticleEndGreenVar = 63,
	ParticleEndBlueVar = 65,
	ParticleStartSizeX = 44,
	ParticleStartSizeY = 46,
	ParticleStartSizeXVar = 45,
	ParticleStartSizeYVar = 47,
	ParticleEndSizeX = 48,
	ParticleEndSizeY = 50,
	ParticleEndSizeXVar = 49,
	ParticleEndSizeYVar = 51,
	ParticleEmissionRate = 4,
	ParticleEmissionRateVar = 5
};

struct SParticleFrame {
	float fTimeIndex;
	Type eActionType;
	Type ePropertyType;
	float fNewVal;
};

struct fixed_vector<ParticleEffectData::SParticleFrame *,10,ri::fuz_container_failure_policy> {
private:
	a4 m_array[10];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<ParticleEffectData::SParticleFrame *,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SParticleFrame*& at();
	SParticleFrame*& at();
	SParticleFrame*& operator[]();
	SParticleFrame*& operator[]();
	SParticleFrame** begin();
	SParticleFrame** begin();
	SParticleFrame** end();
	SParticleFrame** end();
	reverse_iterator<ParticleEffectData::SParticleFrame **> rbegin();
	reverse_iterator<ParticleEffectData::SParticleFrame *const *> rbegin();
	reverse_iterator<ParticleEffectData::SParticleFrame **> rend();
	reverse_iterator<ParticleEffectData::SParticleFrame *const *> rend();
	SParticleFrame*& front();
	SParticleFrame*& front();
	SParticleFrame*& back();
	SParticleFrame*& back();
	void push_back();
	void pop_back();
	fixed_vector<ParticleEffectData::SParticleFrame *,10,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SParticleFrame** erase();
	SParticleFrame** erase();
	void clear();
	SParticleFrame** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SParticleFrame** typed_array();
	SParticleFrame** typed_array();
	SParticleFrame** indexed_pointer();
	SParticleFrame** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CEmitterData {
private:
	SEmitterData *m_pEmitterData;
	uint m_uiMaxNumParticlesFromEmitter;
	fixed_vector<ParticleEffectData::SParticleFrame *,10,ri::fuz_container_failure_policy> m_pFrames;
	
public:
	CEmitterData& operator=();
	CEmitterData(SEmitterData *pData);
	CEmitterData();
	CEmitterData(CEmitterData*, int, void);
	SEmitterData* GetData();
	uint32_t GetMaxNumParticles();
	SParticleFrame* GetFrame(uint32_t uiFrameNum);
	uint32_t GetNumFrames();
private:
	void ReadData(SEmitterData *pData);
	void ConvertData();
};

extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CEmitterData::~CEmitterData(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_PARTICLEEFFECTS_PARTICLEEFFECTEMITTERDATA_H
