// STATUS: PORTED
// note (2026-12-11): tester now passes the 8-byte pmf in its register (DImode) and __delta/__index match; the only diff left is __pfn: a random 32-bit garbage function pointer in the input that no native function maps to (port 0x0)
// bucket: manual   PS2 file: other/SDK/boost/boost/bind/bind_mf_cc.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/boost/boost/bind/bind_mf_cc.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c2890 boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list_av_2<boost::arg<1>, hamster::CAutoPtr<IViewport, int> >::type> boost::bind<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int>, boost::arg<1>, hamster::CAutoPtr<IViewport, int> >
struct bind_t_void_boost___mfi__cmf1_void_IDrawToViewport_hamster__CAutoPtr_IViewport_int____boost___bi__list2_boost__arg_1__boost___bi__value_hamster__CAutoPtr_IViewport_int_______ boost___bi__bind_t_void__boost___mfi__cmf1_void__IDrawToViewport__hamster__CAutoPtr_IViewport__int_____boost___bi__list_av_2_boost__arg_1___hamster__CAutoPtr_IViewport__int_____type__boost__bind_void__IDrawToViewport__hamster__CAutoPtr_IViewport__int___boost__arg_1___hamster__CAutoPtr_IViewport__int___(dpl_anon_1 f, struct arg_1_ a1, struct CAutoPtr_IViewport_int_ a2) {
	// locals in the PS2 build (incl. inlined callees):
	// dpl_anon_1 f;
	// struct cmf1_void_IDrawToViewport_hamster__CAutoPtr_IViewport_int___ f;
	// PS2 asm: copies the 8-byte member pointer f into f_, the arg<1> placeholder is empty, a2 goes to l_.a2_
	struct bind_t_void_boost___mfi__cmf1_void_IDrawToViewport_hamster__CAutoPtr_IViewport_int____boost___bi__list2_boost__arg_1__boost___bi__value_hamster__CAutoPtr_IViewport_int_______ r{};
	r.f_.f_.__delta = f.__delta;
	r.f_.f_.__index = f.__index;
	memcpy(&r.f_.f_.__pfn_or_delta2, &f.__pfn_or_delta2, sizeof(f.__pfn_or_delta2));
	r.l_.a2_.t_ = a2;
	return r;
}

// 0x3c8a40 boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list_av_3<boost::arg<1>, char *, char *>::type> boost::bind<void, IUserCommand, char *, char *, boost::arg<1>, char *, char *>
struct bind_t_void_boost___mfi__mf2_void_IUserCommand_const_char___const_char____boost___bi__list3_boost__arg_1__boost___bi__value_const_char____boost___bi__value_const_char_______ boost___bi__bind_t_void__boost___mfi__mf2_void__IUserCommand__char____char_____boost___bi__list_av_3_boost__arg_1___char____char_____type__boost__bind_void__IUserCommand__char____char____boost__arg_1___char____char___(dpl_anon_1 f, struct arg_1_ a1, char *a2, char *a3) {
	// locals in the PS2 build (incl. inlined callees):
	// dpl_anon_1 f;
	// struct mf2_void_IUserCommand_const_char___const_char___ f;
	// PS2 asm: f into f_, a1 is an empty placeholder, a2 and a3 into l_.a2_ and l_.a3_
	struct bind_t_void_boost___mfi__mf2_void_IUserCommand_const_char___const_char____boost___bi__list3_boost__arg_1__boost___bi__value_const_char____boost___bi__value_const_char_______ r{};
	r.f_.f_.__delta = f.__delta;
	r.f_.f_.__index = f.__index;
	memcpy(&r.f_.f_.__pfn_or_delta2, &f.__pfn_or_delta2, sizeof(f.__pfn_or_delta2));
	r.l_.a2_.t_ = a2;
	r.l_.a3_.t_ = a3;
	return r;
}

