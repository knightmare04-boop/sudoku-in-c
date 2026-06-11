cmake_minimum_required(VERSION 3.14)
project(SudokuOOP CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# We use FetchContent so the student doesn't need to manually configure SFML binaries
set(BUILD_SHARED_LIBS OFF)
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
)
FetchContent_MakeAvailable(SFML)

add_executable(SudokuApp src/main.cpp)

# Link against SFML graphics, window, and system modules
target_link_libraries(SudokuApp PRIVATE sfml-graphics sfml-window sfml-system)

# Ensure standard windows entry point is not forcing WinMain (simplifies setup for console execution if needed)
if (WIN32)
    set_target_properties(SudokuApp PROPERTIES WIN32_EXECUTABLE FALSE)
endif()
target_link_options(SudokuApp PRIVATE "-Wl,--defsym,_setjmp=setjmp" "-static-libgcc" "-static-libstdc++" "-static")
target_compile_definitions(SudokuApp PRIVATE SFML_STATIC)
