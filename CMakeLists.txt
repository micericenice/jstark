cmake_minimum_required(VERSION 4.4)
project(jstark)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
        GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

add_executable(jstark main.cpp src/editor/Editor.cpp
        src/lang/Interpreter.cpp
        src/lang/Interpreter.h
        src/runner/runner.cpp
        src/runner/runner.h
        src/syntax/SyntaxHighlighter.cpp
        src/syntax/SyntaxHighlighter.h)

target_link_libraries(jstark
        PRIVATE ftxui::screen
        PRIVATE ftxui::dom
        PRIVATE ftxui::component
)
