cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
include(FetchContent)
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)
project(letterpress VERSION 0.0.1 LANGUAGES CXX C)
include(CTest)
message(STATUS "COMPILING Renderer v0.0.1")
option(BUILD_TESTS "Build the tests" ON)

add_subdirectory(src)

##########################################################################################
# Fetch third party librarys
##########################################################################################
#GLFW
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4)
FetchContent_MakeAvailable(glfw)

#GLM
FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.0)
FetchContent_MakeAvailable(glm)

#json
FetchContent_Declare(json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.11.3)
FetchContent_MakeAvailable(json)

#imgui
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG v1.91.9)
FetchContent_MakeAvailable(imgui)
add_subdirectory(thirdparty/imgui-cmake)

#catch2
FetchContent_Declare(
    catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.8.0
)
FetchContent_MakeAvailable(catch2)

message(STATUS "FINISHED COMPILING")

##########################################################################################
# Enable Testing
##########################################################################################
if (BUILD_TESTS)
    add_subdirectory(tests)
    message(STATUS "DO TESTS")
endif()