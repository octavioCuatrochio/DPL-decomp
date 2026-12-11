// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MUNGEDCLUT_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MUNGEDCLUT_H

struct PackedMAv4 {
private:
	uint32 colour_m;
	
public:
	PackedMAv4& operator=();
	PackedMAv4();
	PackedMAv4();
	void operator=();
	MAv4 operator MAv4();
	void setZero();
	bool approxEqual();
};

typedef struct {
	float damage;
	DmaEntry *mungerEntry;
	PackedMAv4 colour;
	PackedFloat weights[9];
	uint8 numSources;
} MungedClutInfo;

typedef struct {
	Substance *substance;
	uint16 vramAddress;
	uint16 numMungedCluts;
	MungedClutInfo clutInfo[12];
} MungedSubstanceInfo;

struct MungedCluts {
private:
	unsigned int numMungedSubstances_m;
	MungedSubstanceInfo substances_m[15];
	
public:
	MungedCluts& operator=();
	MungedCluts();
	MungedCluts();
	void init();
	DmaEntry* addMunger(DmaBuffer *buffer, unsigned int vramAddress, Substance *substance, MAv4 colour, float damage, unsigned int routineSet, bool *isNew);
private:
	float distance(MAv4 colourA, float damageA, MAv4 colourB, float damageB);
	MungedClutInfo* findEntry(Substance *substance, MAv4 colour, float damage, unsigned int *vramAddress, bool *fill);
};

extern float mungeWeights_g[8];


#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MUNGEDCLUT_H
