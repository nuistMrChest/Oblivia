include(GoogleTest)

add_executable(process_fixture process_fixture.cpp)
add_executable(oblivia_tests
    lexer_test.cpp
    interpreter_test.cpp
    value_test.cpp
    null_test.cpp
    expression_test.cpp
    statement_test.cpp
    function_test.cpp
    process_test.cpp
)
target_link_libraries(oblivia_tests PRIVATE oblivia_core GTest::gtest_main)
target_compile_definitions(oblivia_tests PRIVATE
    PROCESS_FIXTURE="$<TARGET_FILE:process_fixture>"
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
)
add_dependencies(oblivia_tests process_fixture)
if(MSVC)
    set_property(TARGET oblivia_tests PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
gtest_discover_tests(oblivia_tests DISCOVERY_MODE PRE_TEST
    PROPERTIES TIMEOUT 15 LABELS unit)
