cmake_minimum_required(VERSION 3.24.4)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(OBLIVIA_STATIC_RELEASE
    "Build fully static Linux release binary (recommended on Alpine)"
    OFF
)

project(oblivia VERSION 0.8.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(OBLIVIA_SOURCES
    ./Process/implement/process_posix.cpp
    ./Process/implement/process_windows.cpp
    ./implement/repl.cpp
    ./implement/interpreter.cpp
    ./Situation/implement/situation.cpp
    ./TypeSystem/implement/string.cpp
    ./TypeSystem/implement/array.cpp
    ./TypeSystem/implement/number.cpp
    ./TypeSystem/implement/object.cpp
    ./TypeSystem/implement/value.cpp
    ./TypeSystem/implement/variable.cpp
    ./TypeSystem/implement/operator.cpp
    ./TypeSystem/implement/reference.cpp
    ./TypeSystem/implement/function.cpp
    ./TypeSystem/implement/function_call.cpp
    ./Tokenize/implement/checker.cpp
    ./Tokenize/implement/tokenize.cpp
    ./Expression/implement/expression.cpp
    ./Statement/implement/block.cpp
    ./Statement/implement/break.cpp
    ./Statement/implement/continue.cpp
    ./Statement/implement/else.cpp
    ./Statement/implement/expr.cpp
    ./Statement/implement/if.cpp
    ./Statement/implement/let.cpp
    ./Statement/implement/print.cpp
    ./Statement/implement/scan.cpp
    ./Statement/implement/statement.cpp
    ./Statement/implement/while.cpp
    ./Statement/implement/execute.cpp
    ./Statement/implement/move.cpp
    ./Statement/implement/borrow.cpp
    ./Statement/implement/include.cpp
    ./Statement/implement/ifn.cpp
    ./Statement/implement/ofn.cpp
    ./Statement/implement/return.cpp
)

# Windows only: add icon resource
if (WIN32)
    set(OBLIVIA_RESOURCE resource.rc)
endif()

find_package(Threads REQUIRED)
add_library(oblivia_core STATIC ${OBLIVIA_SOURCES})
target_include_directories(oblivia_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(oblivia_core PUBLIC Threads::Threads)

add_executable(oblivia main.cpp ${OBLIVIA_RESOURCE})
target_link_libraries(oblivia PRIVATE oblivia_core)

# Windows: always build with static MSVC runtime
if (MSVC)
    set_property(TARGET oblivia oblivia_core PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )

# Linux static release (recommended on Alpine)
elseif(OBLIVIA_STATIC_RELEASE)
    target_link_options(oblivia PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
    )
endif()

include(CTest)
if(BUILD_TESTING AND (NOT CMAKE_CROSSCOMPILING OR CMAKE_CROSSCOMPILING_EMULATOR))
    find_package(GTest QUIET)
    if(GTest_FOUND)
        add_subdirectory(test)
    else()
        message(WARNING "GoogleTest not found. Install GTest to build the unit tests.")
    endif()
    if(WIN32)
        set(test_interpreter "$<TARGET_FILE:oblivia>")
        if(CMAKE_CROSSCOMPILING AND CMAKE_HOST_UNIX)
            # Wine maps the host root to Z: by default.
            set(test_interpreter "Z:${test_interpreter}")
        endif()
        add_test(NAME functions COMMAND ${CMAKE_CROSSCOMPILING_EMULATOR} cmd.exe /d /c
            functions.bat "${test_interpreter}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/tests")
    else()
        find_program(SH_EXECUTABLE NAMES sh)
        if(SH_EXECUTABLE)
            add_test(NAME functions COMMAND "${SH_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/functions.sh" "$<TARGET_FILE:oblivia>")
        else()
            message(WARNING "POSIX sh not found. Skipping the functions test.")
        endif()
    endif()
    if(TEST functions)
        set_tests_properties(functions PROPERTIES TIMEOUT 60)
    endif()
endif()

find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    set(DOXYGEN_FILE_PATTERNS "*.h")
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_HAVE_DOT NO)
    set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/api")
    doxygen_add_docs(api_docs interpreter.h repl.h Expression Process Situation
        Statement Tokenize TypeSystem test)
endif()
