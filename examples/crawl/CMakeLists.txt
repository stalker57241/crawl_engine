cmake_minimum_required(VERSION 3.16)

project(crawl LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(crawlengine REQUIRED)

add_executable(crawl src/loader.c)

target_link_libraries(crawl PRIVATE crawlengine::crawlengine)