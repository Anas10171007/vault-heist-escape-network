cmake_minimum_required(VERSION 3.16)
project(EscapeNetwork LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(SFML)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

if(MINGW)
    add_link_options(-static)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS src/*.cpp)
set(CORE_SOURCES ${ALL_SOURCES})
list(FILTER CORE_SOURCES EXCLUDE REGEX "src/gui/")
list(FILTER CORE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
if(NOT CORE_SOURCES)
    list(APPEND CORE_SOURCES src/util/Skeleton.cpp)
endif()

add_library(escapecore STATIC ${CORE_SOURCES})
target_include_directories(escapecore PUBLIC src)

file(GLOB_RECURSE GUI_SOURCES CONFIGURE_DEPENDS src/gui/*.cpp)
add_library(escapegui STATIC ${GUI_SOURCES})
target_include_directories(escapegui PUBLIC src)
target_link_libraries(escapegui PUBLIC SFML::Graphics)

add_executable(escape src/main.cpp)
target_include_directories(escape PRIVATE src)
target_link_libraries(escape PRIVATE escapecore escapegui)

add_executable(themedemo demos/themedemo.cpp)
target_link_libraries(themedemo PRIVATE escapegui escapecore)

add_executable(spritedemo demos/spritedemo.cpp)
target_link_libraries(spritedemo PRIVATE escapegui escapecore)

add_executable(spritegallery demos/spritegallery.cpp)
target_link_libraries(spritegallery PRIVATE escapegui escapecore)

add_executable(edgedemo demos/edgedemo.cpp)
target_link_libraries(edgedemo PRIVATE escapegui escapecore)

add_executable(graphdemo demos/graphdemo.cpp)
target_link_libraries(graphdemo PRIVATE escapegui escapecore)

add_executable(statepaneldemo demos/statepaneldemo.cpp)
target_link_libraries(statepaneldemo PRIVATE escapegui escapecore)

add_executable(resultdemo demos/resultdemo.cpp)
target_link_libraries(resultdemo PRIVATE escapegui escapecore)

add_executable(menudemo demos/menudemo.cpp)
target_link_libraries(menudemo PRIVATE escapegui escapecore)

add_executable(instructionsdemo demos/instructionsdemo.cpp)
target_link_libraries(instructionsdemo PRIVATE escapegui escapecore)

add_executable(mapdemo demos/mapdemo.cpp)
target_link_libraries(mapdemo PRIVATE escapegui escapecore)

add_executable(backgrounddemo demos/backgrounddemo.cpp)
target_link_libraries(backgrounddemo PRIVATE escapegui escapecore)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(tests ${TEST_SOURCES})
target_link_libraries(tests PRIVATE escapecore)

file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS tools/*.cpp)
foreach(TOOL_SOURCE ${TOOL_SOURCES})
    get_filename_component(TOOL_NAME ${TOOL_SOURCE} NAME_WE)
    add_executable(${TOOL_NAME} ${TOOL_SOURCE})
    target_link_libraries(${TOOL_NAME} PRIVATE escapecore)
endforeach()
