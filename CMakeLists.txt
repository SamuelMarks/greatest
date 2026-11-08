cmake_minimum_required(VERSION 3.11)

if (POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif ()

if (CMAKE_SYSTEM_NAME STREQUAL "Windows" AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
    set(CMAKE_OSX_ARCHITECTURES "")
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
endif ()

project(greatest VERSION 1.5.0 LANGUAGES C)

if (NOT DEFINED PROJECT_IS_TOP_LEVEL)
    if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
        set(PROJECT_IS_TOP_LEVEL TRUE)
    else ()
        set(PROJECT_IS_TOP_LEVEL FALSE)
    endif ()
endif ()

#===========#
# Options   #
#===========#
option(GREATEST_USE_STATIC_CRT "Use static CRT (/MT, /MTd)" OFF)
option(GREATEST_USE_UNICODE "Use UNICODE charset" OFF)
option(GREATEST_MULTI_THREADED "Use multi-threaded" ON)
option(GREATEST_ENABLE_LTO "Enable Link-Time Optimization (LTO)" OFF)
option(GREATEST_BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(GREATEST_BUILD_TESTING "Build tests" ON)
option(GREATEST_COVERAGE "Enable code coverage" OFF)
option(CODE_COVERAGE "Enable code coverage" OFF)

set(GREATEST_MSVC_RTC "" CACHE STRING "MSVC Runtime Checks (/RTC1, /RTCs, /RTCu)")

# Consume CI environment variables to avoid unused-cli warnings
set(_greatest_unused_ci_vars
        ${CDD_CHARSET}
        ${CDD_THREADING}
        ${CDD_DEPS}
        ${CDD_CRT_LINKAGE}
        ${CDD_MSVC_RTC}
        ${VCPKG_CRT_LINKAGE}
        ${TARGET_ARCH}
        ${FETCHCONTENT_SOURCE_DIR_AUTO-WIN-MSVC}
        ${FETCHCONTENT_SOURCE_DIR_AUTO_WIN_MSVC}
        ${FETCHCONTENT_SOURCE_DIR_C-ABSTRACT-HTTP}
        ${FETCHCONTENT_SOURCE_DIR_C_ABSTRACT_HTTP}
        ${FETCHCONTENT_SOURCE_DIR_C-ORM}
        ${FETCHCONTENT_SOURCE_DIR_C_ORM}
        ${FETCHCONTENT_SOURCE_DIR_C-STR-SPAN}
        ${FETCHCONTENT_SOURCE_DIR_C_STR_SPAN}
        ${FETCHCONTENT_SOURCE_DIR_C89STRINGUTILS}
        ${FETCHCONTENT_SOURCE_DIR_CDD-C}
        ${FETCHCONTENT_SOURCE_DIR_CDD_C}
        ${FETCHCONTENT_SOURCE_DIR_CFS}
        ${FETCHCONTENT_SOURCE_DIR_C_FS}
        ${FETCHCONTENT_SOURCE_DIR_PARSON}
)
unset(_greatest_unused_ci_vars)

# Alias CDD_* variables from CI scripts
if (DEFINED CDD_CRT_LINKAGE)
    if (CDD_CRT_LINKAGE STREQUAL "Static" OR CDD_CRT_LINKAGE STREQUAL "static")
        set(GREATEST_USE_STATIC_CRT ON)
    elseif (CDD_CRT_LINKAGE STREQUAL "Shared" OR CDD_CRT_LINKAGE STREQUAL "shared")
        set(GREATEST_USE_STATIC_CRT OFF)
    endif ()
elseif (DEFINED VCPKG_CRT_LINKAGE)
    if (VCPKG_CRT_LINKAGE STREQUAL "static")
        set(GREATEST_USE_STATIC_CRT ON)
    else ()
        set(GREATEST_USE_STATIC_CRT OFF)
    endif ()
endif ()

if (DEFINED CDD_CHARSET AND CDD_CHARSET STREQUAL "UNICODE")
    set(GREATEST_USE_UNICODE ON)
elseif (DEFINED CDD_CHARSET AND CDD_CHARSET STREQUAL "ANSI")
    set(GREATEST_USE_UNICODE OFF)
endif ()

if (DEFINED CDD_THREADING AND CDD_THREADING)
    set(GREATEST_MULTI_THREADED ON)
elseif (DEFINED CDD_THREADING AND NOT CDD_THREADING)
    set(GREATEST_MULTI_THREADED OFF)
endif ()

if (DEFINED CDD_MSVC_RTC AND CDD_MSVC_RTC STREQUAL "OFF")
    set(GREATEST_MSVC_RTC "")
elseif (DEFINED CDD_MSVC_RTC AND NOT CDD_MSVC_RTC STREQUAL "OFF" AND NOT CDD_MSVC_RTC STREQUAL "")
    if (CDD_MSVC_RTC MATCHES "^/")
        set(GREATEST_MSVC_RTC "${CDD_MSVC_RTC}")
    else ()
        set(GREATEST_MSVC_RTC "/${CDD_MSVC_RTC}")
    endif ()
endif ()

if (DEFINED CDD_DEPS)
    message(STATUS "CDD_DEPS set to ${CDD_DEPS}")
endif ()

#===============#
# Compiler args #
#===============#

set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN YES)
set(CMAKE_C_STANDARD 90 CACHE STRING "")
if (MINGW)
    add_compile_definitions(__USE_MINGW_ANSI_STDIO=1)
endif ()

add_library("${PROJECT_NAME}" INTERFACE)
add_library("${PROJECT_NAME}::${PROJECT_NAME}" ALIAS "${PROJECT_NAME}")
target_include_directories(
        "${PROJECT_NAME}"
        INTERFACE
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
        "$<INSTALL_INTERFACE:include>"
)

add_library("${PROJECT_NAME}_compiler_flags" INTERFACE)

if (CMAKE_INTERPROCEDURAL_OPTIMIZATION OR GREATEST_ENABLE_LTO)
    if (CMAKE_C_COMPILER_ID MATCHES "Clang" AND NOT APPLE AND NOT MSVC)
        add_link_options("-fuse-ld=lld")
    endif ()
    include(CheckIPOSupported)
    check_ipo_supported(RESULT lto_supported)
    if (lto_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif ()
endif ()

if (MSVC)
    string(REGEX REPLACE "/W[0-4]" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
    string(REGEX REPLACE "-W[0-4]" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    string(REGEX REPLACE "-W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

    if (GREATEST_USE_STATIC_CRT)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    elseif (NOT DEFINED CMAKE_MSVC_RUNTIME_LIBRARY OR CMAKE_MSVC_RUNTIME_LIBRARY STREQUAL "")
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    endif ()

    if (GREATEST_USE_UNICODE)
        add_compile_definitions(UNICODE _UNICODE)
    endif ()

    if (GREATEST_MSVC_RTC)
        string(REGEX REPLACE "/RTC[1su]+" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
        string(REGEX REPLACE "/RTC[1su]+" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
        target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE "$<$<CONFIG:Debug>:${GREATEST_MSVC_RTC}>")
    endif ()
endif ()

if (NOT GREATEST_MULTI_THREADED)
    add_compile_definitions(GREATEST_SINGLE_THREADED)
endif ()

if ((NOT DEFINED MSVC_VERSION
        OR MSVC_VERSION STRGREATER "1900") # 2015
        AND NOT (CMAKE_C_COMPILER_ID STREQUAL "OpenWatcom"))
    target_compile_features("${PROJECT_NAME}_compiler_flags" INTERFACE "c_std_${CMAKE_C_STANDARD}")
else ()
    message(STATUS "not adding compile features")
endif ()

if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.15")
    set(c_gcc_like "$<AND:$<COMPILE_LANG_AND_ID:C,ARMClang,AppleClang,Clang,GNU,LCC>,$<NOT:$<BOOL:${MSVC}>>>")
    set(cxx_gcc_like "$<AND:$<COMPILE_LANG_AND_ID:CXX,ARMClang,AppleClang,Clang,GNU,LCC>,$<NOT:$<BOOL:${MSVC}>>>")
    set(clang_like "$<AND:$<COMPILE_LANG_AND_ID:C,CXX,ARMClang,AppleClang,Clang>,$<NOT:$<BOOL:${MSVC}>>>")
    set(msvc "$<OR:$<COMPILE_LANG_AND_ID:C,CXX,MSVC>,$<AND:$<COMPILE_LANG_AND_ID:C,CXX,Clang>,$<BOOL:${MSVC}>>>")
    set(watcom "$<COMPILE_LANG_AND_ID:C,CXX,OpenWatcom>")
    target_compile_options(
            "${PROJECT_NAME}_compiler_flags"
            INTERFACE
            "$<${c_gcc_like}:$<BUILD_INTERFACE:-Werror;-Wall;-Wextra;-Wpedantic;-Wshadow;-Wformat=2;-Wconversion;-Wcast-align;-Wstrict-prototypes;-Wold-style-definition;-Wmissing-prototypes;-Wmissing-declarations;-Wundef;-Wpointer-arith;-Wcast-qual;-Wwrite-strings;-Wsign-conversion>>"
            "$<${cxx_gcc_like}:$<BUILD_INTERFACE:-Werror;-Wall;-Wextra;-Wpedantic;-Wshadow;-Wformat=2;-Wconversion;-Wcast-align;-Wmissing-declarations;-Wundef;-Wpointer-arith;-Wcast-qual;-Wwrite-strings;-Wsign-conversion>>"
            "$<${clang_like}:$<BUILD_INTERFACE:-Wshorten-64-to-32>>"
            "$<${msvc}:$<BUILD_INTERFACE:-W4;-WX;-Zi;$<$<VERSION_GREATER_EQUAL:$<C_COMPILER_VERSION>,19.10>:-permissive->>>"
            "$<${watcom}:$<BUILD_INTERFACE:-w4;-we>>"
    )
    if (GREATEST_COVERAGE OR CODE_COVERAGE)
        target_compile_options(
                "${PROJECT_NAME}_compiler_flags"
                INTERFACE
                "$<$<AND:$<OR:${c_gcc_like},${cxx_gcc_like}>,$<CONFIG:Debug>>:$<BUILD_INTERFACE:-fprofile-arcs;-ftest-coverage>>"
        )
        target_link_options(
                "${PROJECT_NAME}_compiler_flags"
                INTERFACE
                "$<$<AND:$<OR:${c_gcc_like},${cxx_gcc_like}>,$<CONFIG:Debug>>:$<BUILD_INTERFACE:--coverage>>"
        )
    endif ()
endif (CMAKE_VERSION VERSION_GREATER_EQUAL "3.15")

# Set the build directories
if (CMAKE_SYSTEM_NAME STREQUAL "Windows"
        OR CMAKE_SYSTEM_NAME STREQUAL "CYGWIN"
        OR CMAKE_SYSTEM_NAME MATCHES "MINGW.*")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
else ()
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
endif ()

#===========#
# Configure #
#===========#

# configure a header file to pass the version number only
configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/config.h.in"
        "${PROJECT_NAME}Config.h"
)

#=============#
# Sub-targets #
#=============#

include(CTest)
if (PROJECT_IS_TOP_LEVEL AND (BUILD_TESTING OR GREATEST_BUILD_TESTING))
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/example")
    if (NOT CMAKE_SYSTEM_NAME STREQUAL "DOS")
        add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/example_cpp")
    endif ()
endif (PROJECT_IS_TOP_LEVEL AND (BUILD_TESTING OR GREATEST_BUILD_TESTING))

#=========#
# Install #
#=========#

if (PROJECT_IS_TOP_LEVEL)
    include(GNUInstallDirs)

    if (NOT CMAKE_CROSSCOMPILING)
        include(InstallRequiredSystemLibraries)
    endif ()
    set(CPACK_BUNDLE_NAME "${PROJECT_NAME}")
    set(CPACK_PACKAGE_VENDOR "SamuelMarks")
    set(CPACK_PACKAGE_DESCRIPTION "A C testing library in 1 file. No dependencies, no dynamic allocation. ISC licensed.")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${CPACK_PACKAGE_DESCRIPTION_SUMMARY}")
    if (APPLE)
        set(CPACK_BUNDLE_PLIST "contrib/cmake/Info.plist")
        set(CPACK_BUNDLE_ICON "contrib/cmake/Info.plist")
        set(CPACK_PACKAGE_ICON "contrib/cmake/CustomVolumeIcon.icns")
    endif (APPLE)
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
    set(CPACK_PACKAGE_VERSION_MAJOR "${${PROJECT_NAME}_VERSION_MAJOR}")
    set(CPACK_PACKAGE_VERSION_MINOR "${${PROJECT_NAME}_VERSION_MINOR}")
    set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/README.txt")
    set(CPACK_RESOURCE_FILE_WELCOME "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/Welcome.txt")
    set(CPACK_PACKAGE_CONTACT "https://github.com/silentbicycle/${PROJECT_NAME}")

    include(CPack)
    include(CMakePackageConfigHelpers)

    # generate the config file that includes the exports
    configure_package_config_file(
            "contrib/cmake/Config.cmake.in"
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
            INSTALL_DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}"
            NO_SET_AND_CHECK_MACRO
            NO_CHECK_REQUIRED_COMPONENTS_MACRO
    )

    # generate the version file for the config file
    write_basic_package_version_file(
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
            VERSION "${${PROJECT_NAME}_VERSION_MAJOR}.${${PROJECT_NAME}_VERSION_MINOR}"
            COMPATIBILITY AnyNewerVersion
    )
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
            DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}")
endif (PROJECT_IS_TOP_LEVEL)
