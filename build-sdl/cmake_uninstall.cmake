if (NOT EXISTS "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/install_manifest.txt")
    message(FATAL_ERROR "Cannot find install manifest: \"/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/install_manifest.txt\"")
endif(NOT EXISTS "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/install_manifest.txt")

file(READ "/home/vitor_kuhn/Documentos/Projeto Padrão/underdroid-native/build-sdl/install_manifest.txt" files)
string(REGEX REPLACE "\n" ";" files "${files}")
foreach (file ${files})
    message(STATUS "Uninstalling \"$ENV{DESTDIR}${file}\"")
    execute_process(
        COMMAND /home/vitor_kuhn/Android/Sdk/cmake/3.31.1/bin/cmake -E remove "$ENV{DESTDIR}${file}"
        OUTPUT_VARIABLE rm_out
        RESULT_VARIABLE rm_retval
    )
    if(NOT ${rm_retval} EQUAL 0)
        message(FATAL_ERROR "Problem when removing \"$ENV{DESTDIR}${file}\"")
    endif (NOT ${rm_retval} EQUAL 0)
endforeach(file)

