add_library(shared STATIC shared.cpp
        event.h)

# so any target linking shared can find its headers
target_include_directories(shared PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#  so nlohmann is findable via #include <nlohmann/json.hpp>
target_include_directories(shared PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
