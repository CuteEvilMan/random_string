cmake_minimum_required(VERSION 3.15)
project(codex-test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /O2 /Z7 /permissive- /utf-8 /EHsc)
endif()

add_executable(out
    main.cc
    random.cc
    charCodec.cc
)

target_link_libraries(out PRIVATE bcrypt)
