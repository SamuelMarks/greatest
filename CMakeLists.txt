cmake_minimum_required(VERSION 3.15...4.0)

if (CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
    if (CMAKE_SYSTEM_NAME STREQUAL "Windows" OR CMAKE_SYSTEM_NAME STREQUAL "DOS")
        set(CMAKE_OSX_ARCHITECTURES "")
    endif ()
    if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
        set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
    endif ()
endif ()

project(greatest VERSION 1.5.0 LANGUAGES C)

if (NOT DEFINED PROJECT_IS_TOP_LEVEL)
    string(COMPARE EQUAL "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}" PROJECT_IS_TOP_LEVEL)
endif ()

if (NOT PROJECT_IS_TOP_LEVEL)
    foreach (_flag_var IN ITEMS
            CMAKE_C_FLAGS CMAKE_C_FLAGS_DEBUG CMAKE_C_FLAGS_RELEASE
            CMAKE_C_FLAGS_RELWITHDEBINFO CMAKE_C_FLAGS_MINSIZEREL
            CMAKE_SHARED_LINKER_FLAGS CMAKE_SHARED_LINKER_FLAGS_DEBUG)
        if (DEFINED ${_flag_var})
            string(REGEX REPLACE "(--coverage|-fprofile-arcs|-ftest-coverage)" "" ${_flag_var} "${${_flag_var}}")
        endif ()
    endforeach ()
    unset(_flag_var)
endif ()

if (CMAKE_SYSTEM_NAME STREQUAL "DOS" AND NOT DEFINED CMAKE_INSTALL_LIBDIR)
    set(CMAKE_INSTALL_LIBDIR "lib" CACHE PATH "Object code libraries")
endif ()
include(GNUInstallDirs)

# Header-only INTERFACE target (always safe and side-effect-free for FetchContent consumers)
add_library("${PROJECT_NAME}" INTERFACE)
if (NOT TARGET "${PROJECT_NAME}::${PROJECT_NAME}")
    add_library("${PROJECT_NAME}::${PROJECT_NAME}" ALIAS "${PROJECT_NAME}")
endif ()
target_include_directories(
        "${PROJECT_NAME}"
        INTERFACE
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.19")
    target_sources(
            "${PROJECT_NAME}"
            INTERFACE
            "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/greatest.h>"
    )
endif ()

if (PROJECT_IS_TOP_LEVEL)
    #===========#
    # Options   #
    #===========#
    function(_greatest_cache_str name doc)
        set("GREATEST_${name}" "" CACHE STRING "${doc}")
        if (DEFINED "CDD_${name}" AND NOT "${CDD_${name}}" STREQUAL "")
            set("GREATEST_${name}" "${CDD_${name}}" CACHE STRING "${doc}" FORCE)
        endif ()
    endfunction()

    function(_greatest_declare_options)
        set(_default_testing ON)
        foreach (_test_alias IN ITEMS GREATEST_TESTING greatest_TESTING BUILD_TESTING)
            if (DEFINED ${_test_alias})
                set(_default_testing "${${_test_alias}}")
            endif ()
        endforeach ()

        set(_default_install ON)
        if (CMAKE_SYSTEM_NAME STREQUAL "DOS")
            set(_default_install OFF)
        endif ()

        option(GREATEST_USE_STATIC_CRT "Use static CRT (/MT, /MTd)" OFF)
        option(GREATEST_USE_UNICODE "Use UNICODE charset" OFF)
        option(GREATEST_MULTI_THREADED "Use multi-threaded mode" ON)
        option(GREATEST_ENABLE_LTO "Enable Link-Time Optimization (LTO)" OFF)
        option(GREATEST_BUILD_SHARED_LIBS "Acknowledge shared library matrix toggle (greatest is header-only)" OFF)
        option(GREATEST_BUILD_TESTING "Build greatest tests and examples" "${_default_testing}")
        option(GREATEST_INSTALL "Generate install and packaging targets for greatest" "${_default_install}")
        option(GREATEST_COVERAGE "Enable code coverage instrumentation" OFF)
        option(CODE_COVERAGE "Enable code coverage instrumentation" OFF)

        _greatest_cache_str(CRT_LINKAGE "MSVC CRT Linkage: Static, Shared, or empty for default")
        _greatest_cache_str(CHARSET     "Character set: UNICODE, ANSI, or empty for default")
        _greatest_cache_str(THREADING   "Threading mode: ON/Multi, OFF/Single, or empty for default")
        _greatest_cache_str(MSVC_RTC    "MSVC Runtime Checks: RTC1, RTCs, RTCu, OFF, or empty")
        _greatest_cache_str(DEPS        "Dependency resolution strategy")

        # Acknowledge CI matrix CLI overrides so CMake emits zero unused-CLI warnings
        foreach (_ci_var IN ITEMS
                BUILD_SHARED_LIBS
                VCPKG_CRT_LINKAGE
                TARGET_ARCH
                GREATEST_TESTING
                greatest_TESTING
                FETCHCONTENT_SOURCE_DIR_AUTO-WIN-MSVC
                FETCHCONTENT_SOURCE_DIR_AUTO_WIN_MSVC
                FETCHCONTENT_SOURCE_DIR_C-ABSTRACT-HTTP
                FETCHCONTENT_SOURCE_DIR_C_ABSTRACT_HTTP
                FETCHCONTENT_SOURCE_DIR_C-ORM
                FETCHCONTENT_SOURCE_DIR_C_ORM
                FETCHCONTENT_SOURCE_DIR_C-STR-SPAN
                FETCHCONTENT_SOURCE_DIR_C_STR_SPAN
                FETCHCONTENT_SOURCE_DIR_C89STRINGUTILS
                FETCHCONTENT_SOURCE_DIR_CDD-C
                FETCHCONTENT_SOURCE_DIR_CDD_C
                FETCHCONTENT_SOURCE_DIR_CFS
                FETCHCONTENT_SOURCE_DIR_C_FS
                FETCHCONTENT_SOURCE_DIR_PARSON)
            if (DEFINED ${_ci_var})
                set(_ack "${${_ci_var}}")
            endif ()
        endforeach ()
    endfunction()
    _greatest_declare_options()

    #=================#
    # Build interface #
    #=================#
    function(_greatest_setup_compiler_flags)
        add_library("${PROJECT_NAME}_compiler_flags" INTERFACE)

        if (CMAKE_SYSTEM_NAME STREQUAL "DOS" AND CMAKE_C_COMPILER_ID MATCHES "Watcom")
            target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE -d0)
            target_link_options("${PROJECT_NAME}_compiler_flags" INTERFACE "SHELL:option eliminate")
            get_filename_component(_cc_name "${CMAKE_C_COMPILER}" NAME)
            if (_cc_name MATCHES [[^wcl(\.exe)?$]])
                if (NOT CMAKE_C_FLAGS MATCHES "(^| )-m[smlchf]( |$)")
                    target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE -mm -zm -zc -zt=128)
                endif ()
                if (NOT CMAKE_EXE_LINKER_FLAGS MATCHES "stack=")
                    target_link_options("${PROJECT_NAME}_compiler_flags" INTERFACE "SHELL:option stack=16384")
                endif ()
            endif ()
        endif ()

        set(_msvc_rtc_active FALSE)
        if (MSVC)
            set(_cmp0091 "")
            if (POLICY CMP0091)
                cmake_policy(GET CMP0091 _cmp0091)
            endif ()
            set(_cmp0092 "")
            if (POLICY CMP0092)
                cmake_policy(GET CMP0092 _cmp0092)
            endif ()
            set(_cmp0184 "")
            if (POLICY CMP0184)
                cmake_policy(GET CMP0184 _cmp0184)
            endif ()

            if (NOT _cmp0092 STREQUAL "NEW")
                if (CMAKE_C_FLAGS MATCHES "[/-]W[0-4]")
                    string(REGEX REPLACE "[/-]W[0-4]" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
                    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS}" PARENT_SCOPE)
                endif ()
                if (DEFINED CMAKE_CXX_FLAGS AND CMAKE_CXX_FLAGS MATCHES "[/-]W[0-4]")
                    string(REGEX REPLACE "[/-]W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
                    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}" PARENT_SCOPE)
                endif ()
            endif ()

            target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE -W4 -WX)
            if (NOT DEFINED MSVC_VERSION OR MSVC_VERSION GREATER_EQUAL 1910)
                target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE -permissive-)
            endif ()
            if (NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
                target_link_options("${PROJECT_NAME}_compiler_flags" INTERFACE "/MANIFEST:NO")
                if (POLICY CMP0141 AND (NOT DEFINED CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
                        OR CMAKE_MSVC_DEBUG_INFORMATION_FORMAT STREQUAL ""))
                    set_property(TARGET "${PROJECT_NAME}_compiler_flags"
                            PROPERTY INTERFACE_GREATEST_MSVC_DBG "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")
                endif ()
            endif ()

            string(TOUPPER "${GREATEST_CRT_LINKAGE}" _crt)
            set(_msvc_rt "")
            set(_rt_flag_base "")
            set(_rt_flag_exact "")
            if (_crt STREQUAL "MULTITHREADED" OR _crt MATCHES "^[/-]MT$")
                set(_msvc_rt "MultiThreaded")
                set(_rt_flag_exact "-MT")
            elseif (_crt STREQUAL "MULTITHREADEDDEBUG" OR _crt MATCHES "^[/-]?MTD$")
                set(_msvc_rt "MultiThreadedDebug")
                set(_rt_flag_exact "-MTd")
            elseif (_crt MATCHES "^(STATIC|MT)$" OR GREATEST_USE_STATIC_CRT)
                set(_msvc_rt "MultiThreaded$<$<CONFIG:Debug>:Debug>")
                set(_rt_flag_base "-MT")
            elseif (_crt STREQUAL "MULTITHREADEDDLL" OR _crt MATCHES "^[/-]MD$")
                set(_msvc_rt "MultiThreadedDLL")
                set(_rt_flag_exact "-MD")
            elseif (_crt STREQUAL "MULTITHREADEDDEBUGDLL" OR _crt MATCHES "^[/-]?MDD$")
                set(_msvc_rt "MultiThreadedDebugDLL")
                set(_rt_flag_exact "-MDd")
            elseif (_crt MATCHES "^(SHARED|DYNAMIC|MD)$")
                set(_msvc_rt "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
                set(_rt_flag_base "-MD")
            elseif (NOT DEFINED CMAKE_MSVC_RUNTIME_LIBRARY OR CMAKE_MSVC_RUNTIME_LIBRARY STREQUAL "")
                if (DEFINED VCPKG_CRT_LINKAGE AND VCPKG_CRT_LINKAGE STREQUAL "static")
                    set(_msvc_rt "MultiThreaded$<$<CONFIG:Debug>:Debug>")
                    set(_rt_flag_base "-MT")
                else ()
                    set(_msvc_rt "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
                    set(_rt_flag_base "-MD")
                endif ()
            endif ()

            if (_msvc_rt)
                if (_cmp0091 STREQUAL "NEW")
                    set_property(TARGET "${PROJECT_NAME}_compiler_flags"
                            PROPERTY INTERFACE_GREATEST_MSVC_RT "${_msvc_rt}")
                elseif (_rt_flag_exact)
                    target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE "${_rt_flag_exact}")
                else ()
                    target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                            "$<$<CONFIG:Debug>:${_rt_flag_base}d>"
                            "$<$<NOT:$<CONFIG:Debug>>:${_rt_flag_base}>"
                    )
                endif ()
            endif ()

            string(REGEX REPLACE "^[/-]" "" _rtc_clean "${GREATEST_MSVC_RTC}")
            string(TOUPPER "${_rtc_clean}" _rtc_upper)
            if (_rtc_clean MATCHES "^RTC(1|s|u|su|us)$")
                set(_msvc_rtc_active TRUE)
                set_property(TARGET "${PROJECT_NAME}_compiler_flags"
                        PROPERTY INTERFACE_GREATEST_MSVC_RTC_ACTIVE TRUE)
            endif ()

            if (_rtc_upper STREQUAL "OFF" OR _rtc_upper STREQUAL "NONE" OR _msvc_rtc_active)
                if (_cmp0184 STREQUAL "NEW")
                    set(_rtc_prop "")
                    if (_rtc_clean MATCHES "^RTC(1|su|us)$")
                        set(_rtc_prop "$<$<CONFIG:Debug>:StackFrameErrorCheck;UninitializedVariable>")
                    elseif (_rtc_clean STREQUAL "RTCs")
                        set(_rtc_prop "$<$<CONFIG:Debug>:StackFrameErrorCheck>")
                    elseif (_rtc_clean STREQUAL "RTCu")
                        set(_rtc_prop "$<$<CONFIG:Debug>:UninitializedVariable>")
                    endif ()
                    set_property(TARGET "${PROJECT_NAME}_compiler_flags"
                            PROPERTY INTERFACE_GREATEST_MSVC_RTC_SET TRUE)
                    set_property(TARGET "${PROJECT_NAME}_compiler_flags"
                            PROPERTY INTERFACE_GREATEST_MSVC_RTC "${_rtc_prop}")
                    if (_msvc_rtc_active)
                        target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                                "$<$<CONFIG:Debug>:/Od;/Ob0>")
                    endif ()
                else ()
                    foreach (_var IN ITEMS CMAKE_C_FLAGS_DEBUG CMAKE_CXX_FLAGS_DEBUG)
                        if (DEFINED ${_var})
                            string(REGEX REPLACE "[/-]RTC[1csu]+" "" ${_var} "${${_var}}")
                            set(${_var} "${${_var}}" PARENT_SCOPE)
                        endif ()
                    endforeach ()
                    if (_msvc_rtc_active)
                        target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                                "$<$<CONFIG:Debug>:/Od;/Ob0;/${_rtc_clean}>")
                    endif ()
                endif ()
            endif ()
        elseif (CMAKE_C_COMPILER_ID MATCHES "Watcom")
            target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE -w4 -we)
        elseif (CMAKE_C_COMPILER_ID MATCHES "^(GNU|LCC|Clang|AppleClang|ARMClang)$")
            target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                    -Werror -Wall -Wextra -Wpedantic -Wshadow -Wformat=2
                    -Wconversion -Wsign-conversion -Wcast-align
                    -Wundef -Wpointer-arith -Wcast-qual -Wwrite-strings
                    "$<$<COMPILE_LANGUAGE:C>:-Wstrict-prototypes;-Wold-style-definition;-Wmissing-prototypes;-Wmissing-declarations;-Wdeclaration-after-statement>"
            )
            if (CMAKE_C_COMPILER_ID MATCHES "Clang")
                target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                        -Wshorten-64-to-32
                        -Wdocumentation
                        "$<$<COMPILE_LANGUAGE:C>:-Wc99-extensions;-Wc11-extensions>"
                )
            endif ()

            if (GREATEST_COVERAGE OR CODE_COVERAGE OR CMAKE_C_FLAGS MATCHES "--coverage|-ftest-coverage")
                if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
                    target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                            "$<$<CONFIG:Debug>:-U_FORTIFY_SOURCE>"
                            "$<$<CONFIG:Debug>:-D_FORTIFY_SOURCE=0>"
                            "$<$<CONFIG:Debug>:-fno-builtin>"
                    )
                endif ()
                target_compile_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                        "$<$<CONFIG:Debug>:-fprofile-arcs>"
                        "$<$<CONFIG:Debug>:-ftest-coverage>"
                )
                target_link_options("${PROJECT_NAME}_compiler_flags" INTERFACE
                        "$<$<CONFIG:Debug>:--coverage>"
                )
            endif ()
        endif ()

        if (MINGW)
            target_compile_definitions("${PROJECT_NAME}_compiler_flags" INTERFACE __USE_MINGW_ANSI_STDIO=1)
        endif ()

        string(TOUPPER "${GREATEST_CHARSET}" _charset)
        if (_charset STREQUAL "UNICODE" OR GREATEST_USE_UNICODE)
            target_compile_definitions("${PROJECT_NAME}_compiler_flags" INTERFACE UNICODE _UNICODE)
        elseif ((_charset STREQUAL "ANSI" OR _charset STREQUAL "MBCS") AND (WIN32 OR MSVC))
            target_compile_definitions("${PROJECT_NAME}_compiler_flags" INTERFACE _MBCS)
        endif ()

        string(TOUPPER "${GREATEST_THREADING}" _threading)
        set(_use_mt "${GREATEST_MULTI_THREADED}")
        if (_threading MATCHES "^(ON|TRUE|1|MULTI|MULTI[-_]?THREADED)$")
            set(_use_mt TRUE)
        elseif (_threading MATCHES "^(OFF|FALSE|0|SINGLE|SINGLE[-_]?THREADED)$")
            set(_use_mt FALSE)
        endif ()
        if (_use_mt)
            target_compile_definitions("${PROJECT_NAME}_compiler_flags" INTERFACE GREATEST_MULTI_THREADED=1)
            if (NOT WIN32 AND NOT MSVC AND NOT CMAKE_SYSTEM_NAME STREQUAL "DOS")
                set(THREADS_PREFER_PTHREAD_FLAG ON)
                find_package(Threads QUIET)
                if (Threads_FOUND)
                    target_link_libraries("${PROJECT_NAME}_compiler_flags" INTERFACE Threads::Threads)
                endif ()
            endif ()
        else ()
            target_compile_definitions("${PROJECT_NAME}_compiler_flags" INTERFACE GREATEST_SINGLE_THREADED=1)
        endif ()

        if ("c_std_90" IN_LIST CMAKE_C_COMPILE_FEATURES
                AND (NOT DEFINED MSVC_VERSION OR MSVC_VERSION GREATER 1900)
                AND NOT (CMAKE_C_COMPILER_ID MATCHES "Watcom"))
            target_compile_features("${PROJECT_NAME}_compiler_flags" INTERFACE c_std_90)
        endif ()

        if ((CMAKE_INTERPROCEDURAL_OPTIMIZATION OR GREATEST_ENABLE_LTO)
                AND NOT (MSVC AND _msvc_rtc_active)
                AND NOT CMAKE_C_COMPILER_ID MATCHES "Watcom"
                AND NOT CMAKE_SYSTEM_NAME STREQUAL "DOS")
            set(_use_lld FALSE)
            if (CMAKE_C_COMPILER_ID STREQUAL "Clang" AND NOT APPLE AND NOT MSVC AND NOT WIN32)
                find_program(_greatest_lld NAMES ld.lld lld)
                mark_as_advanced(_greatest_lld)
                if (_greatest_lld)
                    set(_use_lld TRUE)
                    string(APPEND CMAKE_EXE_LINKER_FLAGS " -fuse-ld=lld")
                    string(APPEND CMAKE_SHARED_LINKER_FLAGS " -fuse-ld=lld")
                endif ()
            endif ()
            include(CheckIPOSupported)
            check_ipo_supported(RESULT _ipo_ok LANGUAGES C)
            if (_ipo_ok)
                set_property(TARGET "${PROJECT_NAME}_compiler_flags"
                        PROPERTY INTERFACE_GREATEST_IPO TRUE)
                if (_use_lld)
                    target_link_options("${PROJECT_NAME}_compiler_flags" INTERFACE "-fuse-ld=lld")
                endif ()
            endif ()
        endif ()
    endfunction()
    _greatest_setup_compiler_flags()

    function(greatest_configure_target target_name)
        target_link_libraries("${target_name}"
                PRIVATE
                "${PROJECT_NAME}"
                "$<BUILD_INTERFACE:${PROJECT_NAME}_compiler_flags>"
        )

        set_target_properties("${target_name}" PROPERTIES
                C_STANDARD 90
                C_VISIBILITY_PRESET hidden
                CXX_VISIBILITY_PRESET hidden
                VISIBILITY_INLINES_HIDDEN YES
        )
        if (NOT CMAKE_C_COMPILER_ID MATCHES "Watcom")
            set_property(TARGET "${target_name}" PROPERTY C_EXTENSIONS OFF)
            if (NOT DEFINED MSVC_VERSION OR MSVC_VERSION GREATER 1900)
                set_property(TARGET "${target_name}" PROPERTY C_STANDARD_REQUIRED ON)
            endif ()
        endif ()

        get_target_property(_msvc_rt "${PROJECT_NAME}_compiler_flags" INTERFACE_GREATEST_MSVC_RT)
        if (_msvc_rt)
            set_property(TARGET "${target_name}" PROPERTY MSVC_RUNTIME_LIBRARY "${_msvc_rt}")
        endif ()

        get_target_property(_msvc_dbg "${PROJECT_NAME}_compiler_flags" INTERFACE_GREATEST_MSVC_DBG)
        if (_msvc_dbg)
            set_property(TARGET "${target_name}" PROPERTY MSVC_DEBUG_INFORMATION_FORMAT "${_msvc_dbg}")
        endif ()

        get_target_property(_msvc_rtc_set "${PROJECT_NAME}_compiler_flags" INTERFACE_GREATEST_MSVC_RTC_SET)
        if (_msvc_rtc_set)
            get_target_property(_msvc_rtc "${PROJECT_NAME}_compiler_flags" INTERFACE_GREATEST_MSVC_RTC)
            if (NOT _msvc_rtc)
                set(_msvc_rtc "")
            endif ()
            set_property(TARGET "${target_name}" PROPERTY MSVC_RUNTIME_CHECKS "${_msvc_rtc}")
        endif ()

        get_target_property(_rtc_active "${PROJECT_NAME}_compiler_flags" INTERFACE_GREATEST_MSVC_RTC_ACTIVE)
        get_target_property(_ipo "${PROJECT_NAME}_compiler_flags" INTERFACE_GREATEST_IPO)
        if (MSVC AND _rtc_active)
            set_property(TARGET "${target_name}" PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
        elseif (_ipo)
            set_property(TARGET "${target_name}" PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
        endif ()

        if (WIN32 OR CYGWIN OR MSYS OR CMAKE_SYSTEM_NAME STREQUAL "DOS")
            set(_lib_dir "${PROJECT_BINARY_DIR}")
            set(_bin_dir "${PROJECT_BINARY_DIR}")
        else ()
            set(_lib_dir "${PROJECT_BINARY_DIR}/lib")
            set(_bin_dir "${PROJECT_BINARY_DIR}/bin")
        endif ()
        if (NOT DEFINED CMAKE_ARCHIVE_OUTPUT_DIRECTORY)
            set_property(TARGET "${target_name}" PROPERTY ARCHIVE_OUTPUT_DIRECTORY "${_lib_dir}")
        endif ()
        if (NOT DEFINED CMAKE_LIBRARY_OUTPUT_DIRECTORY)
            set_property(TARGET "${target_name}" PROPERTY LIBRARY_OUTPUT_DIRECTORY "${_lib_dir}")
        endif ()
        if (NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
            set_property(TARGET "${target_name}" PROPERTY RUNTIME_OUTPUT_DIRECTORY "${_bin_dir}")
        endif ()
    endfunction()

    #===========#
    # Configure #
    #===========#

    configure_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/config.h.in"
            "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.h"
            @ONLY
    )

    #=============#
    # Sub-targets #
    #=============#

    if (GREATEST_BUILD_TESTING)
        include(CTest)
        file(WRITE "${PROJECT_BINARY_DIR}/CTestCustom.cmake"
                [[set(CTEST_CUSTOM_COVERAGE_EXCLUDE ".*tests/.*" ".*test_.*" ".*example.*" ".*CMakeFiles.*")]] "\n"
        )
        if (BUILD_TESTING OR GREATEST_BUILD_TESTING)
            if (NOT CMAKE_CROSSCOMPILING)
                add_custom_target("${PROJECT_NAME}_amalgamate"
                        COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/amalgamate.cmake"
                        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
                        COMMENT "Amalgamating include/greatest/*.h into greatest.h"
                )
                add_test(
                        NAME "${PROJECT_NAME}_amalgamation_check"
                        COMMAND "${CMAKE_COMMAND}" -DGREATEST_AMALGAMATE_CHECK=ON -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/amalgamate.cmake"
                )
            endif ()
            add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/example")
            if (NOT CMAKE_SYSTEM_NAME STREQUAL "DOS")
                add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/example_cpp")
            endif ()
        endif ()
    endif ()

    #=========#
    # Install #
    #=========#

    if (GREATEST_INSTALL AND NOT CMAKE_SYSTEM_NAME STREQUAL "DOS")
        if (NOT CMAKE_CROSSCOMPILING)
            include(InstallRequiredSystemLibraries)
        endif ()
        set(CPACK_BUNDLE_NAME "${PROJECT_NAME}")
        set(CPACK_PACKAGE_VENDOR "SamuelMarks")
        set(CPACK_PACKAGE_DESCRIPTION "A C testing library in 1 file. No dependencies, no dynamic allocation. ISC licensed.")
        set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${CPACK_PACKAGE_DESCRIPTION}")
        if (APPLE)
            set(CPACK_BUNDLE_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/Info.plist")
            set(CPACK_BUNDLE_ICON "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/BundleIcon.icns")
            set(CPACK_PACKAGE_ICON "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/CustomVolumeIcon.icns")
        endif ()
        set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
        set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
        set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
        set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
        set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/README.txt")
        set(CPACK_RESOURCE_FILE_WELCOME "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/Welcome.txt")
        set(CPACK_PACKAGE_CONTACT "https://github.com/SamuelMarks/${PROJECT_NAME}")

        include(CPack)
        include(CMakePackageConfigHelpers)

        install(TARGETS "${PROJECT_NAME}"
                EXPORT "${PROJECT_NAME}Targets"
                INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

        install(FILES
                "${CMAKE_CURRENT_SOURCE_DIR}/greatest.h"
                "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.h"
                DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

        install(EXPORT "${PROJECT_NAME}Targets"
                FILE "${PROJECT_NAME}Targets.cmake"
                NAMESPACE "${PROJECT_NAME}::"
                DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}")

        configure_package_config_file(
                "${CMAKE_CURRENT_SOURCE_DIR}/contrib/cmake/Config.cmake.in"
                "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
                INSTALL_DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}"
                NO_SET_AND_CHECK_MACRO
                NO_CHECK_REQUIRED_COMPONENTS_MACRO
        )

        write_basic_package_version_file(
                "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
                VERSION "${PROJECT_VERSION}"
                COMPATIBILITY AnyNewerVersion
        )
        install(FILES
                "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
                "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
                DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}")
    endif ()
endif ()
