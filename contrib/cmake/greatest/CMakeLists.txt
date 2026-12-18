add_library("${PROJECT_NAME}" INTERFACE)
if (NOT TARGET "${PROJECT_NAME}::${PROJECT_NAME}")
    add_library("${PROJECT_NAME}::${PROJECT_NAME}" ALIAS "${PROJECT_NAME}")
endif ()

include(GNUInstallDirs)
target_include_directories(
        "${PROJECT_NAME}"
        INTERFACE
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.19")
    target_sources(
            "${PROJECT_NAME}"
            INTERFACE
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/greatest.h>"
    )
endif ()
