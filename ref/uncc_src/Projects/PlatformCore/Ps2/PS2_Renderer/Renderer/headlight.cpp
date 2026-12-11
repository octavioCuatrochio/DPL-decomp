// STATUS: NOT STARTED

#include "headlight.h"

typedef struct {
	uint32 positionIndicesUnpack;
	unsigned char positionIndices[20][3];
	uint32 adjacentIndicesUnpack;
	unsigned char adjacentIndices[20][3];
	uint32 normalsUnpack;
	short int normals[20][3];
	uint32 positionsUnpack;
	short int positions[12][4];
	uint32 itop;
	uint32 mscnt;
	unsigned int pad[2];
} HeadLightConeGeometry;

typedef struct {
	HeadLightConeGeometry cone[1];
} HeadLightGeometry;

struct HeadLightModel : ShadowModel {
	HeadLightModel& operator=();
	HeadLightModel();
	HeadLightModel();
	void init();
	void setAngle(float angle, float length);
};

float coneTruncation_g = 0.25f;
float extraDisplacement_g = 6.5f;
float extraConeLength_g = 15.f;
float maxConeRadius = 32767.f;
float maxConeLength = 32767.f;
static HeadLightGeometry headLightGeometry_g;
static HeadLightModel headLightModels_g[5];
static unsigned int lastUsedTime_g[5];
static float angles_g[5];
static float lengths_g[5];

void HeadLightModel::init() {}

void initHeadLightGeometry() {
	unsigned int cone;
	float baseRadius;
	float topRadius;
	float baseLength;
	float topLength;
	unsigned int i;
	float angle;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	unsigned int i;
	float angle;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	unsigned int i;
	unsigned int i;
	unsigned int i;
	unsigned int i;
	unsigned int positionIndex0;
	unsigned int positionIndex1;
	unsigned int positionIndex2;
	MAv4 normal;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
}

ShadowModel* getHeadLightModel(float angle, float length) {
	unsigned int currentFrame;
	unsigned int earliestTime;
	unsigned int oldestModel;
	PS2Renderer *this;
	HeadLightModel *this;
	float angle;
	float length;
	unsigned int i;
	float xyScale;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void HeadLightModel::setAngle(float angle, float length) {
	unsigned int i;
	float xyScale;
}

float getHeadLightTruncationLength(float length) {}
