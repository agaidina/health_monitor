cmake_minimum_required(VERSION 3.20)

project(health_monitor VERSION 0.1.0 LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(shared)
add_subdirectory(daemon)

## -----------------------------
## Fetch nlohmann_json automatically (cross-platform)
## -----------------------------
#include(FetchContent)
#
#FetchContent_Declare(
#        json
#        GIT_REPOSITORY https://github.com/nlohmann/json.git
#        GIT_TAG v3.11.2
#)
#
## Make the library available
#FetchContent_MakeAvailable(json)
#
## -----------------------------
## Executable
## -----------------------------
#add_executable(dev_olegd_learning
#        main.cpp
#        00_data_structs.h
#        01_config_reader.h
#        02_metric_reader.h
#        03_metric_normalizer.h
#        04_metric_qualifier.h
#        system_checker.h
#        00_data_structs.cpp
#)
#
## Link the JSON library
#target_link_libraries(dev_olegd_learning
#        PRIVATE
#        nlohmann_json::nlohmann_json
#)
