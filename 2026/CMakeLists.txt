cmake_minimum_required(VERSION 4.0.0)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(advent_of_code_2026 VERSION 0.1.0 LANGUAGES C CXX)

set(DEFAULT_COMPILE_FLAGS
    -Wall
    -Wextra
    -Wpedantic
    -Wunused
    -Wunused-function
    -Wunused-variable
    -Wunused-parameter

    # type safety
    -Wconversion
    -Wsign-conversion
    -Wcast-align
    -Wcast-qual
    -Wdouble-promotion
    -Wold-style-cast

    # logic/correctness
    -Wshadow
    -Wswitch-enum
    -Wnull-dereference
    -Wmisleading-indentation
    -Wformat=2

    # C++ specific
    $<$<COMPILE_LANGUAGE:CXX>:-Wnon-virtual-dtor>
    $<$<COMPILE_LANGUAGE:CXX>:-Woverloaded-virtual>
    $<$<COMPILE_LANGUAGE:CXX>:-Wold-style-cast>

    # arch specific
    -mavx
    -mavx2
    -march=native
    -mtune=native
)

set(RELEASE_FLAGS
    -D_FORTIFY_SOURCE=2
    -O3
)

set(DEBUG_FLAGS
    -g
    -O0
    -fverbose-asm
    -finstrument-functions
    -fno-inline
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
)

add_compile_options(${DEFAULT_COMPILE_FLAGS})

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(${RELEASE_FLAGS})
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(${DEBUG_FLAGS})
    add_link_options(-fsanitize=address)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lc++")
else()
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lstdc++")
endif()


add_subdirectory(utils)
add_subdirectory(day_1)
add_subdirectory(day_2)
add_subdirectory(day_3)
add_subdirectory(day_4)
add_subdirectory(day_5)
