cmake_minimum_required(VERSION 3.16)
project(netsim VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Werror -pedantic)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(nlohmann_json)

add_library(netsim_core
  src/packet.cpp
  src/routing_table.cpp
  src/arp.cpp
  src/switch.cpp
  src/router.cpp
  src/topology.cpp
  src/simulator.cpp
)
target_include_directories(netsim_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(netsim_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(netsim src/main.cpp)
target_link_libraries(netsim PRIVATE netsim_core)

enable_testing()
add_subdirectory(tests)
