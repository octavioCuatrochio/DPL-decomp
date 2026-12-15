# Standalone PC build of the decomp (PC_PORT.md).  cmake -S pc -B pc/build -G Ninja && ninja -C pc/build
cmake_minimum_required(VERSION 3.20)
project(dpl_pc CXX)

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

# The ported files: every `- [x] PATH` line of port/todo.md, compiled as C++ whatever the extension.
file(STRINGS ${ROOT}/port/todo.md TODO_LINES REGEX "^- \\[x\\] ")
set(GAME_SRCS "")
foreach(line ${TODO_LINES})
  string(REGEX REPLACE "^- \\[x\\] ([^ ]+).*" "\\1" path "${line}")
  list(APPEND GAME_SRCS ${ROOT}/src/${path})
endforeach()
# The PS2 heap is a platform service: pc/rt/pc_alloc.cpp replaces it (see there).
list(FILTER GAME_SRCS EXCLUDE REGEX "/Hamster/Memory/(common/HeapBig|common/HeapSmall|PS2/HeapPS2)\\.cpp$")
list(LENGTH GAME_SRCS N_GAME)
message(STATUS "dpl_pc: ${N_GAME} ported files")
set_source_files_properties(${GAME_SRCS} PROPERTIES LANGUAGE CXX)

# Generated sources (pc/tools/*.py): glue from the tester's tables (port/test/gen), the STL instances from dpl.h.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(GEN ${ROOT}/pc/gen)
# DPL_PC_COVERAGE (below): the coverage build compiles the pc/gen files the normal build generated, never rewrites them
option(DPL_PC_COVERAGE "instrument the game sources (src/) with per-function call counters" OFF)
if(NOT DPL_PC_COVERAGE AND NOT DPL_PC_RECORD)
add_custom_command(OUTPUT ${GEN}/pc_glue.cpp
  COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_pc_glue.py
  DEPENDS ${ROOT}/pc/tools/gen_pc_glue.py ${ROOT}/port/test/gen/mocks.cpp)
add_custom_command(OUTPUT ${GEN}/tables_pc.cpp ${GEN}/globals_pc.cpp
  COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_pc_globals.py
  DEPENDS ${ROOT}/pc/tools/gen_pc_globals.py ${ROOT}/port/test/gen/tables.cpp)
add_custom_command(OUTPUT ${GEN}/stl_instances.cpp
  COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_stl_instances.py
  DEPENDS ${ROOT}/pc/tools/gen_stl_instances.py ${ROOT}/port/include/dpl.h)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
pkg_check_modules(EPOXY REQUIRED IMPORTED_TARGET epoxy)

add_executable(dpl_pc
  ${GAME_SRCS}
  ${ROOT}/pc/gen/tables_pc.cpp
  ${ROOT}/pc/gen/globals_pc.cpp
  ${ROOT}/pc/gen/pc_glue.cpp
  ${ROOT}/pc/gen/stl_instances.cpp
  ${ROOT}/pc/rt/pc_rt.cpp
  ${ROOT}/pc/rt/pc_fpmode.cpp
  ${ROOT}/pc/rt/pc_alloc.cpp
  ${ROOT}/pc/rt/pc_arena.cpp
  ${ROOT}/pc/render/gl_device.cpp
  ${ROOT}/pc/render/gl_hooks.cpp
  ${ROOT}/pc/render/ipu.cpp
  ${ROOT}/pc/render/gl_models.cpp
  ${ROOT}/pc/render/gs_memory.cpp
  ${ROOT}/pc/render/ps2_texture.cpp
  ${ROOT}/pc/platform/sdk.cpp
  ${ROOT}/pc/platform/sdk_dpl.cpp
  ${ROOT}/pc/platform/hw.cpp
  ${ROOT}/pc/platform/input.cpp
  ${ROOT}/pc/platform/iop_servers.cpp
  ${ROOT}/pc/platform/iop.cpp
  ${ROOT}/pc/platform/spu2.cpp
  ${ROOT}/pc/platform/memcard.cpp)

set_target_properties(dpl_pc PROPERTIES CXX_STANDARD 20 CXX_EXTENSIONS ON)
target_include_directories(dpl_pc PRIVATE ${ROOT}/pc/include ${ROOT}/port/include ${ROOT}/port/test)
# Same code generation as the behaviour tester's objects (tools/difftest-rs native.rs), so the PC build runs
# the code the tester checked. -x c++ is needed for the .h/.hpp game files.
target_compile_options(dpl_pc PRIVATE -x c++ -w -include ${ROOT}/port/include/ghidra_helpers.h
  -fno-strict-aliasing
  # stack variables start zeroed: a struct copied whole carries its padding (e.g. FelonySystemFelonyStatusClass),
  # so stack garbage would make two identical runs differ byte-wise; reads of uninitialised locals become 0
  -ftrivial-auto-var-init=zero)
target_compile_definitions(dpl_pc PRIVATE DPL_PC_BUILD=1 main=dpl_ps2_main)

# The EE FPU's div.s and sqrt.s round to nearest while the rest truncates (pc/tools/ps2fpu/ps2fpu.cpp): a clang pass
# plugin rewrites the game sources' float divisions and square roots. Changing the plugin rebuilds every game file.
execute_process(COMMAND llvm-config --includedir OUTPUT_VARIABLE LLVM_INCLUDE_DIR OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
add_library(ps2fpu MODULE ${ROOT}/pc/tools/ps2fpu/ps2fpu.cpp)
target_include_directories(ps2fpu SYSTEM PRIVATE ${LLVM_INCLUDE_DIR})
set_target_properties(ps2fpu PROPERTIES CXX_STANDARD 17 PREFIX "" LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
target_compile_options(ps2fpu PRIVATE -fno-rtti)
add_dependencies(dpl_pc ps2fpu)
set_property(SOURCE ${GAME_SRCS} APPEND PROPERTY COMPILE_OPTIONS -fpass-plugin=${CMAKE_BINARY_DIR}/ps2fpu.so)
set_property(SOURCE ${GAME_SRCS} APPEND PROPERTY OBJECT_DEPENDS ${CMAKE_BINARY_DIR}/ps2fpu.so)
# pc_glue.o emits strong copies of vtables whose key function it defines weakly; the ported file comes first on
# the link line and its (identical) copy wins.
target_link_options(dpl_pc PRIVATE -rdynamic -no-pie -Wl,--allow-multiple-definition
  -Wl,--wrap=malloc,--wrap=free,--wrap=realloc,--wrap=memalign,--wrap=calloc
  -Wl,--wrap=rand,--wrap=srand
  # C library number parsing / formatting in the host rounding mode (pc/rt/pc_fpmode.cpp)
  -Wl,--wrap=strtod,--wrap=__isoc23_sscanf,--wrap=sprintf,--wrap=snprintf,--wrap=vsprintf,--wrap=vsnprintf,--wrap=fprintf
  # renderer hooks (pc/render/gl_hooks.cpp)
  -Wl,--wrap=_ZN11DisplayList12startDrawingEv
  -Wl,--wrap=_ZN16CRendererHandlerC1Ev
  # the dongle check, bypassed as in the dongle-free PS2 build (pc/platform/sdk_dpl.cpp)
  -Wl,--wrap=_Z17MemCardProtectionv
  -Wl,--wrap=_ZN12SpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewportb
  -Wl,--wrap=_ZN22UntexturedSpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewport
  # model hooks (pc/render/gl_models.cpp)
  -Wl,--wrap=_ZN14StaticSubModel8addModelEP11DisplayListP4MAm4Pv4MAv4jbib
  -Wl,--wrap=_ZN11CarSubModel8addModelEP11DisplayListPv4MAv4jbi
  -Wl,--wrap=_ZN11PedSubModel8addModelEP11DisplayListPv4MAv4jjb
  -Wl,--wrap=_ZN11StripPacket4initEP9SubstanceP16PS2StripInstanceP11PS2Viewport
  -Wl,--wrap=_ZN21UntexturedStripPacket4initEP9SubstanceP16PS2StripInstanceP11PS2Viewport
  -Wl,--wrap=_ZN11DisplayList12addGifPacketEP9GifPacketP9Substancejj
  -Wl,--wrap=_ZN13ParticleModel8addModelEP11DisplayListP22SParticleGroupInstancej
  -Wl,--wrap=_ZN11ShadowModel8addModelEP11DisplayListPvtjjfff
  -Wl,--wrap=_ZN11PS2Renderer7setMoodE17EPS2_RendererMoodPv
  -Wl,--wrap=_ZN11PS2Renderer13addMovieFrameEP17SPS2MovieInstance)
target_link_libraries(dpl_pc PRIVATE PkgConfig::SDL3 PkgConfig::EPOXY)

# Image layout: the game's data (.data, .bss) at fixed addresses low in memory, the text segment (code, .rodata,
# vtables, .eh_frame) far above, at 0x7a000000. Snapshots (pc/rt/pc_snapshot.cpp) need both:
#  - code edits never move the game data: the game keeps pointers to its globals in 32-bit fields (PS2 renderer data,
#    dpl_ptr32), which a snapshot could not relocate. Room: .data 64 KB, .bss up to the arena (0x1800000, about
#    18 MB more than today); everything there stays below 64 MB (the renderer's 26-bit Substance addresses). The ELF
#    header page sits just below .data (0xff000), the PS2 image's section copies below it (pc_rt.cpp, 0x40000).
#  - pointers into the text segment are relocated by value (symbol + offset), so its addresses must not look like
#    the game's data: 0x7a...... is no PS2 float, short pair or common integer (the old range, 7-20 MB, was full of
#    them). It stays below 2 GB (small code model) and leaves 80 MB to 0x7f000000; the arena (0x1800000 / the
#    recorder's 0x1a00000 up to 0x10000000), the EE scratchpad (0x70000000) and the brk heap (after the image) are
#    elsewhere.
target_link_options(dpl_pc PRIVATE -Wl,-Ttext-segment=0x7a000000
  -Wl,--section-start=.data=0x100000 -Wl,--section-start=.bss=0x110000)

# Function-call coverage (pc/rt/pc_coverage.cpp, pc/tools/coverage_report.py). Separate build dir only:
#   cmake -S pc -B pc/build-cov -G Ninja -DCMAKE_CXX_COMPILER=/usr/bin/clang++ -DDPL_PC_COVERAGE=ON
if(DPL_PC_COVERAGE)
  set_property(SOURCE ${GAME_SRCS} APPEND PROPERTY COMPILE_OPTIONS -finstrument-function-entry-bare)
  target_sources(dpl_pc PRIVATE ${ROOT}/pc/rt/pc_coverage.cpp)
  target_link_options(dpl_pc PRIVATE -Wl,--wrap=exit)
endif()

# Real-input recorder (pc/rt/pc_record.cpp, DPL_PC_RECORD=...): hooks for every plain game function, patched in
# at run time for the chosen ones. Separate build dir only:
#   cmake -S pc -B pc/build-rec -G Ninja -DCMAKE_CXX_COMPILER=/usr/bin/clang++ -DDPL_PC_RECORD=ON
# -fno-inline: a call the compiler inlined never reaches the patched entry, so the game sources keep their calls.
# -fPIC -fsemantic-interposition: see below (dead arguments stay real at call sites).
option(DPL_PC_RECORD "build the real-input recorder (hooks for every game function)" OFF)
if(DPL_PC_RECORD)
  add_custom_command(OUTPUT ${GEN}/record_hooks.cpp
    COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_record_hooks.py
    DEPENDS ${ROOT}/pc/tools/gen_record_hooks.py ${ROOT}/pc/tools/record_hooks_skip.txt ${ROOT}/port/test/gen/layout.json)
  # -fPIC -fsemantic-interposition: definitions stay interposable, so LLVM's dead-argument elimination keeps
  # passing arguments a callee never reads (an unused `this`): the recorder must see the real values, not
  # whatever the register held (ClearParticleBlock recorded garbage `this`). Game behaviour is unchanged.
  set_property(SOURCE ${GAME_SRCS} APPEND PROPERTY COMPILE_OPTIONS -fno-inline -fPIC -fsemantic-interposition)
  set_property(SOURCE ${GEN}/record_hooks.cpp APPEND PROPERTY COMPILE_OPTIONS -O1)
  target_sources(dpl_pc PRIVATE ${GEN}/record_hooks.cpp ${ROOT}/pc/rt/pc_record.cpp)
  target_include_directories(dpl_pc PRIVATE ${ROOT}/pc/rt)
  target_link_libraries(dpl_pc PRIVATE z)   # gzip-compressed recordings (<addr>.rec.gz)
  # its own arena base (from when its bigger image ended past 0x1800000; the image is now far above): the arena
  # must stay low: the renderer packs 26-bit addresses (Substance chains), so game data sits below 64 MB
  set_property(SOURCE ${ROOT}/pc/rt/pc_arena.cpp APPEND PROPERTY COMPILE_DEFINITIONS DPL_PC_ARENA_BASE=0x01A00000)
endif()
