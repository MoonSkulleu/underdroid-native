# xdelta3 core library (VCDIFF decoder) for the RetroAchievements auto-patch: the official
# patch ships as a .xdelta inside github.com/RetroAchievements/RAPatches, and the runner
# applies it to data.win on the device. Decoder + DJW only, no command-line tool.
# This is a trimmed version of the upstream CMake build (jmacd/xdelta, BSD-2-Clause).
cmake_minimum_required(VERSION 3.13)

set(XD3_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/xdelta3.c")
add_library(xdelta3lib STATIC ${XD3_SOURCES})
add_library(xdelta3::xdelta3 ALIAS xdelta3lib)

target_include_directories(xdelta3lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
# The header sizes usize_t/xoff_t from these (normally config.h); here they are passed as
# defines so no generated config.h is needed.
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(XD3_SIZE_T 8)
else()
  set(XD3_SIZE_T 4)
endif()
# unsigned long is 8 bytes on LP64 (Linux/Android arm64) and 4 on ILP32.
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(XD3_ULONG 8)
else()
  set(XD3_ULONG 4)
endif()
target_compile_definitions(xdelta3lib
  PUBLIC
    SIZEOF_SIZE_T=${XD3_SIZE_T}
    SIZEOF_UNSIGNED_INT=4
    SIZEOF_UNSIGNED_LONG=${XD3_ULONG}
    SIZEOF_UNSIGNED_LONG_LONG=8
    XD3_USE_LARGESIZET=1
  PRIVATE
    REGRESSION_TEST=0
    SECONDARY_DJW=1
    SECONDARY_FGK=0
    SECONDARY_LZMA=0
    XD3_MAIN=0
    XD3_DEBUG=0)
set_target_properties(xdelta3lib PROPERTIES POSITION_INDEPENDENT_CODE ON C_STANDARD 99)
# The unity build is warning-heavy upstream; keep the runner's -Wall quiet here.
if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(xdelta3lib PRIVATE -Wno-unused-variable -Wno-unused-but-set-variable
    -Wno-maybe-uninitialized -Wno-sign-compare)
endif()
