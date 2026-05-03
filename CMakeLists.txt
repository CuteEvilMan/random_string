cmake_minimum_required(VERSION 3.10)
project(random_generator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -Wall -Wextra -Werror -s")

include_directories(${CMAKE_SOURCE_DIR})

set(SRC str_random.cc)
add_executable(out ${SRC})

# Windows-specific link flags
target_link_libraries(out PRIVATE
    $<$<BOOL:${WIN32}>:bcrypt>
)
