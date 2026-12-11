// STATUS: PARTIAL main() clashes with the tester runtime main (all bodies translated from asm, incl. the PS2-only main/InitPlatform/LoadIOPModule)
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Main/PS2/main_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Main/PS2/main_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x2bfc88 main
int main(int argc, char **argv) {
	// __main(): gcc2 static-constructor runner; the PC C++ runtime has already run them
	memorylogging_initialise();
	ISystemConfig *piSystemConfig = (ISystemConfig *)hamster__CreateObject(ESingletonType_SystemConfig);
	_7hamster_g_aSingletons[8] = (int *)piSystemConfig;
	piSystemConfig->Initialise(argc, argv); // vtable[2]
	InitPlatform();
	maLoadVu0MicroCode();
	IFramework *piFramework = (IFramework *)hamster__CreateObject(EObjectType_Framework);
	_7hamster_g_aSingletons[0xc] = (int *)piFramework;
	piFramework->Initialise(); // vtable[3]
	memorylogging_openlog();
	piFramework->Run();
	void_hamster__DeleteSingletonObjectVar_IFramework_(EObjectType_Framework);
	sceDmaReset(0);
	piSystemConfig->Release(); // vtable[3]
	void_hamster__DeleteSingletonObjectVar_ISystemConfig_(ESingletonType_SystemConfig);
	return 0;
}

// 0x2bfd70 InitPlatform
bool InitPlatform() {
	sceSifInitRpc(0);
	sceCdInit(0);
	sceCdMmode(2);
	sceFsReset();
	while (sceSifRebootIop("cdrom0:\\MODULES\\IOPRP300.IMG;1") == 0) {
	}
	while (sceSifSyncIop() == 0) {
	}
	sceCdInit(0);
	sceCdMmode(2);
	sceFsReset();
	sceSifInitRpc(0);
	sceSifInitIopHeap();
	LoadIOPModule((char *)"cdrom0:\\MODULES\\ILINK.IRX;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\SOUND.IRX;1");
	GetMachineID((char *)"cdrom0:\\MODULES\\IOPRP300.IMG;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\LIBSD.IRX;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\SIO2MAN.IRX;1");
	GetPS2NetworkProfile();
	LoadIOPModule((char *)"cdrom0:\\MODULES\\DBCMAN.IRX;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\SIO2D.IRX;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\DS2O_D.IRX;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\MCMAN.IRX;1");
	LoadIOPModule((char *)"cdrom0:\\MODULES\\MCSERV.IRX;1");
	MemCardProtection();
	sceGsResetPath();
	sceDmaReset(1);
	return true;
}

// 0x2bfed0 LoadIOPModule
void LoadIOPModule(char *module) {
	while (sceSifLoadModule(module, 0, "") < 0) {
	}
}

// 0x3caa50 COSControl::~COSControl
COSControl::~COSControl() {
	// empty in original
}

