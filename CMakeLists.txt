cmake_minimum_required(VERSION 3.14)
project(libmseed_example VERSION 1.0.0 LANGUAGES C)

# C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Try to find libmseed using find_package
find_package(libmseed QUIET)

# If not found, fetch from GitHub
if(NOT libmseed_FOUND)
    message(STATUS "libmseed not found locally, fetching from GitHub...")

    include(FetchContent)

    FetchContent_Declare(
        libmseed
        GIT_REPOSITORY https://github.com/lsawade/libmseed.git
        GIT_TAG main
        GIT_SHALLOW ON
    )

    # Set options for libmseed build
    set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
    set(BUILD_STATIC_LIBS ON CACHE BOOL "" FORCE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_TESTS OFF CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(libmseed)

    message(STATUS "libmseed fetched and configured successfully")
else()
    message(STATUS "Found libmseed version ${LIBMSEED_VERSION}")
endif()

# Create example executable
add_executable(mseed_example src/mseed_example.c)

# Link against libmseed
target_link_libraries(mseed_example PRIVATE mseed::mseed)

# Print configuration summary
message(STATUS "")
message(STATUS "libmseed_example Configuration Summary:")
message(STATUS "  C Compiler:     ${CMAKE_C_COMPILER}")
message(STATUS "  Build type:     ${CMAKE_BUILD_TYPE}")
message(STATUS "  libmseed found: ${libmseed_FOUND}")
message(STATUS "")
