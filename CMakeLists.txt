cmake_minimum_required(VERSION 3.20)
project(TcpEchoServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_definitions(-DASIO_STANDALONE)
include_directories(${CMAKE_SOURCE_DIR}/external/asio/asio/include)

find_package(Threads REQUIRED)

add_executable(tcp_echo_server
        src/main.cpp
        src/Server.cpp
        src/Session.cpp
)

target_link_libraries(tcp_echo_server PRIVATE
        Threads::Threads
)
target_include_directories(tcp_echo_server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

set_target_properties(tcp_echo_server PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)