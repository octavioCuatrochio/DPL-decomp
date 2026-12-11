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
add_custom_command(OUTPUT ${GEN}/pc_glue.cpp
  COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_pc_glue.py
  DEPENDS ${ROOT}/pc/tools/gen_pc_glue.py ${ROOT}/port/test/gen/mocks.cpp)
add_custom_command(OUTPUT ${GEN}/tables_pc.cpp ${GEN}/globals_pc.cpp
  COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_pc_globals.py
  DEPENDS ${ROOT}/pc/tools/gen_pc_globals.py ${ROOT}/port/test/gen/tables.cpp)
add_custom_command(OUTPUT ${GEN}/stl_instances.cpp
  COMMAND Python3::Interpreter ${ROOT}/pc/tools/gen_stl_instances.py
  DEPENDS ${ROOT}/pc/tools/gen_stl_instances.py ${ROOT}/port/include/dpl.h)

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
  ${ROOT}/pc/rt/pc_alloc.cpp
  ${ROOT}/pc/rt/pc_arena.cpp
  ${ROOT}/pc/render/gl_device.cpp
  ${ROOT}/pc/render/gl_hooks.cpp
  ${ROOT}/pc/render/gs_memory.cpp
  ${ROOT}/pc/render/ps2_texture.cpp
  ${ROOT}/pc/platform/sdk.cpp
  ${ROOT}/pc/platform/sdk_dpl.cpp
  ${ROOT}/pc/platform/hw.cpp
  ${ROOT}/pc/platform/input.cpp
  ${ROOT}/pc/platform/iop_servers.cpp)

set_target_properties(dpl_pc PROPERTIES CXX_STANDARD 20 CXX_EXTENSIONS ON)
target_include_directories(dpl_pc PRIVATE ${ROOT}/pc/include ${ROOT}/port/include ${ROOT}/port/test)
# Same code generation as the behaviour tester's objects (tools/difftest-rs native.rs), so the PC build runs
# the code the tester checked. -x c++ is needed for the .h/.hpp game files.
target_compile_options(dpl_pc PRIVATE -x c++ -w -include ${ROOT}/port/include/ghidra_helpers.h
  -fno-strict-aliasing)
target_compile_definitions(dpl_pc PRIVATE DPL_PC_BUILD=1 main=dpl_ps2_main)
# pc_glue.o emits strong copies of vtables whose key function it defines weakly; the ported file comes first on
# the link line and its (identical) copy wins.
target_link_options(dpl_pc PRIVATE -rdynamic -no-pie -Wl,--allow-multiple-definition
  -Wl,--wrap=malloc,--wrap=free,--wrap=realloc,--wrap=memalign,--wrap=calloc
  # renderer hooks (pc/render/gl_hooks.cpp)
  -Wl,--wrap=_ZN11DisplayList12startDrawingEv
  -Wl,--wrap=_ZN12SpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewportb
  -Wl,--wrap=_ZN22UntexturedSpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewport)
target_link_libraries(dpl_pc PRIVATE PkgConfig::SDL3 PkgConfig::EPOXY)
