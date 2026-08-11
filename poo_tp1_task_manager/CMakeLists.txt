cmake_minimum_required(VERSION 3.16)
project(poo_tp1_task_manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_GUI "Compila a interface Qt Widgets" OFF)
option(ENABLE_ASAN "Ativa AddressSanitizer e UndefinedBehaviorSanitizer" OFF)
option(ENABLE_TSAN "Ativa ThreadSanitizer" OFF)

if(ENABLE_ASAN AND ENABLE_TSAN)
    message(FATAL_ERROR "ENABLE_ASAN e ENABLE_TSAN devem usar builds separados")
endif()

include(FetchContent)

set(JSON_BuildTests OFF CACHE INTERNAL "")
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
)
FetchContent_MakeAvailable(Catch2)

find_package(Threads REQUIRED)

add_library(project_options INTERFACE)
target_compile_options(project_options INTERFACE -Wall -Wextra -pedantic)

if(ENABLE_ASAN)
    target_compile_options(project_options INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(project_options INTERFACE -fsanitize=address,undefined)
endif()

if(ENABLE_TSAN)
    target_compile_options(project_options INTERFACE -fsanitize=thread -fno-omit-frame-pointer)
    target_link_options(project_options INTERFACE -fsanitize=thread)
endif()

add_library(task_manager_core
    src/app.cpp
    src/member.cpp
    src/checklist_item.cpp
    src/task.cpp
    src/development_task.cpp
    src/meeting_task.cpp
    src/task_utils.cpp
    src/task_factory.cpp
    src/project.cpp
    src/concurrent_task_processor.cpp
    src/serialization.cpp
    src/json_repository.cpp
    src/memory_repository.cpp
)

target_include_directories(task_manager_core PUBLIC src)
target_link_libraries(task_manager_core
    PUBLIC
        nlohmann_json::nlohmann_json
        Threads::Threads
        project_options
)

add_executable(task_manager src/main.cpp)
target_link_libraries(task_manager PRIVATE task_manager_core)

add_executable(testes
    tests/test_tp2.cpp
    tests/test_tp3.cpp
)
target_link_libraries(testes PRIVATE task_manager_core Catch2::Catch2WithMain)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(CTest)
include(Catch)
if(WIN32)
    add_test(NAME tp3_all COMMAND testes)
else()
    catch_discover_tests(testes)
endif()

add_executable(concept_violation EXCLUDE_FROM_ALL tests/concept_violation.cpp)
target_link_libraries(concept_violation PRIVATE task_manager_core)

if(BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    qt_standard_project_setup()
    qt_add_executable(gui
        src/gui_main.cpp
        src/main_window.cpp
        src/main_window.hpp
    )
    target_link_libraries(gui PRIVATE task_manager_core Qt6::Widgets)
endif()
