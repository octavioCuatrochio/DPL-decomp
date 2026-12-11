// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Menu/CMenuElement_Movie.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Movie.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ecac8 CMenuElement_Movie::Draw
void CMenuElement_Movie::Draw(struct CAutoPtr_IViewport_int_ piViewport, unsigned char unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMovieDetails movieDetails;
	// struct SSpriteInstance inst;
	// struct Sprite spr;
	SMovieDetails movieDetails;
	SSpriteInstance inst;
	Sprite spr;
	movieDetails.materialHandle.handle_m = 0xcccccccc;
	// PS2 asm: this[0..3] are m_BaseExpData top-left x/y and size x/y
	if (((CMenuMovie *)_7hamster_g_aSingletons[0x53])->GetMovieDetails(movieDetails)) {
		inst.sprites = &spr;
		spr.topLeftV = 1.0f / movieDetails.videoHeight;
		spr.sizeY = this->m_BaseExpData.fSizeY;
		spr.positionX = this->m_BaseExpData.fTopLeftX;
		spr.sizeX = this->m_BaseExpData.fSizeX;
		spr.positionY = this->m_BaseExpData.fTopLeftY;
		spr.bottomRightU = (movieDetails.videoWidth / movieDetails.textureWidth) * movieDetails.uFactor;
		inst.numSprites = 1;
		spr.bottomRightV = (movieDetails.videoHeight / movieDetails.textureHeight) * movieDetails.vFactor - spr.topLeftV;
		inst.materialID = movieDetails.materialHandle;
		inst.whichSubstance = 0;
		AP_F4(spr.colour.m_Vector)[0] = 1.0f;
		AP_F4(spr.colour.m_Vector)[1] = 1.0f;
		AP_F4(spr.colour.m_Vector)[2] = 1.0f;
		AP_F4(spr.colour.m_Vector)[3] = 1.0f;
		spr.topLeftU = 0.0f;
		((CPS2Viewport *)piViewport.m_pPointer)->AddSpriteInstance(&inst);
	}
}

// 0x1ecbe0 CMenuElement_Movie::~CMenuElement_Movie
CMenuElement_Movie::~CMenuElement_Movie() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  (((CMenuElement_Base *)this))->CMenuElement_Base::ReleaseEffectsMemory();

  return;
}

// 0x1ecc38 CMenuElement_Movie::Serialise
void CMenuElement_Movie::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	auto *pBuffer__p = &pBuffer;
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::Serialise(*(pBuffer__p), pDataSizes, pOwner);
  ((CMenuElement_Base *)((CMenuElement_Base *)this))->CMenuElement_Base::AllocateEffectsMemoryAndInit();
  return;
}

