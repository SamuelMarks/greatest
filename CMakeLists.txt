cmake_minimum_required(VERSION 3.11)

project(greatest VERSION 1.5.0 LANGUAGES C)

#===========#
# Options   #
#===========#
option(GREATEST_USE_STATIC_CRT "Use static CRT (/MT, /MTd)" OFF)
option(GREATEST_USE_UNICODE "Use UNICODE charset" OFF)
option(GREATEST_MULTI_THREADED "Use multi-threaded" ON)
option(GREATEST_ENABLE_LTO "Enable Link-Time Optimization (LTO)" OFF)
option(GREATEST_BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(GREATEST_BUILD_TESTING "Build tests" ON)

set(GREATEST_MSVC_RTC "" CACHE STRING "MSVC Runtime Checks (/RTC1, /RTCs, /RTCu)")

# Alias CDD_* variables from CI scripts
if(DEFINED CDD_CHARSET AND CDD_CHARSET STREQUAL "UNICODE")
    set(GREATEST_USE_UNICODE ON)
elseif(DEFINED CDD_CHARSET AND CDD_CHARSET STREQUAL "ANSI")
    set(GREATEST_USE_UNICODE OFF)
endif()

if(DEFINED CDD_THREADING AND CDD_THREADING)
    set(GREATEST_MULTI_THREADED ON)
elseif(DEFINED CDD_THREADING AND NOT CDD_THREADING)
    set(GREATEST_MULTI_THREADED OFF)
endif()

if(DEFINED CDD_MSVC_RTC AND CDD_MSVC_RTC STREQUAL "OFF")
    set(GREATEST_MSVC_RTC "")
elseif(DEFINED CDD_MSVC_RTC AND NOT CDD_MSVC_RTC STREQUAL "OFF")
    set(GREATEST_MSVC_RTC "/${CDD_MSVC_RTC}")
endif()

if(DEFINED CDD_DEPS)
    message(STATUS "CDD_DEPS set to ${CDD_DEPS}")
endif()

#===============#
# Compiler args #
#===============#

set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN YES)
set(CMAKE_C_STANDARD 90 CACHE STRING "")

add_library("${PROJECT_NAME}_compiler_flags" INTERFACE)

if(GREATEST_ENABLE_LTO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT lto_supported)
    if(lto_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif()
endif()

if (MSVC)
    string(REGEX REPLACE "/W[0-4]" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
    string(REGEX REPLACE "-W[0-4]" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    string(REGEX REPLACE "-W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

    if (GREATEST_USE_STATIC_CRT)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else()
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    endif()

    if (GREATEST_USE_UNICODE)
        add_compile_definitions(UNICODE _UNICODE)
    endif()
    
    if (GREATEST_MSVC_RTC)
        target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE "${GREATEST_MSVC_RTC}")
    endif()
endif()

if (NOT GREATEST_MULTI_THREADED)
    add_compile_definitions(GREATEST_SINGLE_THREADED)
endif()

if ((NOT DEFINED MSVC_VERSION
        OR MSVC_VERSION STRGREATER "1900") # 2015
        AND NOT (CMAKE_C_COMPILER_ID STREQUAL "OpenWatcom"))
    target_compile_features("${PROJECT_NAME}_compiler_flags" INTERFACE "c_std_${CMAKE_C_STANDARD}")
else ()
    message(STATUS "not adding compile features")
endif ()

if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.15")
    # add compiler warning flags just when building this project via
    # the BUILD_INTERFACE genex
    set(gcc_like "$<COMPILE_LANG_AND_ID:C,CXX,ARMClang,AppleClang,Clang,GNU,LCC>")
    set(msvc "$<COMPILE_LANG_AND_ID:C,CXX,MSVC>")
    target_compile_options(
            "${PROJECT_NAME}_compiler_flags"
            INTERFACE
            "$<${gcc_like}:$<BUILD_INTERFACE:-Wshadow;-Wformat=2;-Wall;-Wextra;-pedantic;-Werror>>"
            "$<${msvc}:$<BUILD_INTERFACE:-W4;-WX;-Zi;-permissive->>"
    )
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
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/example_cpp")
endif (PROJECT_IS_TOP_LEVEL AND (BUILD_TESTING OR GREATEST_BUILD_TESTING))

#=========#
# Install #
#=========#

if (PROJECT_IS_TOP_LEVEL)
    include(GNUInstallDirs)
    
    if (NOT CMAKE_CROSSCOMPILING)
        include(InstallRequiredSystemLibraries)
    endif()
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
    
    # generate the config file that is includes the exports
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
