# Install script for directory: /home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/libSDL2-2.0.so.0.3200.10"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/libSDL2-2.0.so.0"
    )
  foreach(file
      "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libSDL2-2.0.so.0.3200.10"
      "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libSDL2-2.0.so.0"
      )
    if(EXISTS "${file}" AND
       NOT IS_SYMLINK "${file}")
      if(CMAKE_INSTALL_DO_STRIP)
        execute_process(COMMAND "/usr/bin/strip" "${file}")
      endif()
    endif()
  endforeach()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/libSDL2-2.0.so")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/libSDL2main.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/libSDL2_test.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2Targets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2Targets.cmake"
         "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2Targets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2Targets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2Targets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2Targets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2Targets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2mainTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2mainTargets.cmake"
         "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2mainTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2mainTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2mainTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2mainTargets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2mainTargets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2testTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2testTargets.cmake"
         "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2testTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2testTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2/SDL2testTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2testTargets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/CMakeFiles/Export/f084604df1a27ef5b4fef7c7544737d1/SDL2testTargets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Devel" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL2" TYPE FILE FILES
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/SDL2Config.cmake"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/SDL2ConfigVersion.cmake"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/cmake/sdlfind.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/SDL2" TYPE FILE FILES
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_assert.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_atomic.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_audio.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_bits.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_blendmode.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_clipboard.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_copying.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_cpuinfo.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_egl.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_endian.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_error.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_events.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_filesystem.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_gamecontroller.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_gesture.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_guid.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_haptic.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_hidapi.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_hints.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_joystick.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_keyboard.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_keycode.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_loadso.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_locale.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_log.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_main.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_messagebox.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_metal.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_misc.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_mouse.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_mutex.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_name.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengl.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengl_glext.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengles.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengles2.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengles2_gl2.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengles2_gl2ext.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengles2_gl2platform.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_opengles2_khrplatform.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_pixels.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_platform.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_power.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_quit.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_rect.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_render.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_rwops.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_scancode.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_sensor.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_shape.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_stdinc.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_surface.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_system.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_syswm.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_assert.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_common.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_compare.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_crc32.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_font.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_fuzzer.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_harness.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_images.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_log.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_md5.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_memory.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_test_random.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_thread.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_timer.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_touch.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_types.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_version.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_video.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/SDL_vulkan.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/begin_code.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/include/close_code.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/include/SDL2/SDL_revision.h"
    "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/include-config-release/SDL2/SDL_config.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/licenses/SDL2" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/LICENSE.txt")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/sdl2.pc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  
            execute_process(COMMAND /home/vitor_kuhn/Android/Sdk/cmake/3.31.1/bin/cmake -E create_symlink
              "libSDL2-2.0.so" "libSDL2.so"
              WORKING_DIRECTORY "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/libSDL2.so")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE PROGRAM FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/sdl2-config")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/aclocal" TYPE FILE FILES "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/third_party/SDL2/sdl2.m4")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
if(CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
  else()
    string(MD5 CMAKE_INST_COMP_HASH "${CMAKE_INSTALL_COMPONENT}")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INST_COMP_HASH}.txt")
    unset(CMAKE_INST_COMP_HASH)
  endif()
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
