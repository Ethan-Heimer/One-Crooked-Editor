cmake_minimum_required(VERSION 3.14)

set(NAME CrookedEditor)

set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)

project(${NAME} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)        
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

message("Building for ${CMAKE_BUILD_TYPE}")

message(STATUS "C Compiler:   ${CMAKE_C_COMPILER}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")

add_subdirectory("${CMAKE_SOURCE_DIR}/libs/internallibs/editor")
add_subdirectory("${CMAKE_SOURCE_DIR}/libs/internallibs/renderer")

add_subdirectory("${CMAKE_SOURCE_DIR}/plugins/test/")

file(GLOB_RECURSE SOURCE_FILES "${CMAKE_SOURCE_DIR}/kernal/*.cpp")
add_executable(${NAME}
    ${SOURCE_FILES}
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(${NAME} PRIVATE -O3)
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${NAME} PRIVATE -fsanitize=address -fno-omit-frame-pointer -g)
    target_link_options(${NAME} PRIVATE -fsanitize=address)
endif()

target_link_libraries(${NAME} PRIVATE editor)
target_link_libraries(${NAME} PRIVATE tuirenderer)

target_include_directories(${NAME} PRIVATE ${CURSES_INCLUDE_DIRS})

target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/statemachine/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/trees/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/terminal/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/coroutine/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/subprocess/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/diagnostics/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/genericgapbuffer/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/events/")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/libs/utillibs/ringbuffer/")

target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/components/systems/input/include")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/components/buffer/include")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/components/editor/include")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/components/editor/include/mutators")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/components/rendering/include")

target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/systems/include")

target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/runtime/include/constructors")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/runtime/include")

target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/api/events")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/api/enums")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/api/types")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/api/constants")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/api/interfaces")
target_include_directories(${NAME} PRIVATE "${CMAKE_SOURCE_DIR}/kernal/api/renderingcommands")

# copy API files
