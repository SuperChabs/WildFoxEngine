# Usage: cmake -DEXE=<game exe> -DOUT_DIR=<dir> -P CollectGameRuntime.cmake
#
# Copies the game executable and every shared library it needs that is not
# part of the base system (glibc, libstdc++, GL/X11/Wayland drivers) into
# OUT_DIR. The game is linked with RPATH=$ORIGIN, so it finds them there.

file(REMOVE_RECURSE "${OUT_DIR}")
file(MAKE_DIRECTORY "${OUT_DIR}")

file(GET_RUNTIME_DEPENDENCIES
        EXECUTABLES "${EXE}"
        RESOLVED_DEPENDENCIES_VAR   deps
        UNRESOLVED_DEPENDENCIES_VAR unresolved
        PRE_EXCLUDE_REGEXES
            "^linux-vdso" "^ld-linux"
            "^libc\\.so" "^libm\\.so" "^libdl\\.so" "^libpthread\\.so" "^librt\\.so"
            "^libstdc\\+\\+\\.so" "^libgcc_s\\.so"
            "^libGL" "^libOpenGL" "^libEGL" "^libGLX" "^libGLdispatch"
            "^libX" "^libxcb" "^libwayland" "^libdrm" "^libvulkan"
)

foreach(dep IN LISTS unresolved)
    message(WARNING "Game runtime: unresolved dependency ${dep}")
endforeach()

get_filename_component(exeName "${EXE}" NAME)
file(COPY_FILE "${EXE}" "${OUT_DIR}/${exeName}")

foreach(dep IN LISTS deps)
    get_filename_component(soName "${dep}" NAME)
    file(REAL_PATH "${dep}" real)
    file(COPY_FILE "${real}" "${OUT_DIR}/${soName}")
    message(STATUS "Game runtime: ${soName}")
endforeach()
