// STATUS: PORTED intended: PC pointers (dtor: 2 trials pass a viewport pointer held in raw bytes; matches asm)
// bucket: manual   PS2 file: Projects/Driver4/DevelopmentCode/CDebugOptions.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/DevelopmentCode/CDebugOptions.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <strings.h>
#include <stdio.h>

// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int dbg_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x1662f8 CDebugOptions::CDebugOptions
CDebugOptions::CDebugOptions() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CDebugOptions *pToCopy;
	// struct CDebugOptions *from;
	// struct CDebugOptions *p;
	// creator_function_return_type p;
	// struct CDebugOptions *rhs;
	// struct IBaseDebugOptions *from;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
	CAutoPtr_IDrawToViewport_int_ drawToViewport;
	drawToViewport.m_pPointer = static_cast<IDrawToViewport *>(this);
	this->m_piViewport = renderer->CreateViewport2D(drawToViewport);
	if (this->m_piViewport.m_pPointer != nullptr) {
		CSystemConfig *config = (CSystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig];
		float yPos = vu0_from_bits(0x3e000000u);
		if ((int)config->GetDisplayAspect() == 2) {
			yPos = 0.0f;
		}
		((CPS2Viewport *)this->m_piViewport.m_pPointer)->SetViewportPosition(0.0f, yPos);
		CPS2Viewport *viewport = (CPS2Viewport *)this->m_piViewport.m_pPointer;
		float height = vu0_from_bits(0x3f400000u);
		if ((int)((CSystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig])->GetDisplayAspect() == 2) {
			height = 1.0f;
		}
		viewport->SetViewportSize(1.0f, height);
	}
	IFPSCounter *fps = (IFPSCounter *)hamster__CreateObject(EObjectType_FPSCounter);
	hamster__GetFactoryName(EObjectType_FPSCounter);
	this->m_piFPS.m_pPointer = fps;
	fps->Initialise();
	this->m_debugOption = 0;
	this->m_debugOffset = 0;
	this->m_piDebugInterface.m_pPointer = static_cast<IBaseDebugOptions *>(this);
	CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->RegisterCommand(command);
}

// 0x166478 CDebugOptions::~CDebugOptions
CDebugOptions::~CDebugOptions() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CDebugOptions *pToCopy;
	// struct CDebugOptions *from;
	// struct CDebugOptions *p;
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
	CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->UnregisterCommand(command);
	void_hamster__SHamsterDelete d;
	d = void_hamster__SHamsterDelete();
	d(this->m_piFPS.m_pPointer);
	((IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer])->DeleteViewport2D(this->m_piViewport);
}

// 0x166548 CDebugOptions::Step
void CDebugOptions::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bActive;
	for (SDebugOptionHandler *option = _13CDebugOptions_m_options; option < _13CDebugOptions_m_options + 15; option++) {
		if (strcasecmp("Take screenshot with R3", option->szName) == 0) {
			if (option->iValue != 0 && ((CGamepad *)_7hamster_g_aSingletons[ESingletonType_Gamepad])->IsPressed(GAMEPAD1, BUTTON_RIGHT_THUMB)) {
				IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
				IRendererDebugOptions *debugOptions = static_cast<IRendererDebugOptions *>(renderer);
				debugOptions->SetDebugOptionValue(0, 1);
			}
		}
		if (strcasecmp("PAD2 R3 toggles simulation", option->szName) == 0) {
			if (_7hamster_g_aSingletons[0x93] != nullptr && option->iValue != 0) {
				CGamepad *pad = (CGamepad *)_7hamster_g_aSingletons[ESingletonType_Gamepad];
				if (pad->IsPressed(GAMEPAD2, BUTTON_RIGHT_THUMB) && !pad->WasPressed(GAMEPAD2, BUTTON_RIGHT_THUMB)) {
					if (CDebugOptions__Step__bActive == false) {
						speed__SetMasterSpeedMultiplier(0.0f);
						CDebugOptions__Step__bActive = true;
					} else {
						speed__SetMasterSpeedMultiplier(1.0f);
						CDebugOptions__Step__bActive = false;
					}
				}
			}
		}
	}
}

// 0x1666c8 CDebugOptions::Draw
void CDebugOptions::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs fs;
	// uint128_t t2;
	// uint128_t t1;
	// struct MAm4 mat;
	// size_t characters;
	// size_t vehicles;
	CFontManager *font = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	FontSpecs fs;
	memset(&fs, 0, sizeof(fs));
	AP_SET4(fs.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	fs.fontType = (RI_HFONT)0;
	fs.textType = (RI_HTEXT)0;
	fs.x = 0.0f;
	fs.y = 0.0f;
	fs.w = 1.0f;
	fs.xScale = vu0_from_bits(0x3f400000u);
	fs.yScale = vu0_from_bits(0x3f400000u);
	fs.spacing = 0.0f;
	fs.justify = (EJustify)0;
	fs.flags = 0;
	const float kX = vu0_from_bits(0x3e700000u);
	const float kYVersion = vu0_from_bits(0x3f600001u);
	const float kYCamera = vu0_from_bits(0x3f52aaabu);
	const float kYFps = vu0_from_bits(0x3f455556u);
	char text[256];
	for (SDebugOptionHandler *option = _13CDebugOptions_m_options; option < _13CDebugOptions_m_options + 15; option++) {
		if (strcasecmp("Show Version", option->szName) == 0 && option->iValue != 0) {
			fs.x = kX;
			fs.y = kYVersion;
			fs.flags = 0;
			// the PS2 passes the format and its arguments to the variadic DebugPrint
			snprintf(text, sizeof(text), "%s", "Alpha 1.01 - Feb  6 2006 - 20:09:51");
			font->DebugPrint(piViewport, fs, text);
		} else if (strcasecmp("Show Camera", option->szName) == 0) {
			if (option->iValue != 0) {
				if (GameCamera::GetInstance() != nullptr) {
					MAm4 mat = GameCamera::GetInstance()->GetCameraMatrix();
					fs.flags = 2;
					fs.x = kX;
					fs.y = kYCamera;
					snprintf(text, sizeof(text), "%.1f : %.1f : %.1f", (double)AP_F4(mat.m_Matrix.col[3])[0], (double)AP_F4(mat.m_Matrix.col[3])[1], (double)AP_F4(mat.m_Matrix.col[3])[2]);
					font->DebugPrint(piViewport, fs, text);
				}
				continue;
			}
			goto afterCamera;
		} else {
		afterCamera:
			if (strcasecmp("Show FPS", option->szName) == 0) {
				IFPSCounter *fps = this->m_piFPS.m_pPointer;
				if (option->iValue == 0) {
					fps->Reset();
				} else {
					fps->FramePassed();
					float fpsValue = fps->GetFPS();
					fs.x = kX;
					fs.flags = 0;
					fs.y = kYFps;
					snprintf(text, sizeof(text), "%.2f fps", (double)fpsValue);
					font->DebugPrint(piViewport, fs, text);
				}
			} else if (strcasecmp("Show time", option->szName) == 0) {
				if (option->iValue != 0 && _7hamster_g_aSingletons[0xaf] != nullptr) {
					SLifeTime &lifeTime = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetLifeTime();
					fs.x = vu0_from_bits(0x3f000000u);
					fs.flags = 2;
					fs.y = vu0_from_bits(0x3f666666u);
					fs.justify = (EJustify)1;
					fs.w = vu0_from_bits(0x3ee66666u);
					int seconds = dbg_f2i(lifeTime.seconds - (float)dbg_f2i(lifeTime.seconds * vu0_from_bits(0x3c888889u)) * vu0_from_bits(0x42700000u));
					snprintf(text, sizeof(text), "%02d:%02d.%02d", lifeTime.hour, lifeTime.minute, seconds);
					font->Print(piViewport, fs, text);
					fs.flags = 0;
					fs.w = 1.0f;
					fs.justify = (EJustify)0;
				}
			} else if (strcasecmp("Show overstretched spool requests", option->szName) == 0 && option->iValue != 0 &&
			           _7hamster_g_aSingletons[0x4c] != nullptr &&
			           ((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->GetStatus() == SpoolStatus_Idle) {
				SpoolManager *spoolManager = (SpoolManager *)_7hamster_g_aSingletons[0x4b];
				size_t characters = spoolManager->GetNumOverstretchedSlotsRequired(SpooledPackageType_CharacterSkins);
				if (characters != 0) {
					fs.x = vu0_from_bits(0x3e200000u);
					fs.y = vu0_from_bits(0x3f155556u);
					snprintf(text, sizeof(text), "%d additional character slot(s) needed to fulfil requests", (int)characters);
					font->DebugPrint(piViewport, fs, text);
				}
				size_t vehicles = spoolManager->GetNumOverstretchedSlotsRequired(SpooledPackageType_Vehicles);
				if (vehicles != 0) {
					fs.x = vu0_from_bits(0x3e200000u);
					fs.y = vu0_from_bits(0x3f200001u);
					snprintf(text, sizeof(text), "%d additional vehicle slot(s) needed to fulfil requests", (int)vehicles);
					font->DebugPrint(piViewport, fs, text);
				}
			}
		}
	}
}

// 0x166c18 CDebugOptions::ProcessCommand
void CDebugOptions::ProcessCommand(char *szCommand, char *unused1) {
	// the PS2 compares the FIRST string ($5; $6 unused): dpl.h's parameter names are swapped
	// locals in the PS2 build (incl. inlined callees):
	// int debugOption;
	// unsigned int numOptions;
	// bool bUp;
	// bool bDown;
	// struct CDebugOptions *rhs;
	// struct CDebugOptions *from;
	// struct CDebugOptions *p;
	// struct IBaseDebugOptions *from;
	// uint index;
	// int maxVal;
	// int minVal;
	// int value;
	static const char *const optionCommands[10] = {"DebugOption0", "DebugOption1", "DebugOption2", "DebugOption3", "DebugOption4",
	                                                "DebugOption5", "DebugOption6", "DebugOption7", "DebugOption8", "DebugOption9"};
	int debugOption = -1;
	for (int i = 0; i < 10; i++) {
		if (strcasecmp(szCommand, optionCommands[i]) == 0) {
			debugOption = i;
			break;
		}
	}
	if (-1 < debugOption) {
		IBaseDebugOptions *iface = this->m_piDebugInterface.m_pPointer;
		unsigned int index = (unsigned int)(debugOption + this->m_debugOffset);
		unsigned int numOptions = iface->GetNumberDebugOptions();
		CGameMenuLink *menu = (CGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink];
		if (index < numOptions) {
			iface = this->m_piDebugInterface.m_pPointer;
			int value = iface->GetDebugOptionValue(index);
			menu->SetValue(value);
			iface = this->m_piDebugInterface.m_pPointer;
			char *name = iface->GetDebugOptionName(index);
			menu->SetDebugText(name);
		}
	}
	if (strcasecmp(szCommand, "DebugOption_Renderer") == 0) {
		this->m_debugOffset = 0;
		this->m_debugOption = 0;
		IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
		IBaseDebugOptions *rendererOptions = nullptr;
		if (renderer != nullptr) {
			rendererOptions = static_cast<IRendererDebugOptions *>(renderer);
		}
		this->m_piDebugInterface.m_pPointer = rendererOptions;
	} else if (strcasecmp(szCommand, "DebugOptions_Game") == 0) {
		this->m_piDebugInterface.m_pPointer = static_cast<IBaseDebugOptions *>(this);
		this->m_debugOffset = 0;
		this->m_debugOption = 0;
	}
	unsigned int numOptions = this->m_piDebugInterface.m_pPointer->GetNumberDebugOptions();
	if (strcasecmp(szCommand, "DebugOption_Next") == 0) {
		unsigned int next = this->m_debugOption + 1;
		this->m_debugOption = next;
		if (9 < next) {
			this->m_debugOption = 0;
			int offset = this->m_debugOffset + 10;
			this->m_debugOffset = offset;
			if ((int)(numOptions - 1) < offset) {
				this->m_debugOffset = 0;
			}
		}
	} else if (strcasecmp(szCommand, "DebugOption_Prev") == 0) {
		if (this->m_debugOption == 0) {
			this->m_debugOption = 9;
			int offset = this->m_debugOffset - 10;
			this->m_debugOffset = offset;
			if (offset < 0) {
				this->m_debugOffset = ((int)(numOptions - 1) / 10) * 10;
			}
		} else {
			this->m_debugOption = this->m_debugOption - 1;
		}
	}
	bool bDown = false;
	bool bUp = strcasecmp(szCommand, "DO0Up") == 0;
	if (!bUp) {
		bDown = strcasecmp(szCommand, "DO0Down") == 0;
		if (!bDown) {
			return;
		}
	}
	numOptions = this->m_piDebugInterface.m_pPointer->GetNumberDebugOptions();
	if (this->m_debugOption < numOptions) {
		IBaseDebugOptions *iface = this->m_piDebugInterface.m_pPointer;
		unsigned int index = this->m_debugOption + this->m_debugOffset;
		int maxVal = iface->GetDebugOptionMax(index);
		iface = this->m_piDebugInterface.m_pPointer;
		int minVal = iface->GetDebugOptionMin(index);
		iface = this->m_piDebugInterface.m_pPointer;
		int value = iface->GetDebugOptionValue(index);
		if (bUp) {
			iface = this->m_piDebugInterface.m_pPointer;
			value = value + 1;
			if (maxVal < value) {
				value = minVal;
			}
			iface->SetDebugOptionValue(index, value);
		}
		if (bDown) {
			iface = this->m_piDebugInterface.m_pPointer;
			int newValue = value - 1;
			if (newValue < minVal) {
				newValue = maxVal;
			}
			iface->SetDebugOptionValue(index, newValue);
		}
	}
}

// 0x1671b0 CDebugOptions::GetNumOptions
uint32 CDebugOptions::GetNumOptions() {
  return 0xf;
}

// 0x1671b8 CDebugOptions::GetOptionName
char *CDebugOptions::GetOptionName(uint32 option) {
  return _13CDebugOptions_m_options[option].szName;
}

// 0x1671d0 CDebugOptions::GetOptionValueI32
int32 CDebugOptions::GetOptionValueI32(uint32 option) {
  return _13CDebugOptions_m_options[option].iValue;
}

// 0x1671e8 CDebugOptions::GetNamedOptionValueI32
int32 CDebugOptions::GetNamedOptionValueI32(char *optionName) {
	for (SDebugOptionHandler *option = _13CDebugOptions_m_options; option < _13CDebugOptions_m_options + 15; option++) {
		if (strcasecmp(option->szName, optionName) == 0) {
			return option->iValue;
		}
	}
	return 0;
}

// 0x167260 CDebugOptions::GetNumberDebugOptions
unsigned int CDebugOptions::GetNumberDebugOptions() {
  return 0xf;
}

// 0x167268 CDebugOptions::GetDebugOptionName
char *CDebugOptions::GetDebugOptionName(unsigned int index) {
  return _13CDebugOptions_m_options[index].szName;
}

// 0x167280 CDebugOptions::GetDebugOptionMin
int CDebugOptions::GetDebugOptionMin(unsigned int index) {
  return _13CDebugOptions_m_options[index].nMin;
}

// 0x167298 CDebugOptions::GetDebugOptionMax
int CDebugOptions::GetDebugOptionMax(unsigned int index) {
  return _13CDebugOptions_m_options[index].nMax;
}

// 0x1672b0 CDebugOptions::GetDebugOptionValue
int CDebugOptions::GetDebugOptionValue(unsigned int index) {
  return _13CDebugOptions_m_options[index].iValue;
}

// 0x1672c8 CDebugOptions::SetDebugOptionValue
void CDebugOptions::SetDebugOptionValue(unsigned int index, int value) {
  _13CDebugOptions_m_options[index].iValue = value;
  return;
}

