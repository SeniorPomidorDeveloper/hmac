include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

function(add_gtest_target name file)
    add_executable(${name} ${file})
    target_link_libraries(${name} PRIVATE mac_lib GTest::gtest_main)
    if(ENABLE_COVERAGE)
        target_compile_options(${name} PRIVATE --coverage)
        target_link_options(${name} PRIVATE --coverage)
    endif()
    gtest_discover_tests(${name})
endfunction()

add_gtest_target(hmac_tests test_hmac.cpp)
add_gtest_target(hkdf_tests test_hkdf.cpp)
add_gtest_target(pbkdf2_tests test_pbkdf2.cpp)

if(ENABLE_COVERAGE)
    find_program(LCOV lcov REQUIRED)
    add_custom_target(coverage
        COMMAND ${LCOV} --zerocounters --directory ${CMAKE_BINARY_DIR}
        COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR} --output-on-failure
        COMMAND ${LCOV} --capture
                        --directory ${CMAKE_BINARY_DIR}
                        --output-file ${CMAKE_BINARY_DIR}/lcov_full.info
                        --ignore-errors mismatch,gcov
        COMMAND ${LCOV} --extract ${CMAKE_BINARY_DIR}/lcov_full.info
                        "${PROJECT_SOURCE_DIR}/src/*"
                        "${PROJECT_SOURCE_DIR}/include/*"
                        --output-file ${CMAKE_BINARY_DIR}/lcov.info
        VERBATIM
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Coverage -> ${CMAKE_BINARY_DIR}/lcov.info"
    )
endif()
