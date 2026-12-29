cmake_minimum_required(VERSION 3.21)

project(CodeLand LANGUAGES C CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(CodeLand
    main.cpp
    strings/cdstring.c
    files/files.c
    lists/lists.c
    syntax-highlighting/c-syntax.c
)

target_link_libraries(CodeLand PRIVATE Qt6::Widgets)
target_include_directories(CodeLand PRIVATE
    ${CMAKE_SOURCE_DIR}
)