// STATUS: NOT STARTED

#include "materials.h"

typedef struct {
	A_D alpha;
} EnvMapRegisters;

int envMapContrast;
float carRefractionIndex_g;
unsigned int envMapAlphaPower_g;
float envMapMinAlpha;
unsigned int envMapSunPower_g;
float envMapSkyColourRed;
float envMapSkyColourGreen;
float envMapSkyColourBlue;
static float envMapMovementScale_g = 0.003f;
static MAv4 prevCameraPosition_g;
static Texture dummyTextures_g[91];
static TextureReference dummyTextureReferences_g[91];
static Substance dummySubstances_g[91];
static SubstancePrivateData dummySubstancesPrivate_g[91];
static SubstanceReference dummySubstanceReferences_g[91];
static Material dummyMaterials_g[91];
static Texture movieFrameTexture_g;
static TextureReference movieFrameTextureReference_g;
static Substance movieFrameSubstance_g;
static SubstancePrivateData movieFrameSubstancePrivate_g;
static SubstanceReference movieFrameSubstanceReference_g;
static Material movieFrameMaterial_g;
static Texture shadowTexture_g;
static TextureReference shadowTextureReference_g;
static Substance shadowSubstance_g;
static SubstancePrivateData shadowSubstancePrivate_g;
static SubstanceReference shadowSubstanceReference_g;
static Material shadowMaterial_g;
static Texture envMapTexture_g[4];
static TexturePrivateData envMapTexturePrivate_g[4];
static unsigned char envMapImage_g[2][4096];
static EnvMapRegisters envMapRegisters[2];
static unsigned int envMapVramAddr[2];
static Texture fogClutTexture_g;
static TexturePrivateData fogClutTexturePrivate_g;
static unsigned char fogClutPixmap_g[1024];
uint8 *envMapPalettes[2];
uint8 *envMapImages[2];
unsigned int envMapSourceWidth[2];
unsigned int envMapSourceHeight[2];
static float envmapShift_g;

static void swizzlePAL8(unsigned int which, uint8 *palette, uint8 *image) {
	unsigned char originalPalette[1024];
	unsigned char originalImage[8192];
	unsigned int i;
	unsigned int i;
	unsigned int y;
	unsigned int x;
	unsigned int x;
	unsigned int y;
	unsigned int addr;
	unsigned int column;
	unsigned int block;
	unsigned int y4;
	unsigned int y3;
	unsigned int y2;
	unsigned int y1;
	unsigned int y0;
	unsigned int x5;
	unsigned int x4;
	unsigned int x3;
	unsigned int x2;
	unsigned int x1;
	unsigned int x0;
	unsigned int y;
	unsigned int x;
	unsigned int a;
	unsigned int x;
	unsigned int y;
	unsigned int addr;
	unsigned int column;
	unsigned int block;
	unsigned int y5;
	unsigned int y4;
	unsigned int y3;
	unsigned int y2;
	unsigned int y1;
	unsigned int y0;
	unsigned int x6;
	unsigned int x5;
	unsigned int x4;
	unsigned int x3;
	unsigned int x2;
	unsigned int x1;
	unsigned int x0;
}

static void swizzleMaterial(unsigned int which) {
	Material *material;
	unsigned int id;
	Substance *substance;
	Material *this;
	Texture *texture;
	Substance *this;
	Substance *this;
	Texture *this;
	Texture *this;
}

void initDummyMaterials() {
	unsigned int i;
	uint64 low;
	uint64 low;
}

void drawEnvMap(MAm4 &worldToCamera, MAv4 sunDirection) {
	uint8 *envMap_scratchpad;
	uint8 *envMapClut;
	uint8 *envMapClut_scratchpad;
	int whichSource;
	float oneOnFour;
	float threeOnFour;
	float tiny;
	MAm4 cameraToWorld;
	MAv4 cameraPosition;
	float scanY;
	uint8 *envMapImage_uncached;
	float sourceWidth;
	float sourceHeight;
	unsigned int sourceWidthI;
	unsigned int sourceHeightI;
	float halfSourceWidth;
	float halfSourceHeight;
	float shift;
	float twoOnEnvMapHeight;
	uint8 *pixel1;
	uint8 *pixel0;
	unsigned int y;
	unsigned int x;
	PS2Renderer *this;
	MAm4 *this;
	MAreal result;
	PS2Renderer *this;
	uint128_t t1;
	uint128_t t2;
	PS2Renderer *this;
	unsigned int row;
	float minX;
	unsigned int left;
	unsigned int right;
	float scanX;
	uint8 *pixel;
	uint8 *pixel2;
	float oneOnSix;
	float twoOnPi;
	unsigned int column;
	float x;
	float y;
	float r2;
	MAv4 reflectedWorld;
	uint128_t t1;
	uint128_t t2;
	float sunBrightness;
	float brightness2;
	float brightness4;
	float brightness5;
	float thetaWorld;
	float phiWorld;
	int xx;
	int yy;
	uint8 *source;
	float result;
	MAreal dummy;
	MAv4 *this;
	float y;
	float x;
	float oneOnFour;
	float threeOnFour;
	float tiny;
	float result;
	float abs_y;
	MAreal x;
	float r;
	float r;
	float x;
	float oneOnSix;
	MAreal x;
	MAreal x;
	MAv4 x;
	int8 *ptr;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

float power(float x, float e) {
	float result;
	int ei;
	MAreal x;
}

void reserveEnvMaps() {}

Material* getDummyMaterial(unsigned int bin) {}

Material* getMovieFrameMaterial() {}

Material* getShadowMaterial() {}

Texture* getEnvMapTexture(unsigned int which) {}

uint64 getEnvMapTEX0(unsigned int which) {
	int result;
}

uint64 getEnvMapPRIM() {}

unsigned int getEnvMapAddr(unsigned int which) {
	int result;
}

Texture* getFogClutTexture() {}

unsigned int getFogClutAddr() {}

uint8* getFogClutPixmap() {}

void showEnvMap(PS2Viewport *viewport) {}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_materials.cppHmaaaa() {}
