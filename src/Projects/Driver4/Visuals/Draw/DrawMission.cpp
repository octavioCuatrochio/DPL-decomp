// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Draw/DrawMission.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Draw/DrawMission.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a4310 visuals_draw::DrawMission
void visuals_draw__DrawMission(CViewport *piViewport, bool bReplay, bool bMenus, bool bHideWipes) {
	// locals in the PS2 build (incl. inlined callees):
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetGameTime((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f);
	GameCamera *camera = GameCamera::GetInstance();
	camera->Draw(CAutoPtr_IViewport_int_{piViewport});
	if (bMenus) {
		static_cast<CPS2Viewport *>(piViewport)->SetMotionBlur(0.0f);
	}
	((IOccluderManager *)_7hamster_g_aSingletons[7])->Build(CAutoPtr_IViewport_int_{piViewport});
	visuals_draw__DrawSimulation(piViewport);
	((CLifeEventDataManager *)_7hamster_g_aSingletons[0xa9])->Draw(CAutoPtr_IViewport_Draw_int_{piViewport});
	((CCollectableManager *)_7hamster_g_aSingletons[0xb7])->Draw(CAutoPtr_IViewport_int_{piViewport});
	if (!bReplay) {
		((CTargetManager *)_7hamster_g_aSingletons[0xb2])->Draw(CAutoPtr_IViewport_Draw_int_{piViewport});
	}
	if (!bHideWipes) {
		((CWipeManager *)_7hamster_g_aSingletons[0xa0])->Draw(CAutoPtr_IViewport_int_{piViewport});
	}
	((IOccluderManager *)_7hamster_g_aSingletons[7])->Clear(CAutoPtr_IViewport_int_{piViewport});
}

