enable_language(CXX)

function(_greatest_add_cpp_test)
    set(_target_name "${PROJECT_NAME}_cpp")
    add_executable("${_target_name}")
    target_sources("${_target_name}"
            PRIVATE
            "${PROJECT_SOURCE_DIR}/greatest.h"
            "${PROJECT_SOURCE_DIR}/example_cpp.cpp"
    )
    greatest_configure_target("${_target_name}")

    add_test(NAME "${_target_name}" COMMAND "${_target_name}")
    set_tests_properties("${_target_name}" PROPERTIES WILL_FAIL TRUE)
endfunction()
_greatest_add_cpp_test()
