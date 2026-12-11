// ps2_sdk.h: the Sony SDK / EE kernel entry points that the translated PS2-only functions call.
// Default: each call does nothing and returns 0 (null for pointers). That is what the behaviour tester's
// emulator does for every Sony function (StubKind::Ignore: $v0 = 0, no side effects). A PC platform layer
// (files, memory card, pads, IOP modules...) defines DPL_SDK_BACKEND and supplies real functions with the
// same names.
// The arguments are taken generically: the PS2 prototypes are listed beside each one. A call site keeps
// exactly the original arguments, in the original order.
#pragma once
#include <cstdint>
#include <type_traits>

#if defined(DPL_PC_BUILD)
// Standalone PC build: every entry point forwards to `pcsdk_<name>(argc, args)` (pc/platform/sdk.cpp), with each
// argument widened to 64 bits (pointers as addresses) and the result converted back.
namespace dpl_pcsdk {
template <class T> inline int64_t arg(T &&x) {
	using U = std::remove_cv_t<std::remove_reference_t<T>>;
	if constexpr (std::is_pointer_v<U> || std::is_array_v<U>) return (int64_t)(intptr_t)(x);
	else if constexpr (std::is_null_pointer_v<U>) return 0;
	else return (int64_t)(x);
}
template <class R> inline R ret(int64_t v) {
	if constexpr (std::is_pointer_v<R>) return (R)(intptr_t)v;
	else return (R)v;
}
}  // namespace dpl_pcsdk
#define DPL_SDK_FN(ret_t, name) \
	extern "C" int64_t pcsdk_##name(int argc, const int64_t *argv); \
	template <class... A> inline ret_t name(A &&...x) { \
		const int64_t a[] = {0, dpl_pcsdk::arg(x)...}; \
		return dpl_pcsdk::ret<ret_t>(pcsdk_##name((int)sizeof...(A), a + 1)); \
	}
#define DPL_SDK_VOID(name) \
	extern "C" int64_t pcsdk_##name(int argc, const int64_t *argv); \
	template <class... A> inline void name(A &&...x) { \
		const int64_t a[] = {0, dpl_pcsdk::arg(x)...}; \
		pcsdk_##name((int)sizeof...(A), a + 1); \
	}
#elif !defined(DPL_SDK_BACKEND)
#define DPL_SDK_FN(ret, name) \
	template <class... A> inline ret name(A &&...) { return static_cast<ret>(0); }
#define DPL_SDK_VOID(name) \
	template <class... A> inline void name(A &&...) {}
#else
#define DPL_SDK_FN(ret, name) template <class... A> ret name(A &&...);
#define DPL_SDK_VOID(name) template <class... A> void name(A &&...);
#endif

// EE kernel
DPL_SDK_VOID(FlushCache)                 // void FlushCache(int operation)
DPL_SDK_FN(int, AddIntcHandler)          // int AddIntcHandler(int cause, int (*handler)(int), int next)
DPL_SDK_FN(int, RemoveIntcHandler)       // int RemoveIntcHandler(int cause, int handler_id)
DPL_SDK_FN(int, EnableIntc)              // int EnableIntc(int cause)
DPL_SDK_FN(int, DisableIntc)             // int DisableIntc(int cause)
DPL_SDK_FN(int, DIntr)                   // int DIntr(void)
DPL_SDK_FN(int, EIntr)                   // int EIntr(void)
DPL_SDK_FN(int, CreateSema)              // int CreateSema(struct SemaParam *)
// libdma / libgraph / libipu
DPL_SDK_FN(int, sceDmaReset)             // int sceDmaReset(int mode)
DPL_SDK_VOID(sceGsResetPath)             // void sceGsResetPath(void)
DPL_SDK_VOID(sceGsResetGraph)            // void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
DPL_SDK_VOID(sceGsSetDefDispEnv)         // void sceGsSetDefDispEnv(sceGsDispEnv *, short psm, short w, short h, short dx, short dy)
DPL_SDK_VOID(sceIpuInit)                 // void sceIpuInit(void)
DPL_SDK_FN(int, sceIpuSync)              // int sceIpuSync(int mode, unsigned short timeout)
// libcdvd
DPL_SDK_FN(int, sceCdInit)               // int sceCdInit(int init_mode)
DPL_SDK_FN(int, sceCdMmode)              // int sceCdMmode(int media)
DPL_SDK_FN(int, sceCdSync)               // int sceCdSync(int mode)
DPL_SDK_FN(int, sceCdDiskReady)          // int sceCdDiskReady(int mode)
DPL_SDK_FN(int, sceCdReadClock)          // int sceCdReadClock(sceCdCLOCK *)
DPL_SDK_FN(int, sceCdSeek)               // int sceCdSeek(unsigned int lbn)
DPL_SDK_FN(int, sceCdSearchFile)         // int sceCdSearchFile(sceCdlFILE *, const char *name)
DPL_SDK_FN(int, sceCdRead)               // int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *)
DPL_SDK_FN(int, sceCdReadIOPm)           // int sceCdReadIOPm(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *)
DPL_SDK_FN(int, sceCdGetError)           // int sceCdGetError(void)
DPL_SDK_FN(int, sceCdGetDiskType)        // int sceCdGetDiskType(void)
DPL_SDK_FN(int, sceCdBreak)              // int sceCdBreak(void)
// sifdev (host / cdrom files through the IOP)
DPL_SDK_FN(int, sceOpen)                 // int sceOpen(const char *filename, int flag, ...)
DPL_SDK_FN(int, sceClose)                // int sceClose(int fd)
DPL_SDK_FN(int, sceRead)                 // int sceRead(int fd, void *buf, int nbyte)
DPL_SDK_FN(int, sceWrite)                // int sceWrite(int fd, const void *buf, int nbyte)
DPL_SDK_FN(int, sceLseek)                // int sceLseek(int fd, int offset, int where)
DPL_SDK_FN(int, sceRemove)               // int sceRemove(const char *filename)
DPL_SDK_FN(int, sceFsReset)              // int sceFsReset(void)
// sif / sifrpc / IOP
DPL_SDK_VOID(sceSifInitRpc)              // void sceSifInitRpc(unsigned int mode)
DPL_SDK_FN(int, sceSifBindRpc)           // int sceSifBindRpc(sceSifClientData *, unsigned int request, unsigned int mode)
DPL_SDK_FN(int, sceSifCallRpc)           // int sceSifCallRpc(sceSifClientData *, unsigned int fno, unsigned int mode, void *send, int ssize, void *recv, int rsize, sceSifEndFunc, void *)
DPL_SDK_FN(int, sceSifCheckStatRpc)      // int sceSifCheckStatRpc(sceSifRpcData *)
DPL_SDK_FN(unsigned int, sceSifSetDma)   // unsigned int sceSifSetDma(sceSifDmaData *, int len)
DPL_SDK_FN(int, sceSifDmaStat)           // int sceSifDmaStat(unsigned int id)
DPL_SDK_FN(int, sceSifSyncIop)           // int sceSifSyncIop(void)
DPL_SDK_FN(int, sceSifRebootIop)         // int sceSifRebootIop(const char *img)
DPL_SDK_FN(int, sceSifInitIopHeap)       // int sceSifInitIopHeap(void)
DPL_SDK_FN(void *, sceSifAllocIopHeap)   // void *sceSifAllocIopHeap(unsigned int size)
DPL_SDK_FN(int, sceSifFreeIopHeap)       // int sceSifFreeIopHeap(void *)
DPL_SDK_FN(int, sceSifLoadModule)        // int sceSifLoadModule(const char *filename, int args, const char *argp)
DPL_SDK_FN(int, sceSifLoadModuleBuffer)  // int sceSifLoadModuleBuffer(const void *addr, int args, const char *argp)
// libmc (memory card)
DPL_SDK_FN(int, sceMcInit)               // int sceMcInit(void)
DPL_SDK_FN(int, sceMcEnd)                // int sceMcEnd(void)
DPL_SDK_FN(int, sceMcOpen)               // int sceMcOpen(int port, int slot, const char *name, int mode)
DPL_SDK_FN(int, sceMcClose)              // int sceMcClose(int fd)
DPL_SDK_FN(int, sceMcRead)               // int sceMcRead(int fd, void *buf, int size)
DPL_SDK_FN(int, sceMcWrite)              // int sceMcWrite(int fd, const void *buf, int size)
DPL_SDK_FN(int, sceMcSync)               // int sceMcSync(int mode, int *cmd, int *result)
DPL_SDK_FN(int, sceMcMkdir)              // int sceMcMkdir(int port, int slot, const char *name)
DPL_SDK_FN(int, sceMcGetDir)             // int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *)
DPL_SDK_FN(int, sceMcFormat)             // int sceMcFormat(int port, int slot)
DPL_SDK_FN(int, sceMcDelete)             // int sceMcDelete(int port, int slot, const char *name)
DPL_SDK_FN(int, sceMcRename)             // int sceMcRename(int port, int slot, const char *org, const char *new_name)
DPL_SDK_FN(int, sceMcSetFileInfo)        // int sceMcSetFileInfo(int port, int slot, const char *name, const char *info, unsigned int valid)
DPL_SDK_FN(int, sceMcGetInfo)            // int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
DPL_SDK_FN(int, sceMcGetEntSpace)        // int sceMcGetEntSpace(int port, int slot, const char *path)
// libpad2 / libvib / libdbc
DPL_SDK_FN(int, scePad2Init)             // int scePad2Init(int mode)
DPL_SDK_FN(int, scePad2End)              // int scePad2End(void)
DPL_SDK_FN(int, scePad2CreateSocket)     // int scePad2CreateSocket(scePad2SocketParam *, void *addr)
DPL_SDK_FN(int, scePad2DeleteSocket)     // int scePad2DeleteSocket(int socket)
DPL_SDK_FN(int, scePad2Read)             // int scePad2Read(int socket, unsigned char *data)
DPL_SDK_FN(int, scePad2GetState)         // int scePad2GetState(int socket)
DPL_SDK_FN(int, scePad2GetButtonProfile) // int scePad2GetButtonProfile(int socket, unsigned char *profile)
DPL_SDK_FN(int, scePad2GetButtonInfo)    // int scePad2GetButtonInfo(int socket, unsigned char *data, ...)
DPL_SDK_FN(int, sceVibGetProfile)        // int sceVibGetProfile(int socket, unsigned char *profile)
DPL_SDK_FN(int, sceVibSetActParam)       // int sceVibSetActParam(int socket, int profile_size, unsigned char *profile, int data_size, unsigned char *data)
DPL_SDK_FN(int, sceDbcInit)              // int sceDbcInit(void)
DPL_SDK_FN(int, sceDbcEnd)               // int sceDbcEnd(void)
// libscf (system configuration)
DPL_SDK_FN(int, sceScfGetLanguage)       // int sceScfGetLanguage(void)
DPL_SDK_FN(int, sceScfGetAspect)         // int sceScfGetAspect(void)
DPL_SDK_VOID(sceScfGetLocalTimefromRTC)  // void sceScfGetLocalTimefromRTC(sceCdCLOCK *)
// EE kernel macros (eekernel.h inline asm)
DPL_SDK_VOID(EI)                         // void EI(void): the 'ei' instruction (re-enable interrupts)
