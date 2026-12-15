// Pad input for the PC build: keyboard + SDL gamepads -> the DualShock 2 data the game reads through libpad2
// (scePad2Read / scePad2GetButtonInfo in pc/platform/sdk.cpp). One value per libpad2 button index:
//   0 SELECT 1 L3 2 R3 3 START 4 UP 5 RIGHT 6 DOWN 7 LEFT 8 L2 9 R2 10 L1 11 R1 12 TRIANGLE 13 CIRCLE 14 CROSS
//   15 SQUARE (digital: 1 pressed)   0x10 RX 0x11 RY 0x12 LX 0x13 LY (0..255, 0x80 centre)
//   0x14 RIGHT 0x15 LEFT 0x16 UP 0x17 DOWN 0x18 TRIANGLE 0x19 CIRCLE 0x1a CROSS 0x1b SQUARE 0x1c L1 0x1d R1
//   0x1e L2 0x1f R2 (pressure 0..255)
// Keyboard: arrows = D-pad + left stick, Enter = START, Backspace = SELECT, Space/Z = CROSS, X = CIRCLE,
// C = SQUARE, V/Esc = TRIANGLE, Q/E = L1/R1, 1/3 = L2/R2, IJKL = right stick.
// DPL_PC_PRESS="frame:button[:frames],...": scripted presses (button names as below), for automated runs.
#include <SDL3/SDL.h>
#include "pc_fpmode.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "../rt/sys_alloc.h"

namespace pcgl { uint64_t frame_number(); }

namespace {

enum Btn { SELECT, L3, R3, START, UP, RIGHT, DOWN, LEFT, L2, R2, L1, R1, TRIANGLE, CIRCLE, CROSS, SQUARE, NUM_BTN };
const char *kNames[NUM_BTN] = {"select", "l3", "r3", "start", "up", "right", "down", "left",
		"l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square"};
// pressure index of a digital button, or -1
const int kPressure[NUM_BTN] = {-1, -1, -1, -1, 0x16, 0x14, 0x17, 0x15, 0x1e, 0x1f, 0x1c, 0x1d, 0x18, 0x19, 0x1a, 0x1b};

struct Press { uint64_t frame, frames; int button; };
std::vector<Press> &script() {
	static std::vector<Press> v;
	static bool parsed = false;
	if (!parsed) {
		parsed = true;
		if (const char *s = getenv("DPL_PC_PRESS")) {
			std::string all = s;
			size_t pos = 0;
			while (pos < all.size()) {
				size_t end = all.find(',', pos);
				std::string item = all.substr(pos, end == std::string::npos ? std::string::npos : end - pos);
				pos = end == std::string::npos ? all.size() : end + 1;
				size_t c1 = item.find(':');
				if (c1 == std::string::npos) continue;
				size_t c2 = item.find(':', c1 + 1);
				Press p{strtoull(item.c_str(), nullptr, 10), 6, -1};
				std::string name = item.substr(c1 + 1, c2 == std::string::npos ? std::string::npos : c2 - c1 - 1);
				if (c2 != std::string::npos) p.frames = strtoull(item.c_str() + c2 + 1, nullptr, 10);
				for (int b = 0; b < NUM_BTN; b++)
					if (name == kNames[b]) p.button = b;
				if (p.button >= 0) v.push_back(p);
			}
		}
	}
	return v;
}

SDL_Gamepad *gamepad(int port) {
	static SDL_Gamepad *pads[2] = {};
	static bool init = false;
	if (!init) {
		init = true;
		pcfp::HostFp hostFp;   // SDL's joystick threads start in the host FP mode (pc_fpmode.h)
		SDL_InitSubSystem(SDL_INIT_GAMEPAD);
	}
	if (pads[port] && !SDL_GamepadConnected(pads[port])) {
		SDL_CloseGamepad(pads[port]);
		pads[port] = nullptr;
	}
	if (!pads[port]) {
		int n = 0;
		SDL_JoystickID *ids = SDL_GetGamepads(&n);
		if (ids && port < n) pads[port] = SDL_OpenGamepad(ids[port]);
		SDL_free(ids);
	}
	return pads[port];
}

uint8_t axis8(int16_t v) { return (uint8_t)((v + 32768) >> 8); }

}  // namespace

// 32 values, one per libpad2 button index. Returns false when nothing is connected to the port.
extern "C" bool pc_input_read(int port, uint8_t out[32]) {
	pcrt::SysHeapScope sysHeap;   // the press script: not in the game arena (sys_alloc.h)
	memset(out, 0, 32);
	out[0x10] = out[0x11] = out[0x12] = out[0x13] = 0x80;
	bool down[NUM_BTN] = {};
	bool connected = port == 0;   // the keyboard is pad 1
	if (port == 0 && SDL_WasInit(SDL_INIT_VIDEO)) {
		const bool *k = SDL_GetKeyboardState(nullptr);
		down[UP] = k[SDL_SCANCODE_UP];
		down[DOWN] = k[SDL_SCANCODE_DOWN];
		down[LEFT] = k[SDL_SCANCODE_LEFT];
		down[RIGHT] = k[SDL_SCANCODE_RIGHT];
		down[START] = k[SDL_SCANCODE_RETURN];
		down[SELECT] = k[SDL_SCANCODE_BACKSPACE];
		down[CROSS] = k[SDL_SCANCODE_SPACE] || k[SDL_SCANCODE_Z];
		down[CIRCLE] = k[SDL_SCANCODE_X];
		down[SQUARE] = k[SDL_SCANCODE_C];
		down[TRIANGLE] = k[SDL_SCANCODE_V] || k[SDL_SCANCODE_ESCAPE];
		down[L1] = k[SDL_SCANCODE_Q];
		down[R1] = k[SDL_SCANCODE_E];
		down[L2] = k[SDL_SCANCODE_1];
		down[R2] = k[SDL_SCANCODE_3];
		if (down[LEFT]) out[0x12] = 0x00;
		if (down[RIGHT]) out[0x12] = 0xff;
		if (down[UP]) out[0x13] = 0x00;
		if (down[DOWN]) out[0x13] = 0xff;
		if (k[SDL_SCANCODE_J]) out[0x10] = 0x00;
		if (k[SDL_SCANCODE_L]) out[0x10] = 0xff;
		if (k[SDL_SCANCODE_I]) out[0x11] = 0x00;
		if (k[SDL_SCANCODE_K]) out[0x11] = 0xff;
	}
	if (SDL_WasInit(SDL_INIT_VIDEO))
		if (SDL_Gamepad *g = gamepad(port)) {
			connected = true;
			static const SDL_GamepadButton map[NUM_BTN] = {SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_LEFT_STICK,
					SDL_GAMEPAD_BUTTON_RIGHT_STICK, SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_DPAD_UP,
					SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_BUTTON_DPAD_LEFT,
					SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
					SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_EAST,
					SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST};
			for (int b = 0; b < NUM_BTN; b++)
				if (map[b] != SDL_GAMEPAD_BUTTON_INVALID && SDL_GetGamepadButton(g, map[b])) down[b] = true;
			int16_t lt = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER), rt = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
			if (lt > 8000) down[L2] = true;
			if (rt > 8000) down[R2] = true;
			out[0x12] = axis8(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX));
			out[0x13] = axis8(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY));
			out[0x10] = axis8(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHTX));
			out[0x11] = axis8(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHTY));
		}
	if (port == 0) {
		uint64_t f = pcgl::frame_number();
		bool scripted[NUM_BTN] = {};
		for (const Press &p : script())
			if (f >= p.frame && f < p.frame + p.frames) down[p.button] = scripted[p.button] = true;
		// scripted directions also push the left stick, like the keyboard arrows (driving steers with the stick)
		if (scripted[LEFT]) out[0x12] = 0x00;
		if (scripted[RIGHT]) out[0x12] = 0xff;
		if (scripted[UP]) out[0x13] = 0x00;
		if (scripted[DOWN]) out[0x13] = 0xff;
	}
	for (int b = 0; b < NUM_BTN; b++) {
		out[b] = down[b] ? 1 : 0;
		if (kPressure[b] >= 0) out[kPressure[b]] = down[b] ? 0xff : 0;
	}
	return connected;
}
