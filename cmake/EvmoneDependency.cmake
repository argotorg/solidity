# Builds evmone and its dependencies from pinned sources, as a part of the test build.
include(FetchContent)

# Disables warnings in all targets defined in the directory and its subdirectories.
# evmone inherits our -Wall -Werror -pedantic, but it disables the warnings it triggers only when it
# is the top-level project.
function(eth_disable_warnings_recursively source_dir)
    get_property(targets DIRECTORY "${source_dir}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        get_target_property(target_type ${target} TYPE)
        if(NOT target_type STREQUAL "INTERFACE_LIBRARY" AND NOT target_type STREQUAL "UTILITY")
            target_compile_options(${target} PRIVATE -w)
        endif()
    endforeach()

    get_property(subdirectories DIRECTORY "${source_dir}" PROPERTY SUBDIRECTORIES)
    foreach(subdirectory IN LISTS subdirectories)
        eth_disable_warnings_recursively(${subdirectory})
    endforeach()
endfunction()

FetchContent_Declare(
    intx
    URL https://github.com/chfast/intx/archive/v0.16.1.tar.gz
    URL_HASH SHA1=0554a8b6645e4678d51f78cdd986e297fc3f2955
    # Only download it, because evmone adds it itself (see EVMONE_INTX_DIR).
    SOURCE_SUBDIR do-not-configure
)
FetchContent_MakeAvailable(intx)

# TODO: Use the main branch when https://github.com/ipsilon/evmone/pull/1964 is merged,
# and a release when one newer than 0.26.0 is available.
FetchContent_Declare(
    evmone
    GIT_REPOSITORY https://github.com/ipsilon/evmone
    GIT_TAG c40723a11b5928f861f04e70dbd530e3674f54a6 # state/code-deposit-gas branch
    EXCLUDE_FROM_ALL
    SYSTEM # Prevents warnings from the evmone headers in our code.
)

# evmone gets its dependencies through Hunter, which does not work in a subproject. It is disabled
# below and intx is provided directly instead.
set(EVMONE_INTX_DIR ${intx_SOURCE_DIR} CACHE PATH "" FORCE)
# Needed for evmone::state.
set(EVMONE_TOOLING_LIBS ON CACHE BOOL "" FORCE)

# BUILD_SHARED_LIBS and HUNTER_ENABLED are not specific to evmone, so set them only for its directory
# and do not store them in the cache.
block(SCOPE_FOR VARIABLES)
    set(BUILD_SHARED_LIBS OFF)
    set(HUNTER_ENABLED OFF)
    if(CMAKE_GENERATOR MATCHES "Visual Studio")
        # Disables evmone-standalone, which does not support multi-config generators.
        set(CMAKE_AR "")
    endif()
    FetchContent_MakeAvailable(evmone)
    eth_disable_warnings_recursively(${evmone_SOURCE_DIR})
endblock()
