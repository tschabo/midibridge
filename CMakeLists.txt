cmake_minimum_required(VERSION 3.15)
project(midibridge CXX)

# Enable FetchContent module
include(FetchContent)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)

FetchContent_Declare(
    libremidi
    GIT_REPOSITORY https://github.com/celtera/libremidi
    GIT_TAG        v5.4.3
)

FetchContent_MakeAvailable(libremidi)

add_executable(midibridge src/main.cpp src/midibridge.cpp)
target_link_libraries(midibridge PRIVATE libremidi nlohmann_json::nlohmann_json)


install(TARGETS midibridge DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        )
