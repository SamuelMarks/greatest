function(_greatest_add_c_test target_name will_fail)
    add_executable("${target_name}")
    target_sources("${target_name}"
            PRIVATE
            "${PROJECT_SOURCE_DIR}/greatest.h"
            ${ARGN}
    )
    greatest_configure_target("${target_name}")

    add_test(NAME "${target_name}" COMMAND "${target_name}")
    if (will_fail)
        set_tests_properties("${target_name}" PROPERTIES WILL_FAIL TRUE)
    endif ()
endfunction()

_greatest_add_c_test("${PROJECT_NAME}_example" TRUE
        "${PROJECT_SOURCE_DIR}/example.c"
        "${PROJECT_SOURCE_DIR}/example_suite.c"
)
_greatest_add_c_test("${PROJECT_NAME}_example_no_runner" FALSE
        "${PROJECT_SOURCE_DIR}/example_no_runner.c"
)
_greatest_add_c_test("${PROJECT_NAME}_example_no_suite" TRUE
        "${PROJECT_SOURCE_DIR}/example_no_suite.c"
)
_greatest_add_c_test("${PROJECT_NAME}_example_shuffle" TRUE
        "${PROJECT_SOURCE_DIR}/example_shuffle.c"
)
_greatest_add_c_test("${PROJECT_NAME}_example_trunc" FALSE
        "${PROJECT_SOURCE_DIR}/example_trunc.c"
)
_greatest_add_c_test("${PROJECT_NAME}_test_strncat_suite" FALSE
        "${PROJECT_SOURCE_DIR}/test_strncat.c"
)
_greatest_add_c_test("${PROJECT_NAME}_test_cov_core" FALSE
        "${PROJECT_SOURCE_DIR}/tests/test_cov_common.c"
        "${PROJECT_SOURCE_DIR}/tests/test_greatest_coverage.c"
)
_greatest_add_c_test("${PROJECT_NAME}_test_cov_oom" FALSE
        "${PROJECT_SOURCE_DIR}/tests/test_cov_common.c"
        "${PROJECT_SOURCE_DIR}/tests/test_greatest_cov_oom_diffs.c"
)
_greatest_add_c_test("${PROJECT_NAME}_test_cov_rep" FALSE
        "${PROJECT_SOURCE_DIR}/tests/test_cov_common.c"
        "${PROJECT_SOURCE_DIR}/tests/test_greatest_cov_mocks_reporters.c"
)
_greatest_add_c_test("${PROJECT_NAME}_test_notime_suite" FALSE
        "${PROJECT_SOURCE_DIR}/tests/test_greatest_notime.c"
)
