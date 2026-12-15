// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: vecmath   PS2 file: Projects/Driver4/Ai/Game/AIGame.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Game/AIGame.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x13f0c0 AI::Game::debugAtlas
void AI__Game__debugAtlas(struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class *atlasRoadPtr;
	// unsigned int atlasRoadIndex;
	// struct AI__Spline__Class *atlasRoadSplinePtr;
	// unsigned int atlasRoadSplineIndex;
	// unsigned int atlasRoadSplineLineArraySize;
	// unsigned int atlasRoadSplineLineIndex;
  byte lineArraySize;
  uint roadArraySize;
  unsigned char splineArraySize2;
  AI__Spline__Class *this_;
  uint uVar4;
  ulong uVar5;
  AI__Road__Class *atlasRoadPtr;
  uint uVar6;
  
  uVar6 = 0;
  roadArraySize = atlas.m_roadArraySize;
  atlasRoadPtr = dpl_ptr32<struct AI__Road__Class>(atlas.m_roadArray);
  if (roadArraySize != 0) {
    do {
      uVar6 = uVar6 + 1;
      atlasRoadPtr->matchesTerrain();
      uVar5 = 0;
      splineArraySize2 = atlasRoadPtr->splineArraySize();
      this_ = atlasRoadPtr->splineArray();
      if ((long)(char)splineArraySize2 != 0) {
        do {
          uVar5 = (ulong)((int)uVar5 + 1);
          atlasRoadPtr->matchesTerrain();
          lineArraySize = this_->m_lineArraySize;
          this_->lineArray();
          uVar4 = 0;
          if (lineArraySize != 0) {
            do {
              uVar4 = uVar4 + 1;
              atlasRoadPtr->matchesTerrain();
            } while (uVar4 < lineArraySize);
          }
          this_ = this_ + 1;
        } while (uVar5 < (ulong)(long)(char)splineArraySize2);
      }
      atlasRoadPtr = atlasRoadPtr + 1;
    } while (uVar6 < roadArraySize);
  }
  return;
}

// 0x13f1c0 AI::Game::GP::initialise
void AI__Game__GP__initialise(struct AI__Atlas__Class &atlas) {
	struct MAv4 *cityPositions[3] = {_Q42AI4Game2GP9NewJersey_positionArray, _Q42AI4Game2GP9Manhattan_positionArray, _Q42AI4Game2GP8Brooklyn_positionArray};
	struct AI__Road__Class **cityRoads[3] = {_Q42AI4Game2GP9NewJersey_roadPtrArray, _Q42AI4Game2GP9Manhattan_roadPtrArray, _Q42AI4Game2GP8Brooklyn_roadPtrArray};
	static const unsigned int cityPositionCount[3] = {0x24, 0x2d, 0x28};
	for (int city = 0; city < 3; city++) {
		for (unsigned int positionIndex = 0; positionIndex < cityPositionCount[city]; positionIndex++) {
			float closestRoadParameter = 0.0f;
			float closestRoadDistanceSquared = 0.0f;
			MAv4 closestRoadPosition;
			AP_SET4(closestRoadPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			cityRoads[city][positionIndex] = atlas.AI__Atlas__Class::closestRoadPtr(cityPositions[city][positionIndex], closestRoadParameter, closestRoadDistanceSquared, closestRoadPosition, true, true);
		}
	}
	_Q32AI4Game2GP_initialised = true;
	return;
}

// 0x13f3c0 AI::Game::importDriver4
void AI__Game__importDriver4() {
	RI_HFILE fileHandle = fileOpen((char *)"Cities\\AIExport", 0);
	if (fileHandle != -1) {
		while (fileIsBusy(fileHandle)) {
		}
		unsigned int size = fileSize(fileHandle);
		while (fileIsBusy(fileHandle)) {
		}
		if (size != 0) {
			Driver4__Class *driver4 = (Driver4__Class *)(memalign_dbg(0x20, size, (char *)"z:/Projects/Driver4/Ai/Game/AIGame.cpp", 0x323));
			_Q22AI4Game_Driver4Ptr_HackAllocation = true;
			if (driver4 != nullptr) {
				fileRead(fileHandle, driver4, size);
				while (fileIsBusy(fileHandle)) {
				}
				_Q22AI4Game_Driver4Ptr = driver4;
				driver4->Driver4__Class::import((unsigned int)(uintptr_t)driver4);
				if (_Q22AI4Game_Driver4Ptr != nullptr) {
					AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
					AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
				}
				AI__Game__setTrainCivilianJourneyArray(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
				AI__Game__GP__initialise(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
			}
		}
		fileClose(fileHandle);
	}
	return;
}

// 0x13f4f0 AI::Game::setTrainCivilianJourneyArray
void AI__Game__setTrainCivilianJourneyArray(struct AI__Atlas__Class &trainAtlas) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class *roadPtr;
	// unsigned int roadIndex;
	// struct AI__Road__NormalLane__Class *lanePtr;
	auto *trainAtlas__p = &trainAtlas;
  uint uVar1;
  bool bVar2;
  AI__Civilian__Journey__Class *pCVar3;
  AI__Road__NormalLane__Class *roadNormalLane;
  AI__Road__NormalLane__Junction__Exit__Class *roadNormalLaneJunctionExit;
  AI__Road__Class *this_;
  unsigned char *puVar4;
  uint uVar5;
  AI__Civilian__Journey__Class CStack_6b0;
  
  pCVar3 = _Q22AI4Game_trainCivilianJourneyArray;
  do {
    new ((void *)(&CStack_6b0)) AI__Civilian__Journey__Class();
    ((AI__Civilian__Journey__Class *)(pCVar3))->AI__Civilian__Journey__Class::swap(CStack_6b0);
    pCVar3 = pCVar3 + 1;
    ((AI__Civilian__Journey__Class *)(&CStack_6b0))->~AI__Civilian__Journey__Class();
    uVar5 = 0;
  } while (pCVar3 < _Q22AI4Game_trainCivilianJourneyArray + 2);
  uVar1 = trainAtlas__p->m_roadArraySize;
  if (uVar1 != 0) {
    this_ = dpl_ptr32<struct AI__Road__Class>(trainAtlas__p->m_roadArray);
    do {
      uVar5 = uVar5 + 1;
      if (1 < this_->m_normalLaneArraySizeArray[0]) {
        roadNormalLane = ((AI__Road__Class *)(this_))->AI__Road__Class::normalLaneArray(AIDirectionWith);
        puVar4 = &roadNormalLane->m_junctionExitArraySize;
        pCVar3 = _Q22AI4Game_trainCivilianJourneyArray;
        do {
          bVar2 = ((AI__Civilian__Journey__Class *)(pCVar3))->AI__Civilian__Journey__Class::addRoadNormalLanePossible();
          if ((bVar2) && (((AI__Civilian__Journey__Class *)(pCVar3))->AI__Civilian__Journey__Class::addRoadNormalLane(*(roadNormalLane), false), *puVar4 != '\0')) {
            roadNormalLaneJunctionExit = &roadNormalLane->junctionExit('\0');
            bVar2 = ((AI__Civilian__Journey__Class *)(pCVar3))->AI__Civilian__Journey__Class::addRoadNormalLaneJunctionExitPossible();
            if (bVar2) {
              ((AI__Civilian__Journey__Class *)(pCVar3))->AI__Civilian__Journey__Class::addRoadNormalLaneJunctionExit(*(roadNormalLaneJunctionExit));
            }
          }
          pCVar3 = pCVar3 + 1;
          puVar4 = puVar4 + 0xe;
          roadNormalLane = roadNormalLane + 1;
        } while (pCVar3 < _Q22AI4Game_trainCivilianJourneyArray + 2);
      }
      this_ = this_ + 1;
    } while (uVar5 < uVar1);
  }
  return;
}

// 0x140f88 AI::Game::driver4Ptr
struct Driver4__Class *AI__Game__driver4Ptr() {
	if (_Q22AI4Game_Driver4Ptr == nullptr) {
		AI__Game__importDriver4();
	}
	return _Q22AI4Game_Driver4Ptr;
}

// 0x140fc0 AI::Game::importDriver4
void AI__Game__importDriver4(void *bufferPtr) {
	if (bufferPtr == nullptr) {
		AI__Game__importDriver4();
	} else {
		_Q22AI4Game_Driver4Ptr = (struct Driver4__Class *)(bufferPtr);
		_Q22AI4Game_Driver4Ptr->Driver4__Class::import((unsigned int)(uintptr_t)bufferPtr);
		if (_Q22AI4Game_Driver4Ptr != nullptr) {
			AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
			AI__Game__debugAtlas(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
		}
		AI__Game__setTrainCivilianJourneyArray(_Q22AI4Game_Driver4Ptr->m_trainAIAtlas);
		AI__Game__GP__initialise(_Q22AI4Game_Driver4Ptr->m_AIAtlas);
	}
	_Q22AI4Game_Driver4Ptr_HackAllocation = false;
	return;
}

// 0x141040 AI::Game::initialise
void AI__Game__initialise() {
  return;
}

// 0x141048 AI::Game::step
void AI__Game__step() {
  return;
}

// 0x141050 AI::Game::draw
void AI__Game__draw(struct CAutoPtr_IViewport_Draw_int_ viewport_DrawPtr, struct IDebugFontManager &debugFontManager) {
  return;
}

// 0x141058 AI::Game::release
void AI__Game__release() {
  if ((_Q22AI4Game_Driver4Ptr != nullptr) && (_Q22AI4Game_Driver4Ptr_HackAllocation)) {
    free_dbg(_Q22AI4Game_Driver4Ptr);
    _Q22AI4Game_Driver4Ptr = nullptr;
  }
  return;
}

// 0x1410a0 AI::Game::trainCivilianJourney
struct AI__Civilian__Journey__Class &AI__Game__trainCivilianJourney(unsigned int index) {
  return *(_Q22AI4Game_trainCivilianJourneyArray + index);
}

