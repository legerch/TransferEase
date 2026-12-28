# CMakeLists file based on project template repository: https://github.com/legerch/projects-template
## Template file version: 2026-12-28

cmake_minimum_required(VERSION 3.28)

# Set project properties
set(PROJECT_NAME ${PRJ_ID}-tests)     # "PRJ_ID" is inherited from library project

# Set project configuration
## Generic properties
project(${PROJECT_NAME} LANGUAGES CXX)

# Set minimum C++ standard required (enforced on target via "target_compile_features()")
set(PROJECT_VERSION_MIN_CPP 20)     # Tests use designated initializers (library itself only requires C++17)
message(STATUS "Project \"${PROJECT_NAME}\" will use at least C++ standard ${PROJECT_VERSION_MIN_CPP}")

# Define project options
# Example: option(TEASE_TESTS_ENABLE_FEAT1 "Use to enable/disable feature1 for tests." ON)

# Set needed packages
### Example: find_package(nlohmann_json 3.11.3 REQUIRED)
find_package(GTest 1.11.0 REQUIRED)

# Defines useful path variables for easier CMake configuration
set(PROJECT_DIR_TESTS_EXTERNAL_RSC  "${CMAKE_CURRENT_SOURCE_DIR}/external-ressources/")

# Manage library files
## Set tests compilation definitions
set(PROJECT_DEFS_PRIV
    TEASE_TESTS_DIR_EXTERNAL_RSC="${PROJECT_DIR_TESTS_EXTERNAL_RSC}"
)

## Set library linking
### Linking dirs
set(PROJECT_LINKING_DIR

)

### Linking libs
set(PROJECT_LINKING_LIB
    ${PRJ_ID}::${PRJ_ID}    # Library to test

    GTest::gtest_main
)

## Set tests files
set(PROJECT_HEADERS
    helpers/testsrsc.h
)

set(PROJECT_SOURCES
    helpers/testsrsc.cpp

    net/bytesarray_tests.cpp
    net/url_tests.cpp

    tools/enumflag_tests.cpp

    version/semver_tests.cpp
)

# Add files to the test application
set(PROJECT_FILES ${PROJECT_HEADERS} ${PROJECT_SOURCES})
add_executable(${PROJECT_NAME} ${PROJECT_FILES})

# Set minimum C++ standard required
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_${PROJECT_VERSION_MIN_CPP})
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_EXTENSIONS OFF)    # Use standard C++ only ("-std=c++17" instead of "-std=gnu++17" on GCC/Clang)

# Set output directory: same as library one (Windows: DLLs of library and its dependencies are deployed there), except if already set by parent project
if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_DIR_GENERATED}")
endif()

# Link needed libraries
target_link_directories(${PROJECT_NAME} PRIVATE ${PROJECT_LINKING_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_LINKING_LIB})

# Specify compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
    ## GCC
    $<$<CXX_COMPILER_ID:GNU>:
        -Wall                           # Enable most common warnings
        -Wextra                         # Enable additional warnings (unused parameters, etc...)
        -Werror=return-type             # Missing "return" in a non-void function is an error (undefined behaviour otherwise)
        -Wshadow                        # Warn when a variable hides another one (local, member, global)
        -Wlogical-op                    # Warn about suspicious logical operations (like "a == 1 && a == 1")
        -Wduplicated-cond               # Warn about same condition used multiple times in an "if/else if" chain
        -Wduplicated-branches           # Warn when "if" and "else" branches are identical
    >

    ## Clang/AppleClang
    $<$<CXX_COMPILER_ID:Clang,AppleClang>:
        -Wall                           # Enable most common warnings
        -Wextra                         # Enable additional warnings (unused parameters, etc...)
        -Werror=return-type             # Missing "return" in a non-void function is an error (undefined behaviour otherwise)
        -Wshadow                        # Warn when a variable hides another one (local, member, global)
        -Werror=unguarded-availability  # Using an API newer than deployment target check is an error (crash on older systems otherwise)
    >

    ## MSVC
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4                             # High warning level (equivalent of "-Wall -Wextra")
        /we4715                         # C4715 warning "not all control paths return a value" is an error (same as "-Werror=return-type")
        /wd4251                         # Disable C4251 warning: "class needs to have dll-interface" (noise when exported classes use STL/Qt members)
        /permissive-                    # Standard conformance mode: reject invalid code accepted by MSVC by default
        /Zc:__cplusplus                 # "__cplusplus" macro reports the real C++ standard used (always "199711L" otherwise)
    >
)

# Compile needed definitions
## Application tests related
target_compile_definitions(${PROJECT_NAME} PRIVATE ${PROJECT_DEFS_PRIV})

# Specify include directories
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})     # Allow to include "helpers/xxx.h" from any test file

# Windows: copy needed DLLs (library, Qt, etc...) next to tests executable, otherwise it can't be started
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy -t $<TARGET_FILE_DIR:${PROJECT_NAME}> $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>
        COMMAND_EXPAND_LISTS
    )
endif()

# Register tests to CTest (tests list is retrieved when running "ctest", not at build time)
include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME} DISCOVERY_MODE PRE_TEST)
