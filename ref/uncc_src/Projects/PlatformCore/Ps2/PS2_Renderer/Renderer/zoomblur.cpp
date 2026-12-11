// STATUS: NOT STARTED

#include "zoomblur.h"

typedef struct {
	uint64 rgba;
	uint64 uv;
	uint64 xyz;
} ZoomStripVertex;

typedef struct {
	uint128 primTag;
	A_D prim;
	uint128 tag;
	ZoomStripVertex vertices[22];
} ZoomStrip;

struct ZoomBlurPacket : GifPacket {
private:
	A_D scissor1;
	A_D colclamp;
	A_D xyoffset;
	A_D dthe;
	A_D tex1;
	struct {
		A_D frame;
		A_D zbuf;
		A_D test;
		A_D tex0;
		A_D clamp;
		A_D texflush;
		A_D prim;
		uint128 spriteTag;
		PackedUncolouredTexturedSpriteRegs sprite[20];
	} copy;
	uint128 afterCopyTag;
	A_D test;
	A_D zbuf;
	struct {
		A_D frame;
		A_D tex0;
		A_D clamp;
		A_D rgba;
		struct {
			uint128 tag;
			A_D texflush;
			A_D alpha;
			A_D prim;
			uint128 spriteTag;
			PackedUncolouredTexturedSpriteRegs sprite[10];
		} zoomPass[10];
	} zoom;
	struct {
		uint128 tag;
		A_D frame;
		A_D alpha;
		A_D tex0;
		A_D clamp;
		A_D texflush;
		ZoomStrip strips[20];
	} apply;
	uint128 afterApplyTag;
	A_D clampRestore;
	A_D frameRestore;
	A_D zbufRestore;
	A_D xyoffsetRestore;
	
public:
	ZoomBlurPacket& operator=();
	ZoomBlurPacket();
	ZoomBlurPacket();
	void init(Rect screenRect);
	void update(Rect screenRect, float amount);
};

static float zoomFade_g = 0.9f;
static float zoomSpeed_g = 0.03f;
static bool zoomBlurVisible_g = false;
static ZoomBlurPacket zoomBlurPacket_g;

void ZoomBlurPacket::init(Rect screenRect) {
	int bufferWidth;
	int bufferHeight;
	int buffer0Addr;
	int buffer1Addr;
	float passAmount;
	float totalZoom;
	float amount;
	uint64 tag;
	uint64 low;
	uint64 low;
	int widthInPixels;
	int result;
	int heightInPixels;
	int result;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int i;
	int u;
	int v;
	int u;
	int v;
	uint64 tag;
	uint64 low;
	uint64 low;
	unsigned int i;
	unsigned int p;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int i;
	float blockWidth;
	int x1;
	int y1;
	int x2;
	int dx1;
	int dx2;
	int dy1;
	int dy2;
	int u;
	int v;
	int x;
	int y;
	int u;
	int v;
	int x;
	uint64 tag;
	uint64 low;
	uint64 low;
	unsigned int x;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int y;
	unsigned int dx;
	float blockWidth;
	float blockHeight;
	int x1;
	int y1;
	float dblockWidth;
	float dblockHeight;
	int dx1;
	int dy1;
	int u;
	int v;
	int x;
	int y;
	uint64 tag;
	uint64 low;
}

void ZoomBlurPacket::update(Rect screenRect, float amount) {
	int bufferWidth;
	int bufferHeight;
	float blockWidth;
	float blockHeight;
	float noZoomRadius;
	float noZoomShape;
	MAv4 colour;
	float scaledWidth;
	float scaledHeight;
	float xxbase;
	PS2Renderer *this;
	MAreal x;
	unsigned int x;
	float yy;
	unsigned int y;
	float xx;
	unsigned int dx;
	float radius;
}

void updateZoomBlur(unsigned int which, Rect &screenRect, MAm4 &worldToCamera, MAv4 cameraVelocity) {
	MAm4 cameraToWorld;
	MAv4 viewDirection;
	float amount;
	MAm4 *this;
	PS2Renderer *this;
	MAreal result;
}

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

void initZoomBlur(unsigned int which, Rect &screenRect) {}

GifPacket* getZoomBlurPacket(unsigned int which) {}

unsigned int getZoomBlurPacketSize() {}

bool zoomBlurVisible(unsigned int which) {}
