// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleProperties.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleProperties.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2ffa90 cVehicleProperties::SetDefaults
void cVehicleProperties::SetDefaults() {
  this->m_TweakVals[1].data = 0x447a76dd;
  this->m_TweakVals[2].data = 0x4440aa33;
  this->m_TweakVals[6].data = 0x40800000;
  this->m_TweakVals[7].data = 0x40e38e39;
  this->m_TweakVals[8].data = 0x44000000;
  this->m_TweakVals[10].data = 0x449d8000;
  this->m_TweakVals[0xb].data = 0x42520000;
  this->m_TweakVals[0xc].data = 0x42160000;
  this->m_TweakVals[0xd].data = 0x416c4000;
  this->m_TweakVals[0xe].data = 0x3d000000;
  this->m_TweakVals[0xf].data = 0x4580eeeb;
  this->m_TweakVals[0x10].data = 0x458062dd;
  this->m_TweakVals[0x11].data = 0x4449b116;
  this->m_TweakVals[0x12].data = 0x4385845b;
  this->m_TweakVals[0x13].data = 0xc37b9f00;
  this->m_TweakVals[0x14].data = 0x43869520;
  this->m_TweakVals[0x15].data = 0x41a20000;
  this->m_TweakVals[0x16].data = 0xc0300000;
  this->m_TweakVals[0x17].data = 0x42000000;
  this->m_TweakVals[0x18].data = 0x3ff00000;
  this->m_TweakVals[0x19].data = 0x3e8148dc;
  this->m_TweakVals[0x1b].data = 0x4420628b;
  this->m_TweakVals[0x1e].data = 0x3e4c6da4;
  this->m_TweakVals[0x20].data = 0xb68637bd;
  this->m_TweakVals[0].data = 0x449d8000;
  this->m_TweakVals[3].data = 0x3e99999a;
  this->m_TweakVals[9].data = 0x4420628b;
  this->m_TweakVals[4].data = 0;
  this->m_TweakVals[5].data = 0;
  this->m_TweakVals[0x1a].data = 0x3f800000;
  this->m_TweakVals[0x1c].data = 0x3f800000;
  *(uint8_t *)&this->m_TweakVals[0x1d].data = 1;
  this->m_TweakVals[0x1f].data = 0;
  this->m_TweakVals[0x21].data = 0;
  this->m_TweakVals[0x25].data = 0x3f41c7ef;
  this->m_TweakVals[0x28].data = 0x4514f000;
  this->m_TweakVals[0x29].data = 0x463b8000;
  this->m_TweakVals[0x2a].data = 0x464b2000;
  this->m_TweakVals[0x2b].data = 0x42dc0000;
  this->m_TweakVals[0x2c].data = 0x46fa0000;
  this->m_TweakVals[0x2e].data = 0x459f6000;
  this->m_TweakVals[0x30].data = 0xc2480000;
  this->m_TweakVals[0x31].data = 0x42940000;
  this->m_TweakVals[0x32].data = 0x42c40000;
  this->m_TweakVals[0x33].data = 0x42e80000;
  this->m_TweakVals[0x34].data = 0x47435000;
  this->m_TweakVals[0x35].data = 0x476a6000;
  this->m_TweakVals[0x36].data = 0x4788b800;
  this->m_TweakVals[0x38].data = 0x41280000;
  this->m_TweakVals[0x40].data = 0x400e353f;
  this->m_TweakVals[0x41].data = 0x410e353f;
  this->m_TweakVals[0x42].data = 0x4178e148;
  this->m_TweakVals[0x22].data = 0;
  this->m_TweakVals[0x23].data = 0;
  this->m_TweakVals[0x24].data = 0x3f800000;
  this->m_TweakVals[0x26].data = 0;
  this->m_TweakVals[0x37].data = 0x40e00000;
  this->m_TweakVals[0x27].data = 0;
  this->m_TweakVals[0x2d].data = 0x3f800000;
  this->m_TweakVals[0x2f].data = 0x3f800000;
  this->m_TweakVals[0x39].data = 0;
  this->m_TweakVals[0x3a].data = 0;
  this->m_TweakVals[0x3b].data = 0x3f800000;
  this->m_TweakVals[0x3c].data = 0x3f800000;
  this->m_TweakVals[0x3d].data = 0x3f800000;
  this->m_TweakVals[0x3e].data = 0x3f800000;
  this->m_TweakVals[0x3f].data = 0x3f800000;
  this->m_TweakVals[0x43].data = 0x3f800000;
  this->m_TweakVals[0x45].data = 0x3f99999a;
  this->m_TweakVals[0x48].data = 0x42b40000;
  this->m_TweakVals[0x4a].data = 0x419b8e39;
  this->m_TweakVals[0x4b].data = 0xc2200000;
  this->m_TweakVals[0x51].data = 0x41000000;
  this->m_TweakVals[0x56].data = 0x415e38e4;
  this->m_TweakVals[0x59].data = 0x3dcccccd;
  this->m_TweakVals[0x5f].data = 0x42200000;
  this->m_TweakVals[0x61].data = 0x3f19999a;
  this->m_TweakVals[99].data = 0x3df5c28f;
  this->m_TweakVals[0x46].data = 0x42c80000;
  this->m_TweakVals[0x4d].data = 0x3e99999a;
  this->m_TweakVals[0x4e].data = 0x3dcccccd;
  this->m_TweakVals[0x50].data = 0x3dcccccd;
  this->m_TweakVals[0x44].data = 0x3f000000;
  this->m_TweakVals[0x47].data = 0x43160000;
  this->m_TweakVals[0x49].data = 0x41f00000;
  this->m_TweakVals[0x4c].data = 0x3f800000;
  this->m_TweakVals[0x4f].data = 0x3f800000;
  this->m_TweakVals[0x52].data = 0x41f00000;
  this->m_TweakVals[0x53].data = 0x42480000;
  this->m_TweakVals[0x54].data = 0;
  this->m_TweakVals[0x55].data = 0x3fc00000;
  this->m_TweakVals[0x57].data = 0x40b1c71d;
  this->m_TweakVals[0x58].data = 0x40000000;
  this->m_TweakVals[0x5c].data = 0x40a00000;
  this->m_TweakVals[0x5d].data = 0xc1a00000;
  this->m_TweakVals[0x5e].data = 0x3d4ccccd;
  this->m_TweakVals[0x60].data = 0x40a00000;
  this->m_TweakVals[0x62].data = 0x41200000;
  this->m_TweakVals[100].data = 0x42c80000;
  this->m_TweakVals[0x5a].data = 0x3f000000;
  this->m_TweakVals[0x5b].data = 0x42480000;
  this->m_TweakVals[0x65].data = 0x3f666666;
  this->m_TweakVals[0x69].data = 0xbe99999a;
  this->m_TweakVals[0x6a].data = 0x429b8e39;
  this->m_TweakVals[0x6c].data = 0x3f30a3d7;
  this->m_TweakVals[0x6d].data = 0x3d4ccccd;
  this->m_TweakVals[0x6e].data = 0x3f4ccccd;
  this->m_TweakVals[0x6f].data = 0x40b1c71d;
  this->m_TweakVals[0x72].data = 0x40200000;
  this->m_TweakVals[0x73].data = 0x43020000;
  this->m_TweakVals[0x74].data = 0x3ffd70a4;
  this->m_TweakVals[0x75].data = 0x3fb981db;
  this->m_TweakVals[0x79].data = 0x42340000;
  this->m_TweakVals[0x7b].data = 0x3fc00000;
  this->m_TweakVals[0x7d].data = 0x41700000;
  this->m_TweakVals[0x7e].data = 0x40a00000;
  this->m_TweakVals[0x81].data = 0x3d23d70a;
  this->m_TweakVals[0x66].data = 0x3e99999a;
  this->m_TweakVals[0x68].data = 0x42280000;
  this->m_TweakVals[0x6b].data = 0x3ecccccd;
  this->m_TweakVals[0x70].data = 0x437a0000;
  this->m_TweakVals[0x71].data = 0x40a00000;
  this->m_TweakVals[0x67].data = 0x42480000;
  this->m_TweakVals[0x76].data = 0x3f800000;
  this->m_TweakVals[0x78].data = 0x40a00000;
  this->m_TweakVals[0x80].data = 0x41a00000;
  this->m_TweakVals[0x77].data = 0x3f666666;
  this->m_TweakVals[0x7a].data = 0x42480000;
  this->m_TweakVals[0x7c].data = 0x40400000;
  this->m_TweakVals[0x7f].data = 0x40400000;
  this->m_TweakVals[0x82].data = 0x3e4ccccd;
  this->m_TweakVals[0x83].data = 0x3f800000;
  this->m_TweakVals[0x84].data = 0x3f800000;
  this->m_TweakVals[0x85].data = 0;
  this->m_TweakVals[0x86].data = 0;
  this->m_TweakVals[0x87].data = 0x3e4ccccd;
  this->m_TweakVals[0x88].data = 0x3ecccccd;
  this->m_TweakVals[0x89].data = 0x41855556;
  this->m_TweakVals[0x8b].data = 0x3fe52fba;
  this->m_TweakVals[0x8c].data = 0xc1200000;
  this->m_TweakVals[0x8d].data = 0xc1a00000;
  this->m_TweakVals[0xa0].data = 0x42b132dc;
  this->m_TweakVals[0xa8].data = 0x43960000;
  this->m_TweakVals[0x8a].data = 0x3f800000;
  this->m_TweakVals[0x8e].data = 0xffffffff;
  this->m_TweakVals[0x8f].data = 0xffffffff;
  this->m_TweakVals[0x90].data = 0xffffffff;
  this->m_TweakVals[0x91].data = 0xffffffff;
  this->m_TweakVals[0x92].data = 0xffffffff;
  this->m_TweakVals[0x93].data = 0xffffffff;
  this->m_TweakVals[0x94].data = 0xffffffff;
  this->m_TweakVals[0x95].data = 0xffffffff;
  this->m_TweakVals[0x96].data = 0xffffffff;
  this->m_TweakVals[0x97].data = 0xffffffff;
  this->m_TweakVals[0x98].data = 0xffffffff;
  this->m_TweakVals[0x99].data = 0xffffffff;
  this->m_TweakVals[0x9a].data = 0xffffffff;
  this->m_TweakVals[0x9b].data = 0xffffffff;
  this->m_TweakVals[0xa2].data = 0x40000000;
  this->m_TweakVals[0xa5].data = 0x3e800000;
  this->m_TweakVals[0xa6].data = 0x3f400000;
  this->m_TweakVals[0xa7].data = 0x43660000;
  this->m_TweakVals[0x9c].data = 0xffffffff;
  this->m_TweakVals[0x9d].data = 0xffffffff;
  this->m_TweakVals[0x9e].data = 0;
  this->m_TweakVals[0x9f].data = 0;
  this->m_TweakVals[0xa1].data = 0x3f800000;
  this->m_TweakVals[0xa3].data = 0x40400000;
  this->m_TweakVals[0xa4].data = 0x3f800000;
  this->m_TweakVals[0xa9].data = 0x43e10000;
  this->m_TweakVals[0xad].data = 0x3e860a92;
  this->m_TweakVals[0xae].data = 0x3f5f66f4;
  this->m_TweakVals[0xaf].data = 0x43fa0000;
  this->m_TweakVals[0xb0].data = 0x43c80000;
  this->m_TweakVals[0xb1].data = 0x437a0000;
  this->m_TweakVals[0xb2].data = 0x447a0000;
  this->m_TweakVals[0xb3].data = 0x43660000;
  this->m_TweakVals[0xb5].data = 0x41200000;
  this->m_TweakVals[0xb6].data = 0x41a00000;
  this->m_TweakVals[0xb7].data = 0x443b8000;
  this->m_TweakVals[0xba].data = 0x3e99999a;
  this->m_TweakVals[0xbb].data = 0x43493dcd;
  this->m_TweakVals[0xbc].data = 0x3e4cfd4c;
  this->m_TweakVals[0xbe].data = 0x41f7ffcc;
  this->m_TweakVals[0xaa].data = 0x43160000;
  this->m_TweakVals[0xab].data = 0x3f666666;
  this->m_TweakVals[0xac].data = 0x3e4ccccd;
  this->m_TweakVals[0xb4].data = 0x43160000;
  this->m_TweakVals[0xb8].data = 0x3f333333;
  this->m_TweakVals[0xb9].data = 0x3f59999a;
  this->m_TweakVals[0xbd].data = 0x3f800000;
  this->m_TweakVals[0xbf].data = 0xffffffff;
  this->m_TweakVals[0xc0].data = 0xffffffff;
  this->m_TweakVals[0xc1].data = 0xffffffff;
  this->m_TweakVals[0xc2].data = 0xffffffff;
  *(uint8_t *)&this->m_TweakVals[0xc3].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xc4].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xc5].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xc6].data = 1;
  *(uint8_t *)&this->m_TweakVals[199].data = 0;
  *(uint8_t *)&this->m_TweakVals[200].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xc9].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xca].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xcb].data = 1;
  this->m_TweakVals[0xdf].data = this->m_TweakVals[1].data;
  this->m_TweakVals[0xe0].data = this->m_TweakVals[2].data;
  this->m_TweakVals[0xe1].data = this->m_TweakVals[0x19].data;
  this->m_TweakVals[0xe7].data = 0x418c0000;
  this->m_TweakVals[0xe9].data = 0x42a10000;
  *(uint8_t *)&this->m_TweakVals[0xcc].data = 1;
  *(uint8_t *)&this->m_TweakVals[0xcd].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xce].data = 1;
  *(uint8_t *)&this->m_TweakVals[0xcf].data = 0;
  this->m_TweakVals[0xd0].data = 0x3f800000;
  *(uint8_t *)&this->m_TweakVals[0xd1].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd2].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd3].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd4].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd5].data = 0;
  this->m_TweakVals[0xd6].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd7].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd8].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xd9].data = 0;
  this->m_TweakVals[0xe3].data = 0x418c0000;
  this->m_TweakVals[0xe6].data = 0x459c4000;
  *(uint8_t *)&this->m_TweakVals[0xda].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xdb].data = 0;
  *(uint8_t *)&this->m_TweakVals[0xdc].data = 0;
  this->m_TweakVals[0xdd].data = 0x3f800000;
  this->m_TweakVals[0xde].data = 0x3f800000;
  this->m_TweakVals[0xe2].data = 0x3f800000;
  this->m_TweakVals[0xe4].data = 0x41f00000;
  this->m_TweakVals[0xe5].data = 0x42a10000;
  this->m_TweakVals[0xe8].data = 0x41f00000;
  this->m_TweakVals[0xea].data = 0x459c4000;
  this->m_TweakVals[0xec].data = 0x42c80000;
  this->m_TweakVals[0xee].data = 0x459c4000;
  this->m_TweakVals[0xf6].data = 0x42700000;
  this->m_TweakVals[0xfb].data = 0x42280000;
  this->m_TweakVals[0xfc].data = 0x41500000;
  this->m_TweakVals[0xfd].data = 0x40ad1eb8;
  this->m_TweakVals[0xfe].data = 0x3f400000;
  this->m_TweakVals[0xed].data = 0x43160000;
  *(uint8_t *)&this->m_TweakVals[0xef].data = 1;
  this->m_TweakVals[0xf3].data = 0xffffffff;
  this->m_TweakVals[0xf5].data = 0x41f00000;
  this->m_TweakVals[0xff].data = 0x3f59999a;
  this->m_TweakVals[0x101].data = 0x3f666666;
  this->m_TweakVals[0x105].data = 0x3e4ccccd;
  this->m_TweakVals[0x107].data = 0x3f333333;
  this->m_TweakVals[0x108].data = 0x42480000;
  this->m_TweakVals[0xeb].data = 0x42480000;
  this->m_TweakVals[0xf0].data = 0xffffffff;
  this->m_TweakVals[0xf1].data = 0xffffffff;
  this->m_TweakVals[0xf2].data = 0xffffffff;
  this->m_TweakVals[0xf4].data = 0x40400000;
  this->m_TweakVals[0xf7].data = 0x3f800000;
  this->m_TweakVals[0xf8].data = 0;
  this->m_TweakVals[0xf9].data = 0;
  this->m_TweakVals[0xfa].data = 0;
  this->m_TweakVals[0x100].data = 0x3f733333;
  this->m_TweakVals[0x102].data = 0x3f333333;
  this->m_TweakVals[0x103].data = 0x3f000000;
  this->m_TweakVals[0x104].data = 0;
  this->m_TweakVals[0x106].data = 0x3f000000;
  this->m_TweakVals[0x109].data = 0;
  this->m_TweakVals[0x10a].data = 0;
  *(uint8_t *)&this->m_TweakVals[0x10b].data = 0;
  *(uint8_t *)&this->m_TweakVals[0x10c].data = 0;
  this->m_TweakVals[0x114].data = 0x3ec28f5c;
  this->m_TweakVals[0x121].data = 0x40000000;
  this->m_TweakVals[0x122].data = 0x3e800000;
  this->m_TweakVals[0x115].data = 0x3f051eb8;
  this->m_TweakVals[0x116].data = 0x3f28f5c3;
  this->m_TweakVals[0x117].data = 0x3f4f5c29;
  this->m_TweakVals[0x118].data = 0x3f733333;
  this->m_TweakVals[0x11a].data = 0x40e00000;
  this->m_TweakVals[0x11e].data = 0x40400000;
  this->m_TweakVals[0x11f].data = 0x3f000000;
  this->m_TweakVals[0x120].data = 0x3ec00000;
  this->m_TweakVals[0x123].data = 0x3f800000;
  this->m_TweakVals[0x124].data = 0;
  this->m_TweakVals[0x10d].data = 0;
  this->m_TweakVals[0x10e].data = 0x3f800000;
  this->m_TweakVals[0x10f].data = 0;
  this->m_TweakVals[0x110].data = 0;
  this->m_TweakVals[0x111].data = 0;
  this->m_TweakVals[0x112].data = 0x3f800000;
  this->m_TweakVals[0x113].data = 0x3f733333;
  this->m_TweakVals[0x119].data = 0x3f800000;
  this->m_TweakVals[0x11b].data = 0x3f800000;
  this->m_TweakVals[0x11c].data = 0x3f800000;
  this->m_TweakVals[0x11d].data = 0x3f800000;
  return;
}

// 0x300458 cVehicleProperties::LoadVO3Data
bool cVehicleProperties::LoadVO3Data(char *fname) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE cfile;
	// int32 sz;
	if (fname == (char *)0) {
		_18cVehicleProperties_lserror = eVO3LS_BadArgs;
		return false;
	}
	RI_HFILE cfile = fileOpen(fname, 0);
	if (cfile == -1) {
		_18cVehicleProperties_lserror = eVO3LS_FileError;
		return false;
	}
	while (fileIsBusy(cfile)) {
	}
	int32 sz = fileSize(cfile);
	while (fileIsBusy(cfile)) {
	}
	if (0x1000 < sz) {
		fileClose(cfile);
		_18cVehicleProperties_lserror = eVO3LS_VO3TooBig;
		return false;
	}
	fileRead(cfile, _18cVehicleProperties_lsbuffer, sz);
	while (fileIsBusy(cfile)) {
	}
	fileClose(cfile);
	_18cVehicleProperties_lserror = eVO3LS_OK;
	struct sVO3Header *hdr = (struct sVO3Header *)_18cVehicleProperties_lsbuffer;
	if (strncmp((const char *)hdr, "DVO3", 4) != 0) {
		_18cVehicleProperties_lserror = eVO3LS_BadData;
		return false;
	}
	_18cVehicleProperties_lserror = eVO3LS_OK;
	ReadVO3Data((uint32 *)(hdr + 1), hdr->count);
	return true;
}

// 0x3005c0 cVehicleProperties::LoadVO3Data
bool cVehicleProperties::LoadVO3Data(struct sVO3Header *pBuffer) {
	if (pBuffer == (struct sVO3Header *)0) {
		_18cVehicleProperties_lserror = eVO3LS_BadArgs;
		return false;
	}
	if (strncmp((const char *)pBuffer, "DVO3", 4) != 0) {
		_18cVehicleProperties_lserror = eVO3LS_BadData;
		return false;
	}
	_18cVehicleProperties_lserror = eVO3LS_OK;
	ReadVO3Data((uint32 *)(pBuffer + 1), pBuffer->count);
	return true;
}

// 0x300648 cVehicleProperties::ReadVO3Data
void cVehicleProperties::ReadVO3Data(uint32 *pData, uint32 count) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 vid;
	// eVPropID id;
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  
  iVar4 = count - 1;
  if (count != 0) {
    uVar1 = *pData;
    while (uVar1 != 0xaaaaffff) {
      puVar3 = pData + 1;
      if ((uVar1 & 0x5555ffff) < 0x125) {
        uVar2 = *puVar3;
        puVar3 = pData + 2;
        this->m_TweakVals[uVar1 & 0x5555ffff].data = uVar2;
      }
      iVar4 = iVar4 + -1;
      if (iVar4 == -1) {
        return;
      }
      pData = puVar3;
      uVar1 = *puVar3;
    }
    _18cVehicleProperties_lserror = eVO3LS_Truncated;
  }
  return;
}

