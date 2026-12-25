# forza2 - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(forza2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Codegen needs the disc (game/default.xex). A tree without it (generated/ copied from a checkout that has it, e.g. a
# Linux build) builds that code as it is: generated/rexglue.cmake (rewritten by every codegen run) is included with
# its codegen step turned into a stamp and without its depfile (written with the other checkout's paths).
# FORZA2_CODEGEN=ON or OFF forces either; AUTO picks ON when game/default.xex exists or nothing was generated.
set(FORZA2_CODEGEN "AUTO" CACHE STRING "Run codegen in the build: ON, OFF or AUTO (when game/default.xex exists)")
set_property(CACHE FORZA2_CODEGEN PROPERTY STRINGS AUTO ON OFF)
set(_forza2_codegen ${FORZA2_CODEGEN})
if(_forza2_codegen STREQUAL "AUTO")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/game/default.xex"
     OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/default/sources.cmake")
    set(_forza2_codegen ON)
  else()
    set(_forza2_codegen OFF)
  endif()
endif()
if(_forza2_codegen)
  include(generated/rexglue.cmake)
else()
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/generated/rexglue.cmake" _forza2_rexglue)
  set(_forza2_codegen_command
    "COMMAND $<TARGET_FILE:rex::rexglue> codegen \${CMAKE_CURRENT_SOURCE_DIR}/forza2_manifest.toml")
  set(_forza2_codegen_depfile "DEPFILE \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.d\"")
  string(FIND "${_forza2_rexglue}" "${_forza2_codegen_command}" _forza2_at_command)
  string(FIND "${_forza2_rexglue}" "${_forza2_codegen_depfile}" _forza2_at_depfile)
  if(_forza2_at_command EQUAL -1 OR _forza2_at_depfile EQUAL -1)
    message(FATAL_ERROR "generated/rexglue.cmake: its codegen step is not the expected one; regenerate on the disc's checkout")
  endif()
  string(REPLACE "${_forza2_codegen_command}"
    "COMMAND \${CMAKE_COMMAND} -E touch \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.build.stamp\""
    _forza2_rexglue "${_forza2_rexglue}")
  string(REPLACE "${_forza2_codegen_depfile}" "" _forza2_rexglue "${_forza2_rexglue}")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake" "${_forza2_rexglue}")
  message(STATUS "Codegen skipped (FORZA2_CODEGEN=${FORZA2_CODEGEN}): the generated code is built as it is")
  include("${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake")
endif()

# Sources
set(FORZA2_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/glyph_adapter.cpp
    src/xdk_natives.cpp
)

if(WIN32)
    add_executable(forza2 WIN32 ${FORZA2_SOURCES})
else()
    add_executable(forza2 ${FORZA2_SOURCES})
endif()

rexglue_setup_target(forza2)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(FORZA2_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${FORZA2_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(forza2 PRIVATE any360_host_rexglue)
any360_bind_xapi_fibers(forza2 ${CMAKE_CURRENT_SOURCE_DIR}/generated/default)
any360_bind_xdk_crt(forza2 ${CMAKE_CURRENT_SOURCE_DIR}/generated/default)
any360_d3d_layout(forza2 forza2 "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
any360_bind_d3d_textures(forza2 ${CMAKE_CURRENT_SOURCE_DIR}/generated/default)

# The pad prompts on Any360's glyph sets (src/glyph_adapter.cpp): the sets copied beside the executable.
any360_copy_glyphs(forza2)

# -DFORZA2_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(FORZA2_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(FORZA2_ASAN)
  foreach(_asan_target forza2 any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  # ASan's runtime defines the global operator new / delete: Any360's allocation counter leaves its own out.
  target_compile_definitions(any360_alloc_meter PRIVATE ANY360_ALLOC_METER_NO_OPERATORS)
  target_link_options(forza2 PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(forza2 PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET forza2 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:forza2>
        VERBATIM)
    endif()
  endforeach()
endif()
