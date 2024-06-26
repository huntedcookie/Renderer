include(FetchContent)

add_executable(myexe)
target_sources(myexe PRIVATE
    main.cpp
    window_management.cpp
    glad.c
)
target_compile_features(myexe PUBLIC cxx_std_23)
target_include_directories(myexe PUBLIC ${CMAKE_CURRENT_LIST_DIR}/../include)

##########################################################################################
# Libraries
##########################################################################################

#GLFW
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw GIT_TAG 3.4)
FetchContent_MakeAvailable(glfw)
target_link_libraries(myexe glfw)

