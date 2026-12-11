// SDL3 + OpenGL 3.3 core device for the PC build (see gl_device.h).
#include "gl_device.h"

#include <SDL3/SDL.h>
#include <epoxy/gl.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>

extern "C" void pc_raise_intc(int cause);

namespace pcgl {
namespace {

SDL_Window *g_window = nullptr;
SDL_GLContext g_ctx = nullptr;
int g_ps2W = 640, g_ps2H = 448;
int g_vpX = 0, g_vpY = 0, g_vpW = 1, g_vpH = 1;   // the PS2 picture inside the window
uint64_t g_frame = 0;
uint64_t g_lastPresentNs = 0;

GLuint g_prog2d = 0, g_vao = 0, g_vbo = 0, g_white = 0;
GLint g_uScreen = -1, g_uTex = -1;
std::unordered_map<const void *, GLuint> g_textures;

const char *kVs2d = R"(#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec4 aCol;
uniform vec2 uScreen;
out vec2 vUV;
out vec4 vCol;
void main() {
	vec2 ndc = vec2(aPos.x / uScreen.x * 2.0 - 1.0, 1.0 - aPos.y / uScreen.y * 2.0);
	gl_Position = vec4(ndc, 0.0, 1.0);
	vUV = aUV;
	vCol = aCol;
})";
// PS2 modulate: colour = texel * vertex * 2 (0x80 = 1.0), alpha likewise
const char *kFs2d = R"(#version 330 core
in vec2 vUV;
in vec4 vCol;
uniform sampler2D uTex;
out vec4 oCol;
void main() {
	vec4 t = texture(uTex, vUV);
	// GS modulate: (texel * vertex) >> 7 on 0..255 values; alpha 0x80 = 1.0 in the blend
	vec3 rgb = t.rgb * vCol.rgb * (255.0 / 128.0);
	float a = t.a * vCol.a * (255.0 / 128.0) * (255.0 / 128.0);
	oCol = vec4(clamp(rgb, 0.0, 1.0), clamp(a, 0.0, 1.0));
})";

GLuint compile(GLenum type, const char *src) {
	GLuint s = glCreateShader(type);
	glShaderSource(s, 1, &src, nullptr);
	glCompileShader(s);
	GLint ok = 0;
	glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
	if (!ok) {
		char log[2048];
		glGetShaderInfoLog(s, sizeof log, nullptr, log);
		fprintf(stderr, "dpl_pc: shader: %s\n", log);
		abort();
	}
	return s;
}
GLuint link(const char *vs, const char *fs) {
	GLuint p = glCreateProgram();
	glAttachShader(p, compile(GL_VERTEX_SHADER, vs));
	glAttachShader(p, compile(GL_FRAGMENT_SHADER, fs));
	glLinkProgram(p);
	GLint ok = 0;
	glGetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[2048];
		glGetProgramInfoLog(p, sizeof log, nullptr, log);
		fprintf(stderr, "dpl_pc: program: %s\n", log);
		abort();
	}
	return p;
}

uint64_t now_ns() { return SDL_GetTicksNS(); }

void pump_events() {
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		if (e.type == SDL_EVENT_QUIT) {
			fprintf(stderr, "dpl_pc: window closed\n");
			exit(0);
		}
	}
}

}  // namespace

void init(int ps2Width, int ps2Height) {
	if (g_window) return;
	set_ps2_screen(ps2Width, ps2Height);
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
		fprintf(stderr, "dpl_pc: SDL_Init: %s\n", SDL_GetError());
		exit(1);
	}
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
	g_window = SDL_CreateWindow("Driver: Parallel Lines", 1280, 960, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
	if (!g_window) {
		fprintf(stderr, "dpl_pc: SDL_CreateWindow: %s\n", SDL_GetError());
		exit(1);
	}
	g_ctx = SDL_GL_CreateContext(g_window);
	if (!g_ctx) {
		fprintf(stderr, "dpl_pc: SDL_GL_CreateContext: %s\n", SDL_GetError());
		exit(1);
	}
	SDL_GL_MakeCurrent(g_window, g_ctx);
	SDL_GL_SetSwapInterval(1);
	fprintf(stderr, "dpl_pc: OpenGL %s (%s)\n", (const char *)glGetString(GL_VERSION), (const char *)glGetString(GL_RENDERER));

	g_prog2d = link(kVs2d, kFs2d);
	g_uScreen = glGetUniformLocation(g_prog2d, "uScreen");
	g_uTex = glGetUniformLocation(g_prog2d, "uTex");
	glGenVertexArrays(1, &g_vao);
	glGenBuffers(1, &g_vbo);
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (void *)offsetof(Vertex2D, x));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (void *)offsetof(Vertex2D, u));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex2D), (void *)offsetof(Vertex2D, r));
	uint32_t white = 0x80808080u;   // texel 0.5 * 2 = 1.0 under the modulate rule
	glGenTextures(1, &g_white);
	glBindTexture(GL_TEXTURE_2D, g_white);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	g_lastPresentNs = now_ns();
}

void set_ps2_screen(int ps2Width, int ps2Height) {
	if (ps2Width > 0) g_ps2W = ps2Width;
	if (ps2Height > 0) g_ps2H = ps2Height;
}

void begin_frame() {
	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(g_window, &w, &h);
	// keep the PS2 4:3 picture, letterboxed
	int vw = w, vh = w * 3 / 4;
	if (vh > h) { vh = h; vw = h * 4 / 3; }
	glViewport(0, 0, w, h);
	glDisable(GL_SCISSOR_TEST);
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	g_vpX = (w - vw) / 2;
	g_vpY = (h - vh) / 2;
	g_vpW = vw;
	g_vpH = vh;
	glViewport(g_vpX, g_vpY, vw, vh);
}

void set_scissor(int x0, int y0, int x1, int y1) {
	float sx = (float)g_vpW / (float)g_ps2W, sy = (float)g_vpH / (float)g_ps2H;
	int gx0 = g_vpX + (int)(x0 * sx), gx1 = g_vpX + (int)((x1 + 1) * sx);
	int gy0 = g_vpY + g_vpH - (int)((y1 + 1) * sy), gy1 = g_vpY + g_vpH - (int)(y0 * sy);
	glEnable(GL_SCISSOR_TEST);
	glScissor(gx0, gy0, gx1 - gx0, gy1 - gy0);
}

namespace {
// DPL_PC_SHOT=N[,M...]: save the picture of frame N as shot_N.png in the working folder; DPL_PC_EXIT_AFTER=N: quit
void screenshot_if_asked() {
	static const char *shots = getenv("DPL_PC_SHOT");
	if (shots) {
		for (const char *p = shots; *p;) {
			char *end;
			unsigned long long n = strtoull(p, &end, 10);
			if (end == p) break;
			if (n == g_frame) {
				std::vector<uint8_t> px((size_t)g_vpW * g_vpH * 4);
				glReadBuffer(GL_BACK);
				glReadPixels(g_vpX, g_vpY, g_vpW, g_vpH, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
				SDL_Surface *s = SDL_CreateSurface(g_vpW, g_vpH, SDL_PIXELFORMAT_ABGR8888);
				for (int y = 0; y < g_vpH; y++)
					memcpy((uint8_t *)s->pixels + (size_t)y * s->pitch, px.data() + (size_t)(g_vpH - 1 - y) * g_vpW * 4, (size_t)g_vpW * 4);
				char name[64];
				snprintf(name, sizeof name, "shot_%llu.png", n);
				SDL_SavePNG(s, name);
				SDL_DestroySurface(s);
				fprintf(stderr, "dpl_pc: saved %s\n", name);
			}
			p = *end ? end + 1 : end;
		}
	}
	static const char *exitAfter = getenv("DPL_PC_EXIT_AFTER");
	if (exitAfter && g_frame >= strtoull(exitAfter, nullptr, 10)) exit(0);
}
}  // namespace

void end_frame() {
	screenshot_if_asked();
	SDL_GL_SwapWindow(g_window);
	pump_events();
	// pace to the PS2's 59.94 Hz vsync (the swap interval may be another rate, or off)
	const uint64_t period = 16683333;
	uint64_t t = now_ns();
	if (t - g_lastPresentNs < period) SDL_DelayNS(period - (t - g_lastPresentNs));
	g_lastPresentNs = now_ns();
	g_frame++;
	pc_raise_intc(2);   // INTC_VBLANK_S: the renderer's vsync handler (frame counter, game time)
}

uint32_t texture(const void *key, int w, int h, const uint32_t *rgba, bool clampU, bool clampV, bool bilinear) {
	GLuint t = 0;
	auto it = g_textures.find(key);
	if (it != g_textures.end()) t = it->second;
	else {
		glGenTextures(1, &t);
		g_textures[key] = t;
	}
	glBindTexture(GL_TEXTURE_2D, t);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, bilinear ? GL_LINEAR : GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, bilinear ? GL_LINEAR : GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clampU ? GL_CLAMP_TO_EDGE : GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clampV ? GL_CLAMP_TO_EDGE : GL_REPEAT);
	return t;
}
uint32_t find_texture(const void *key) {
	auto it = g_textures.find(key);
	return it == g_textures.end() ? 0 : it->second;
}
void forget_texture(const void *key) {
	auto it = g_textures.find(key);
	if (it == g_textures.end()) return;
	glDeleteTextures(1, &it->second);
	g_textures.erase(it);
}

void draw_triangles_2d(const Vertex2D *v, int count, uint32_t tex, Blend blend) {
	if (count <= 0) return;
	glUseProgram(g_prog2d);
	glUniform2f(g_uScreen, (float)g_ps2W, (float)g_ps2H);
	glUniform1i(g_uTex, 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex ? tex : g_white);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	switch (blend) {
	case Blend::Opaque: glDisable(GL_BLEND); break;
	case Blend::Alpha: glEnable(GL_BLEND); glBlendEquation(GL_FUNC_ADD); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); break;
	case Blend::Additive: glEnable(GL_BLEND); glBlendEquation(GL_FUNC_ADD); glBlendFunc(GL_SRC_ALPHA, GL_ONE); break;
	case Blend::Subtractive: glEnable(GL_BLEND); glBlendEquation(GL_FUNC_REVERSE_SUBTRACT); glBlendFunc(GL_SRC_ALPHA, GL_ONE); break;
	}
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(count * sizeof(Vertex2D)), v, GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, count);
}

uint64_t frame_number() { return g_frame; }

}  // namespace pcgl
