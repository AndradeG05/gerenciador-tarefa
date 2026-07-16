cmake_minimum_required(VERSION 3.16)
project(poo_tp1_task_manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(task_manager
    src/main.cpp
    src/member.cpp
    src/checklist_item.cpp
    src/task.cpp
    src/development_task.cpp
    src/meeting_task.cpp
    src/task_utils.cpp
    src/project.cpp
)

target_include_directories(task_manager PRIVATE src)

target_compile_options(task_manager PRIVATE -Wall -Wextra -pedantic)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(task_manager PRIVATE -fsanitize=address,undefined)
    target_link_options(task_manager PRIVATE -fsanitize=address,undefined)
endif()

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

add_executable(testes tests/test_tp2.cpp
    src/member.cpp
    src/checklist_item.cpp
    src/task.cpp
    src/development_task.cpp
    src/meeting_task.cpp
    src/task_utils.cpp
    src/project.cpp
)

target_include_directories(testes PRIVATE src)

target_compile_options(testes PRIVATE -Wall -Wextra -pedantic)

target_link_libraries(testes PRIVATE Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(testes)
