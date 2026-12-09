cmake_minimum_required(VERSION 3.20)
project(RewindChess LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(BUILD_SHARED_LIBS OFF)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# Get the graphics library if it is not already installed.
find_package(raylib 5.5 QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
        URL_HASH SHA256=aea98ecf5bc5c5e0b789a76de0083a21a70457050ea4cc2aec7566935f5e258e
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(raylib)
endif()

# main.cpp includes the engine and App; embed resources before compiling it.
file(GLOB_RECURSE GAME_ASSETS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")
set(EMBEDDED_ASSETS "${CMAKE_CURRENT_BINARY_DIR}/generated/EmbeddedAssets.h")
add_custom_command(OUTPUT "${EMBEDDED_ASSETS}"
    COMMAND ${CMAKE_COMMAND}
        "-DASSET_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "-DOUTPUT_FILE=${EMBEDDED_ASSETS}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedAssets.cmake"
    DEPENDS ${GAME_ASSETS} "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedAssets.cmake"
    VERBATIM)
add_executable(RewindChess WIN32 src/main.cpp src/ui/StartupError.cpp "${EMBEDDED_ASSETS}")
target_include_directories(RewindChess PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_link_libraries(RewindChess PRIVATE raylib)
if(MINGW)
    target_link_options(RewindChess PRIVATE -static -static-libgcc -static-libstdc++)
endif()
