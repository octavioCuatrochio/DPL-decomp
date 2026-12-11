// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Visuals/Draw/DrawSimulation.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Draw/DrawSimulation.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a4440 visuals_draw::DrawSimulation
void visuals_draw__DrawSimulation(CViewport *piViewport) {
	// PS2 asm order: ISFXServer PreDraw, LifeEnvironment Draw, camera matrix, simulation Draw (vtable 0x24), ISFXServer Draw
	CAutoPtr_IViewport_Draw_int_ vpDraw{};
	vpDraw.m_pPointer = piViewport;
	CAutoPtr_IViewport_int_ vp{};
	vp.m_pPointer = piViewport;
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->PreDraw(vpDraw);
	((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->Draw(vp);
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	((ISimulation *)_7hamster_g_aSingletons[0x54])->Draw(cameraMatrix, vpDraw);
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->Draw(vpDraw);
}

