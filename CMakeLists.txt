cmake_minimum_required(VERSION 3.31)
project(simdutf_example)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(fetch_github_content GIT_REPOSITORY https://github.com/CesarBerriot/fetch_github_content.git GIT_TAG 1.0.0)
FetchContent_MakeAvailable(fetch_github_content)
include(${fetch_github_content_SOURCE_DIR}/fetch_github_content.cmake)

fetch_github_content(
  discover_sources CesarBerriot 1.0.0 INCLUDE_DEFAULT
  simdutf simdutf v7.4.0
)

add_executable(simdutf_example)
discover_sources(simdutf_example)
target_link_libraries(simdutf_example PRIVATE simdutf)