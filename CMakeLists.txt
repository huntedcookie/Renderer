cmake_minimum_required(VERSION 3.5 FATAL_ERROR)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)

project(letterpress VERSION 0.0.1 LANGUAGES CXX C)

message("COMPILING my-project v0.0.1")

option(BUILD_TESTS "Build the tests" ON)

set(CMAKE_INSTALL_BINDIR "${CMAKE_CURRENT_LIST_DIR}/bin/")
add_subdirectory(src)
message("FINISHED COMPILING")

##########################################################################################
# Testing
##########################################################################################
if (BUILD_TESTS)
    message("DO TESTS")
	add_subdirectory(tests)
endif()