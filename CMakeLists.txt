cmake_minimum_required(VERSION 3.10)
project(WenziAdventure C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Windows specific settings
if(WIN32)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

# Source files
set(SOURCES
    src/main.c
    src/map.c
    src/input.c
    src/ui.c
    src/history.c
    src/game.c
)

# Header files
set(HEADERS
    src/map.h
    src/input.h
    src/ui.h
    src/history.h
    src/game.h
)

# Create executable
add_executable(main ${SOURCES} ${HEADERS})

# Output to build directory
set_target_properties(main PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build
)
