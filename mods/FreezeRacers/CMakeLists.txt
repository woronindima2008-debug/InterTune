cmake_minimum_required(VERSION 3.16)
project(FreezeRacers LANGUAGES C CXX)

set(NFSMW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(sdk)

nfsmw_add_plugin(FreezeRacers SOURCES src/main.cpp)
