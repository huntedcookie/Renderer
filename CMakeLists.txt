cmake_minimum_required(VERSION 3.5 FATAL_ERROR)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)

# option(BUILD_TESTS "Build tests" ON)

project(letterpress VERSION 0.0.1 LANGUAGES CXX C)

message("COMPILING my-project v0.0.1")


set(CMAKE_INSTALL_BINDIR "${CMAKE_CURRENT_LIST_DIR}/bin/")
add_subdirectory(src)
message("FINISHED COMPILING")

##########################################################################################
# Testing
##########################################################################################
# Testing only available if this is the main app
# Emergency override MODERN_CMAKE_BUILD_TESTING provided as well
# if((CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME OR MODERN_CMAKE_BUILD_TESTING) AND BUILD_TESTS)
#	enable_testing()
#	add_subdirectory(tests)
#endif()