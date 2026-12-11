// STATUS: PARTIAL all 37 functions written (drawIfReady: COP0 Count read as 0, see rnCycleCount); blocked on tester gaps with __builtin_new pointers
// note (retest 2026-12-11, ticked per policy): __builtin_new result pointers not mapped back / PC sizes (initialise, createRuntimeModelContainer, createParticleModelContainer); dmaIsFull 1/80 garbage dmaBuffer
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/renderer.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/renderer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// cvt.w.s: truncate toward zero, saturate out of range
static int32_t rnCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// mfc0 $9 (COP0 Count, the EE cycle counter): no PC equivalent; it only feeds the cpuSpeed_m statistic
static unsigned int rnCycleCount() {
	return 0;
}

// 0x3186e0 PS2Renderer::PS2Renderer
PS2Renderer::PS2Renderer() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
  PS2Viewport **ppPVar1;
  uint i;
  
  prevScreenRect_g.x0 = 0;
  prevScreenRect_g.y1 = 0;
  prevScreenRect_g.y0 = 0;
  prevScreenRect_g.x1 = 0;
  this->building_m = nullptr;
  this->drawing_m = nullptr;
  this->displayLists_m[0] = nullptr;
  this->displayLists_m[1] = nullptr;
  this->displayListDmaStorage_m[0] = nullptr;
  this->displayListDmaStorage_m[1] = nullptr;
  initModelContainers();
  i = 0;
  ppPVar1 = this->viewports_m;
  do {
    *ppPVar1 = nullptr;
    i = i + 1;
    ppPVar1 = ppPVar1 + 1;
  } while (i < 8);
  this->currentViewport_m = nullptr;
  this->lightGlowParametersChanged_m = true;
  this->zShotBuffer_m = 0;
  this->rendererMode_m = RM_NORMAL;
  this->drawingEnabled_m = 0;
  this->capturingNextFrame_m = false;
  this->capturingRenderTarget_m = false;
  this->captureFinished_m = false;
  initPixmapLoadSetupCommons();
  this->shadowEnvMaps_m = true;
  initRendererMalloc();
  initExtraRegisters();
}

// 0x318798 PS2Renderer::setDisplayMode
void PS2Renderer::setDisplayMode() {
  RendererDisplayMode newDisplayMode_m2;
  PS2Viewport **ppPVar2;
  PS2Viewport **ppPVar3;
  
  this->displayModeChanged_m = true;
  newDisplayMode_m2 = this->newDisplayMode_m;
  this->displayMode_m = newDisplayMode_m2;
  if (newDisplayMode_m2 == DM_PAL) {
    displayWidth_g = 0x280;
    displayHeight_g = 0x200;
    screenWidth_g = 0x280;
    screenHeight_g = 0x200;
    this->pal_m = true;
  }
  else {
    if ((int)newDisplayMode_m2 < 2) {
      if (newDisplayMode_m2 != DM_NTSC) goto LAB_00318860;
      screenHeight_g = 0x1c0;
    }
    else {
      if (newDisplayMode_m2 != DM_480P) goto LAB_00318860;
      screenHeight_g = 0x1e0;
    }
    displayWidth_g = 0x280;
    screenWidth_g = 0x280;
    displayHeight_g = screenHeight_g;
    this->pal_m = false;
  }
LAB_00318860:
  ppPVar2 = this->viewports_m;
  initGS(this);
  initShadows();
  initFiddleZ();
  ppPVar3 = ppPVar2;
  do {
    ppPVar2 = ppPVar2 + 1;
    if (*ppPVar3 != nullptr) {
      ((PS2Viewport *)(*ppPVar3))->displayModeChanged();
    }
    ppPVar3 = ppPVar3 + 1;
  } while (ppPVar2 < this->viewports_m + 2);
  reserveEnvMaps();
  return;
}

// 0x3188b8 PS2Renderer::initialise
PI_RESULT PS2Renderer::initialise(RendererDisplayMode displayMode) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 fbrst;
	// unsigned int i;
	installLibraryPatches();
	installPureVirtualHandler();
	renderer_g = this;
	initPackageManager(this);
	initDummyMaterials();
	newDisplayMode_m = displayMode;
	setDisplayMode();
	initRealBinNumbers();
	initDisplayListInterrupts(this);
	initMoodSettings();
	initHeadLightGeometry();
	displayListDmaStorage_m[0] = (u_long128 *)HeapBigMemAlign(rendererMemory_g, 0x80, 0x60400);
	displayListDmaStorage_m[1] = (u_long128 *)HeapBigMemAlign(rendererMemory_g, 0x80, 0x60400);
	for (int i = 0; i < 2; i++) {
		// PS2: __builtin_new(0x2d90) then the member constructors (MovieFrame, GeometryChain)
		struct DisplayList *list = (struct DisplayList *)__builtin_new((unsigned int)sizeof(struct DisplayList));
		new (&list->textureChains_m.movieFrame_m) MovieFrame();
		new (&list->geometryChain_m) GeometryChain();
		displayLists_m[i] = list;
	}
	drawing_m = displayLists_m[1];
	building_m = displayLists_m[0];
	displayLists_m[0]->initDisplayList(this, displayListDmaStorage_m[0], 0x6040);
	displayLists_m[1]->initDisplayList(this, displayListDmaStorage_m[1], 0x6040);
	for (unsigned int i = 0; i < 8; i++) viewports_m[i] = nullptr;
	vsyncCounter_m = 0;
	movieFrame_m = 0xc;
	movieMode_m = false;
	lastStartFrame_m = vsyncCounter_m;
	frameNumber_m = 0;
	screenshotFrameNumber_m = 0;
	useNightEnvMap_m = false;
	setGameTime_m = -1.0f;
	screenShotPending_m = false;
	screenShotReady_m = false;
	zShotPending_m = false;
	zShotReady_m = false;
	maxDMAUsed_m = 0;
	currentViewport_m = nullptr;
	capturingNextFrame_m = false;
	capturingRenderTarget_m = false;
	captureFinished_m = false;
	gameTime_m = 0.0f;
	return 0;
}

// 0x318a70 PS2Renderer::drawIfReady
bool PS2Renderer::drawIfReady(MovieCallback movieCallback, void *movieCallbackData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 endTime;
	// unsigned int i;
	// struct GifPacket *lightingPacket;
	// float totalTime;
	// int a;
	// int result;
	// struct FogParameters fogParameters;
	// int viewportWidth;
	// int viewportHeight;
	// int viewportXPosition;
	// int viewportYPosition;
	// struct Rect screenRect;
	// struct GifPacket *zoomBlurPacket;
	// struct GifPacket *glowPacket;
	// unsigned int glowPacketSize;
	// struct GifPacket *trippyPacket;
	// struct DisplayList *displayList;
	// struct PS2Viewport *viewport;
	if (inDrawIfReady) __builtin_trap(); // PS2: break
	inDrawIfReady = true;
	if (setGameTime_m == -1.0f) {
		float vsyncs = (float)vsyncCounter_m;
		if (displayMode_m == DM_NTSC || displayMode_m == DM_480P) gameTime_m = vsyncs * 0.016666668f;
		else gameTime_m = vsyncs * 0.02f;
	} else {
		gameTime_m = setGameTime_m;
	}
	currentColour = (currentColour + 1) % 0x3f;
	if (stallIfNotReady_g) {
		while (!drawing_m->finished()) {
		}
	}
	if (!drawing_m->finished()) {
		inDrawIfReady = false;
		return false;
	}
	trapWriters();
	if (displayMode_m != newDisplayMode_m) setDisplayMode();
	if (drawingEnabled_m != 0) drawingEnabled_m = drawingEnabled_m - 1;
	unsigned int startCount = rnCycleCount();
	callModelContainerCallbacks();
	struct DisplayList *built = building_m;
	struct DisplayList *drawn = drawing_m;
	int used = (int)((uint8 *)built->dmaBuffer_m.firstEmpty - (uint8 *)built->dmaBuffer_m.bufferStart);
	drawing_m = built;
	maxDMAUsed_m = (unsigned int)((int)maxDMAUsed_m > used ? (int)maxDMAUsed_m : used); // pmaxw
	building_m = drawn;
	building_g = drawn;
	built->numFrames_m = movieMode_m ? 1 : 2;
	initShadows();
	struct PS2Viewport *mainViewport = viewports_m[1];
	if (mainViewport != nullptr && !movieFrameAdded_m) {
		unsigned int width = (unsigned int)rnCvtW(mainViewport->width_m * (float)screenWidth_g);
		if (width == screenWidth_g) {
			unsigned int height = (unsigned int)rnCvtW(viewports_m[1]->height_m * (float)screenHeight_g);
			struct Rect screenRect;
			screenRect.x0 = (unsigned int)rnCvtW(viewports_m[1]->xPosition_m * (float)screenWidth_g);
			screenRect.y0 = (unsigned int)rnCvtW(viewports_m[1]->yPosition_m * (float)screenHeight_g);
			screenRect.x1 = screenRect.x0 + width;
			screenRect.y1 = screenRect.y0 + height;
			if (prevScreenRect_g.x0 != screenRect.x0 || prevScreenRect_g.y0 != screenRect.y0
				|| prevScreenRect_g.x1 != screenRect.x1 || prevScreenRect_g.y1 != screenRect.y1) {
				initZoomBlur(1, screenRect);
				prevScreenRect_g = screenRect;
			}
			struct FogParameters fogParameters;
			fogParameters.colour = viewports_m[1]->fogColour_m;
			fogParameters.nearDistance = viewports_m[1]->getFogNearDistance();
			fogParameters.farDistance = viewports_m[1]->getFogFarDistance();
			struct PS2Viewport *viewport = viewports_m[1];
			fogParameters.nearValue = (unsigned int)rnCvtW(viewport->fogNearValue_m);
			fogParameters.gamma = 0.7f;
			fogParameters.farValue = (unsigned int)rnCvtW(viewport->fogFarValue_m);
			fogParameters.screenRect = screenRect;
			if (viewport->fogParametersChanged_m || displayModeChanged_m) {
				initFog(1, fogParameters);
				viewports_m[1]->fogParametersChanged_m = false;
			}
			if (fogParameters.farValue != 0) drawing_m->addGifPacket(getFogPacket(1), nullptr, 0x28, 0);
			updateSpecular(viewports_m[1], 1, moodSettings_m.shinyRoadColour, moodSettings_m.shinyRoadIntensity);
			addSpecularPacket(1, drawing_m);
			float motionBlur = viewports_m[1]->motionBlur_m;
			if (0.0f < motionBlur) {
				initMotionBlur(1, screenRect, motionBlur);
				drawing_m->addGifPacket(getMotionBlurPacket(1), nullptr, 0x59, 0);
			}
			updateZoomBlur(1, screenRect, viewports_m[1]->worldToCamera_m, moodSettings_m.zoomCameraVelocity);
			if (zoomBlurVisible(1)) {
				struct GifPacket *packet = getZoomBlurPacket(1);
				unsigned int size = getZoomBlurPacketSize();
				drawing_m->addGifPacket(packet, nullptr, 0x33, size);
			}
			if (moodSettings_m.enableLightGlow) {
				initFullScreenGlow(1, screenRect, moodSettings_m.lightGlowIntensity);
				struct GifPacket *packet = getFullScreenGlowPacket(1);
				unsigned int size = getGlowPacketSize();
				if (moodSettings_m.nightLightGlow) drawing_m->addGifPacket(packet, nullptr, 0x58, size);
				else drawing_m->addGifPacket(packet, nullptr, 0x2e, size);
			}
			float tripotron = moodSettings_m.tripotron;
			if (0.01f < tripotron) {
				initTrippy(screenRect, tripotron);
				struct GifPacket *packet = getTrippyPacket();
				unsigned int size = getTrippyPacketSize();
				drawing_m->addGifPacket(packet, nullptr, 0x33, size);
			}
		}
	}
	drawing_m->addRoutineSetPackets();
	if (!movieFrameAdded_m) drawing_m->addFogTextures();
	drawing_m->addEnvMapTextures();
	reinitGS();
	drawing_m->addGifPacket(getPreLightingPacket(), nullptr, 7, 0);
	if (!movieFrameAdded_m) {
		drawing_m->addGifPacket(getPreShadowPacket(), nullptr, 0x23, 0);
		drawing_m->addGifPacket(getShadowApplyPacket(), nullptr, 0x25, 0);
		drawing_m->addGifPacket(getShadowBiasPacket(), nullptr, 0x24, 0);
		drawing_m->addGifPacket(getFiddleZ(), nullptr, 0x28, 0);
	}
	struct GifPacket *lighting = getLightingPacket();
	if (moodSettings_m.enableHeadLights) drawing_m->addGifPacket(lighting, nullptr, 0x23, 0);
	else drawing_m->addGifPacket(lighting, nullptr, 0x26, 0);
	struct DisplayList *list = drawing_m;
	movieFrameAdded_m = false;
	dmaUsed_m = (unsigned int)((uint8 *)list->dmaBuffer_m.firstEmpty - (uint8 *)list->dmaBuffer_m.bufferStart);
	list->startDrawing();
	building_m->resetDisplayList();
	if (capturingNextFrame_m) {
		building_m->captureNextFrame();
		capturingNextFrame_m = false;
	}
	for (unsigned int i = 0; i < 8; i++)
		if (viewports_m[i] != nullptr) viewports_m[i]->displayList_m = building_m;
	if (movieMode_m && movieCallback != nullptr) {
		if (movieFrame_m >= 0xc) {
			movieInstance_m.frameData = nullptr;
			movieCallback(movieCallbackData);
			movieFrame_m = movieFrame_m - 0xc;
		}
		if (movieInstance_m.frameData != nullptr) building_m->textureChains_m.setMovieFrame(&movieInstance_m);
		movieFrame_m = movieFrame_m + (pal_m ? 6 : 5);
	}
	clearVisibilityCache();
	building_m->geometryChain_m.resetViewportFrameData();
	if (viewports_m[0] != nullptr) {
		currentViewport_m = viewports_m[0];
		currentViewport_m->displayList_m = building_m;
		currentViewport_m->brightness_m = 1.0f;
		building_m->currentViewport_m = currentViewport_m;
		inViewportDraw_g = true;
		instrumentFunctionsEnabled_g = true;
		currentViewport_g = currentViewport_m;
		currentViewport_m->Render();
		inViewportDraw_g = false;
		instrumentFunctionsEnabled_g = false;
	}
	for (int i = 7; i != 0; i--) {
		struct PS2Viewport *viewport = viewports_m[i];
		if (viewport == nullptr) continue;
		currentViewport_m = viewport;
		currentViewport_m->displayList_m = building_m;
		currentViewport_m->brightness_m = 1.0f;
		building_m->currentViewport_m = currentViewport_m;
		instrumentFunctionsEnabled_g = true;
		inViewportDraw_g = true;
		currentViewport_g = currentViewport_m;
		currentViewport_m->Render();
		inViewportDraw_g = false;
		instrumentFunctionsEnabled_g = false;
		if (i == 1) showEnvMap(currentViewport_m);
	}
	maxTestedDma_g = 0;
	float total = 0.0f;
	for (int i = 0x1d; i != 0; i--) {
		total = total + (float)lastFrameTimes[i - 1];
		lastFrameTimes[i] = lastFrameTimes[i - 1];
	}
	lastFrameTimes[0] = vsyncCounter_m - lastStartFrame_m;
	total = total + (float)(vsyncCounter_m - lastStartFrame_m);
	currentFrameRate_m = total * 0.033333335f;
	building_m->geometryChain_m.addFrameData();
	unsigned int frame = frameNumber_m;
	screenshotFrameNumber_m = screenshotFrameNumber_m + 1;
	frameNumber_m = frame + 1;
	if (((frame + 1) & 0xff) == 0xff) {
		frameNumber_m = frame + 2;
		resetLastFrame();
		lastFrameReset_g = true;
	} else {
		lastFrameReset_g = false;
	}
	cpuSpeed_m = (float)(rnCycleCount() - startCount) * 1.9999999e-07f;
	inDrawIfReady = false;
	displayModeChanged_m = false;
	lastStartFrame_m = vsyncCounter_m;
	return true;
}

// 0x319630 PS2Renderer::setMood
void PS2Renderer::setMood(EPS2_RendererMood mood_id, void *pData) {
	// locals in the PS2 build (incl. inlined callees):
	// bool foundHeadLights;
	bool headlights = false;
	switch (mood_id) {
	case PS2Mood_DisplayMode:
		memcpy(&newDisplayMode_m, pData, 4);
		break;
	case PS2Mood_ScreenOffsetX:
		memcpy(&moodSettings_m.xOffset, pData, 4);
		break;
	case PS2Mood_ScreenOffsetY:
		memcpy(&moodSettings_m.yOffset, pData, 4);
		break;
	case PS2Mood_EmissiveAmount:
		memcpy(&moodSettings_m.emissiveAmount, pData, 4);
		break;
	case PS2Mood_Headlights:
		headlights = true;
		memcpy(&moodSettings_m.enableHeadLights, pData, 1);
		break;
	case PS2Mood_HeadlightIntensity:
		memcpy(&moodSettings_m.headLightIntensity, pData, 4);
		break;
	case PS2Mood_CarSpecularColour:
		memcpy(&moodSettings_m.carSpecularColour, pData, 16);
		break;
	case PS2Mood_CarSpecularIntensity:
		memcpy(&moodSettings_m.carSpecularIntensityToSun, pData, 4);
		break;
	case PS2Mood_CarSpecularIntensityAwaySun:
		memcpy(&moodSettings_m.carSpecularIntensityAwaySun, pData, 4);
		break;
	case PS2Mood_ShinyRoadTint:
		memcpy(&moodSettings_m.shinyRoadColour, pData, 16);
		break;
	case PS2Mood_ShinyRoadIntensity:
		memcpy(&moodSettings_m.shinyRoadIntensity, pData, 4);
		break;
	case PS2Mood_EnableLightGlow:
		memcpy(&moodSettings_m.enableLightGlow, pData, 1);
		break;
	case PS2Mood_LightGlowIntensity:
		memcpy(&moodSettings_m.lightGlowIntensity, pData, 4);
		break;
	case PS2Mood_NightLightGlow:
		memcpy(&moodSettings_m.nightLightGlow, pData, 1);
		break;
	case PS2Mood_TreeRange:
		memcpy(&moodSettings_m.treeRange, pData, 4);
		break;
	case PS2Mood_TreeOffset:
		memcpy(&moodSettings_m.treeOffset, pData, 4);
		break;
	case PS2Mood_TreeColourVariation:
		memcpy(&moodSettings_m.treeColourVariation, pData, 4);
		break;
	case PS2Mood_TreeBrightnessVariation:
		memcpy(&moodSettings_m.treeBrightnessVariation, pData, 4);
		break;
	case PS2Mood_ZoomRadius:
		memcpy(&moodSettings_m.noZoomRadius, pData, 4);
		break;
	case PS2Mood_ZoomShape:
		memcpy(&moodSettings_m.noZoomShape, pData, 4);
		break;
	case PS2Mood_ZoomColour:
		memcpy(&moodSettings_m.zoomColour, pData, 16);
		break;
	case PS2Mood_ZoomSpeedThreshold:
		memcpy(&moodSettings_m.zoomSpeedThreshold, pData, 4);
		break;
	case PS2Mood_ZoomSpeedAmount:
		memcpy(&moodSettings_m.zoomSpeedAmount, pData, 4);
		break;
	case PS2Mood_ZoomAmountOverride:
		memcpy(&moodSettings_m.zoomAmountOverride, pData, 4);
		break;
	case PS2Mood_ZoomCameraVelocity:
		memcpy(&moodSettings_m.zoomCameraVelocity, pData, 16);
		break;
	case PS2Mood_TreeWallColour:
		memcpy(&moodSettings_m.treeWallColour, pData, 16);
		break;
	case PS2Mood_Tripotron:
		memcpy(&moodSettings_m.tripotron, pData, 4);
		break;
	default: // None, EnableColourClear, FrameRateHack and out-of-range ids: nothing stored
		break;
	}
	setGSOffset(moodSettings_m.xOffset, moodSettings_m.yOffset);
	if (headlights) useNightEnvMap_m = moodSettings_m.enableHeadLights;
	lightGlowParametersChanged_m = true;
}

// 0x319800 PS2Renderer::initMoodSettings
void PS2Renderer::initMoodSettings() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  
  (this->moodSettings_m).desaturation = 0.0f;
                    /* inlined from z:/projects/maths/maConstructors.h */
  fVar1 = (this->moodSettings_m).desaturation;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  (this->moodSettings_m).tripotron = fVar1;
  (this->moodSettings_m).headLightIntensity = 0.6f;
  (this->moodSettings_m).carSpecularIntensityToSun = 0.5f;
  (this->moodSettings_m).carSpecularIntensityAwaySun = 0.78f;
  AP_SET4((this->moodSettings_m).shinyRoadColour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  (this->moodSettings_m).hyperlowDistance = 150.0f;
  (this->moodSettings_m).enableLightGlow = true;
  (this->moodSettings_m).treeRange = 0.35f;
  (this->moodSettings_m).treeOffset = 0.25f;
  (this->moodSettings_m).treeColourVariation = 0.32f;
  (this->moodSettings_m).treeBrightnessVariation = 0.3f;
  (this->moodSettings_m).noZoomRadius = 0.2f;
  (this->moodSettings_m).zoomSpeedThreshold = 0.65f;
  (this->moodSettings_m).zoomSpeedAmount = 1.0f;
  AP_SET4((this->moodSettings_m).zoomCameraVelocity.m_Vector, fVar1, fVar1, fVar1, fVar1);
  AP_SET4((this->moodSettings_m).treeWallColour.m_Vector, 1.0f, 1.0f, 1.0f, fVar1);
  (this->moodSettings_m).enableHeadLights = false;
  AP_SET4((this->moodSettings_m).carSpecularColour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  (this->moodSettings_m).enableRain = false;
  (this->moodSettings_m).shinyRoadIntensity = 0.35f;
  (this->moodSettings_m).xOffset = 0;
  (this->moodSettings_m).yOffset = 0;
  (this->moodSettings_m).lightGlowIntensity = 0.2f;
  (this->moodSettings_m).nightLightGlow = false;
  (this->moodSettings_m).indoors = false;
  (this->moodSettings_m).emissiveAmount = 0.0f;
  (this->moodSettings_m).noZoomShape = 0.0f;
  AP_SET4((this->moodSettings_m).zoomColour.m_Vector, 1.0f, 1.0f, 1.0f, fVar1);
  (this->moodSettings_m).zoomAmountOverride = fVar1;
  return;
}

// 0x319918 TRIGGER_PA
void TRIGGER_PA() {
  return;
}

// 0x319920 PS2Renderer::setGameTime
void PS2Renderer::setGameTime(float gameTime) {
  this->setGameTime_m = gameTime;
  return;
}

// 0x319928 PS2Renderer::setMovieMode
void PS2Renderer::setMovieMode(bool movieMode) {
  this->movieFrame_m = 0xc;
  this->movieMode_m = movieMode;
  setGSMovieMode(movieMode);
  return;
}

// 0x319958 PS2Renderer::vsyncHandler
void PS2Renderer::vsyncHandler() {
  this->vsyncCounter_m = this->vsyncCounter_m + 1;
  if (this->drawing_m != nullptr) {
    ((DisplayList *)(this->drawing_m))->vsyncHandler();
  }
  return;
}

// 0x319990 PS2Renderer::vif1InterruptHandler
void PS2Renderer::vif1InterruptHandler() {
  if (this->drawing_m != nullptr) {
    ((DisplayList *)(this->drawing_m))->vif1InterruptHandler();
  }
  return;
}

// 0x3199c0 PS2Renderer::createRuntimeModelContainer
struct PS2ModelContainer *PS2Renderer::createRuntimeModelContainer(struct SRTModel *data) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int dataSize;
	// struct PS2ModelContainer *container;
	// unsigned int size;
  unsigned int uVar1;
  PS2ModelContainer *container;
  PS2ModelContainerData *data_00;
  int iVar3;
  
  iVar3 = data->nNumRTModels;
  uVar1 = runtimeModelSize(data->nNumVerticesPerRTModel,data->eType);
  totalRuntimeVertices = totalRuntimeVertices + data->nNumVerticesPerRTModel;
  iVar3 = (iVar3 * 4 + 0x9fU & 0xffffff80) + data->nNumRTModels * uVar1;
  totalRuntimeSize = totalRuntimeSize + iVar3;
  container = (PS2ModelContainer *)(__builtin_new((unsigned int)sizeof(struct PS2ModelContainer)));
  container = new ((void *)(container)) PS2ModelContainer(this, 0);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/rmalloc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/rmalloc.h */
  data_00 = (PS2ModelContainerData *)(HeapBigMemAlign(rendererMemory_g,0x80,iVar3));
                    /* end of inlined section */
  ((PS2ModelContainer *)(container))->PS2ModelContainer::registerRuntimeContainer(data_00, data);
  return container;
}

// 0x319a88 PS2Renderer::createParticleModelContainer
struct PS2ModelContainer *PS2Renderer::createParticleModelContainer() {
	// locals in the PS2 build (incl. inlined callees):
	// int containerID;
  unsigned int containerID;
  PS2ModelContainer *pPVar1;
  
  containerID = getFreeContainerID();
  pPVar1 = (PS2ModelContainer *)0x0;
  if (containerID != 0xffffffff) {
    pPVar1 = (PS2ModelContainer *)(__builtin_new((unsigned int)sizeof(struct PS2ModelContainer)));
    pPVar1 = new ((void *)(pPVar1)) PS2ModelContainer(this, containerID);
  }
  return pPVar1;
}

// 0x319ae8 PS2Renderer::createModelContainer
struct PS2ModelContainer *PS2Renderer::createModelContainer() {
  PS2ModelContainer *pPVar1;
  
  pPVar1 = (PS2ModelContainer *)(__builtin_new((unsigned int)sizeof(struct PS2ModelContainer)));
  pPVar1 = new ((void *)(pPVar1)) PS2ModelContainer(this, 0);
  return pPVar1;
}

// 0x319b20 PS2Renderer::deleteModelContainer
void PS2Renderer::deleteModelContainer(struct PS2ModelContainer *modelContainer) {
  modelContainer->unregisterContainer();
  __builtin_delete(modelContainer);
  return;
}

// 0x319b50 PS2Renderer::createViewport
struct PS2Viewport *PS2Renderer::createViewport(DrawFunction drawFunction, void *drawFunctionData) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
  PS2Viewport *pPVar1;
  PS2Viewport **ppPVar2;
  unsigned int index;
  
  ppPVar2 = this->viewports_m;
  index = 0;
  do {
    if (*ppPVar2 == (PS2Viewport *)0x0) {
      pPVar1 = (PS2Viewport *)(__builtin_new((unsigned int)sizeof(struct PS2Viewport)));
      pPVar1 = new ((void *)(pPVar1)) PS2Viewport(this, index, drawFunction, drawFunctionData);
      *ppPVar2 = pPVar1;
      return pPVar1;
    }
    index = index + 1;
    ppPVar2 = ppPVar2 + 1;
  } while (index < 2);
  return (PS2Viewport *)0x0;
}

// 0x319be8 PS2Renderer::createViewport2D
struct PS2Viewport *PS2Renderer::createViewport2D(DrawFunction drawFunction, void *drawFunctionData) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
  PS2Viewport *pPVar1;
  PS2Viewport **ppPVar2;
  unsigned int index;
  
  ppPVar2 = this->viewports_m + 2;
  index = 2;
  do {
    if (*ppPVar2 == (PS2Viewport *)0x0) {
      pPVar1 = (PS2Viewport *)(__builtin_new((unsigned int)sizeof(struct PS2Viewport)));
      pPVar1 = new ((void *)(pPVar1)) PS2Viewport(this, index, drawFunction, drawFunctionData);
      *ppPVar2 = pPVar1;
      return pPVar1;
    }
    index = index + 1;
    ppPVar2 = ppPVar2 + 1;
  } while (index < 8);
  return (PS2Viewport *)0x0;
}

// 0x319c80 PS2Renderer::deleteViewport
void PS2Renderer::deleteViewport(struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
  uint i;
  PS2Viewport **ppPVar2;
  
  ppPVar2 = this->viewports_m;
  i = 0;
  do {
    i = i + 1;
    if (*ppPVar2 == viewport) {
      *ppPVar2 = nullptr;
      __builtin_delete(viewport);
      return;
    }
    ppPVar2 = ppPVar2 + 1;
  } while (i < 8);
  return;
}

// 0x319cc8 PS2Renderer::createRenderTarget
struct PS2RenderTarget *PS2Renderer::createRenderTarget(struct SRenderTarget *data) {
  return nullptr;
}

// 0x319cd0 PS2Renderer::deleteRenderTarget
void PS2Renderer::deleteRenderTarget(struct PS2RenderTarget *renderTarget) {
  return;
}

// 0x319cd8 PS2Renderer::addMovieFrame
void PS2Renderer::addMovieFrame(struct SPS2MovieInstance *instance) {
  uint32 frameDataSize2;
  int width2;
  int height2;
  
  this->movieFrameAdded_m = true;
  frameDataSize2 = instance->frameDataSize;
  width2 = instance->width;
  height2 = instance->height;
  (this->movieInstance_m).frameData = instance->frameData;
  (this->movieInstance_m).frameDataSize = frameDataSize2;
  (this->movieInstance_m).width = width2;
  (this->movieInstance_m).height = height2;
  return;
}

// 0x319d10 PS2Renderer::getNumberDebugOptions
unsigned int PS2Renderer::getNumberDebugOptions() {
  return 0;
}

// 0x319d18 PS2Renderer::getDebugOptionName
char *PS2Renderer::getDebugOptionName(unsigned int index) {
  return nullptr;
}

// 0x319d20 PS2Renderer::getDebugOptionMin
int PS2Renderer::getDebugOptionMin(unsigned int index) {
  return 0;
}

// 0x319d28 PS2Renderer::getDebugOptionMax
int PS2Renderer::getDebugOptionMax(unsigned int index) {
  return 0;
}

// 0x319d30 PS2Renderer::getDebugOptionValue
int PS2Renderer::getDebugOptionValue(unsigned int index) {
  return 0;
}

// 0x319d38 PS2Renderer::setDebugOptionValue
void PS2Renderer::setDebugOptionValue(unsigned int index, int value) {
  return;
}

// 0x319d40 PS2Renderer::setRendererMode
void PS2Renderer::setRendererMode(ERendererMode mode) {
  this->rendererMode_m = mode;
  if (mode == RM_ENABLE_DRAWIFREADY) {
    this->drawingEnabled_m = 5;
  }
  if (mode == RM_DISABLE_DRAWIFREADY) {
    this->drawingEnabled_m = -1;
  }
  return;
}

// 0x319d68 PS2Renderer::getRendererMode
ERendererMode PS2Renderer::getRendererMode() {
  return this->rendererMode_m;
}

// 0x319d70 PS2Renderer::borrowRendererMemory
void *PS2Renderer::borrowRendererMemory(unsigned int size) {
	uint8 *end = (uint8 *)drawing_m->dmaBuffer_m.bufferEnd;
	unsigned int freeBytes = (unsigned int)(end - (uint8 *)drawing_m->dmaBuffer_m.firstEmpty);
	if (size + 0x5000 < freeBytes) return end - size;
	return nullptr;
}

// 0x319da0 PS2Renderer::returnRendererMemory
void PS2Renderer::returnRendererMemory(void *block) {
  return;
}

// 0x319da8 PS2Renderer::theSkyIsFalling
struct PS2Viewport *PS2Renderer::theSkyIsFalling() {
	// locals in the PS2 build (incl. inlined callees):
	// bool gotOne;
	// struct PS2Viewport *result;
	// unsigned int i;
  bool gotOne;
  uint i;
  PS2Viewport **ppPVar3;
  PS2Viewport *pPVar4;
  
  ppPVar3 = this->viewports_m;
  gotOne = false;
  pPVar4 = nullptr;
  i = 0;
  do {
    if (*ppPVar3 != nullptr) {
      if (gotOne) {
        *ppPVar3 = nullptr;
      }
      else {
        gotOne = true;
        pPVar4 = *ppPVar3;
      }
    }
    i = i + 1;
    ppPVar3 = ppPVar3 + 1;
  } while (i < 8);
  return pPVar4;
}

// 0x319df8 PS2Renderer::release
void PS2Renderer::release() {
  removeGSInterrupts();
  removeDisplayListInterrupts();
  releaseRendererMalloc();
  return;
}

// 0x319e28 PS2Renderer::getBoundingBox
void PS2Renderer::getBoundingBox(PI_MODEL_HANDLE handle, struct MAv4 *result) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Model *model;
  Model *model;
  
  model = getModel(handle);
  if (model != nullptr) {
    model->getBoundingBox(result);
  }
  return;
}

// 0x319e60 PS2Renderer::dmaIsFull
bool PS2Renderer::dmaIsFull(unsigned int budget) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int dmaUsed;
	unsigned int used = (unsigned int)((uint8 *)building_m->dmaBuffer_m.firstEmpty - (uint8 *)building_m->dmaBuffer_m.bufferStart);
	return 0x60400 - (budget << 10) < used;
}

// 0x319e88 PS2Renderer::getLightingMode
unsigned int PS2Renderer::getLightingMode(PI_MODEL_HANDLE handle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Model *model;
  Model *model;
  unsigned int uVar1;
  
  model = getModel(handle);
  if (model == nullptr) {
    uVar1 = 0;
  }
  else {
    uVar1 = model->getLightingMode();
  }
  return uVar1;
}

// 0x319ec0 PS2Renderer::setLightingMode
void PS2Renderer::setLightingMode(PI_MODEL_HANDLE handle, unsigned int mode) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Model *model;
  Model *model;
  
  model = getModel(handle);
  if (model != nullptr) {
    model->setLightingMode(mode);
  }
  return;
}

