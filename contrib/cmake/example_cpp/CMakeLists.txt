set(ORIG_PROJECT_SOURCE_DIR "${PROJECT_SOURCE_DIR}")
set(ORIG_PROJECT_NAME "${PROJECT_NAME}")
cmake_minimum_required(VERSION 3.11)
project(greatest_cpp VERSION 1.5.0 LANGUAGES CXX)
set(EXEC_NAME "${PROJECT_NAME}")
set(Header_Files "${ORIG_PROJECT_SOURCE_DIR}/greatest.h")
source_group("Header Files" FILES "${Header_Files}")

set(Source_Files "${ORIG_PROJECT_SOURCE_DIR}/example_cpp.cpp")
add_executable("${EXEC_NAME}" "${Source_Files}")

target_link_libraries("${EXEC_NAME}" PRIVATE "${ORIG_PROJECT_NAME}_compiler_flags")

include(GNUInstallDirs)
target_include_directories(
        "${EXEC_NAME}"
        PUBLIC
        "$<BUILD_INTERFACE:${ORIG_PROJECT_SOURCE_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
add_test(NAME "${EXEC_NAME}"
        COMMAND "${EXEC_NAME}")
set_tests_properties("${EXEC_NAME}" PROPERTIES WILL_FAIL TRUE)
