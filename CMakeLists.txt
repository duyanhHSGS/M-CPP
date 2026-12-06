cmake_minimum_required(VERSION 3.20)

project(M_CPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(MCPP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

set(INCLUDE_DIR "${MCPP_ROOT}/holy_bp_genetic_blueprints")
set(SRC_DIR "${MCPP_ROOT}/sub3_to_true_adam_looksmaxxing")
set(TEST_DIR "${MCPP_ROOT}/its_over_holy_bp_autopsy")

# find the sources bro (recurse like chad)
file( GLOB_RECURSE MCPP_SOURCES 
    CONFIGURE_DEPENDS "${SRC_DIR}/*.cpp")

# exactly what it says
add_executable(m-cpp ${MCPP_SOURCES})

# this is required for some compat issue, needed for threadmaxxing
find_package(Threads REQUIRED)
# find json first, fetch if missing
find_package(nlohmann_json QUIET CONFIG)
# auto fetch for you, norallu its installed alr when installing full c dev tools
if(NOT nlohmann_json_FOUND)
    include(FetchContent)
    FetchContent_Declare(nlohmann_json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz TLS_VERIFY ON)
    FetchContent_MakeAvailable(nlohmann_json)
endif()
target_link_libraries(m-cpp PRIVATE Threads::Threads nlohmann_json::nlohmann_json)

# include the includes
target_include_directories(m-cpp PRIVATE "${INCLUDE_DIR}")

# testing! it means surgerymaxxing (autopsy only, not implants sadly)
include(CTest)
if(BUILD_TESTING)
file( GLOB_RECURSE MCPP_TEST_SOURCES 
    CONFIGURE_DEPENDS "${TEST_DIR}/*.cpp")
foreach(TEST_SOURCE ${MCPP_TEST_SOURCES}) 
get_filename_component(
    TEST_NAME "${TEST_SOURCE}" NAME_WE # because linix 
)
add_executable(${TEST_NAME} "${TEST_SOURCE}")
target_link_libraries(${TEST_NAME} PRIVATE Threads::Threads nlohmann_json::nlohmann_json)
target_include_directories(${TEST_NAME} PRIVATE "${INCLUDE_DIR}")
add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME}) #register ctest
endforeach()
endif()