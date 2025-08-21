include(FetchContent)

add_executable(myexe)
target_sources(myexe PRIVATE
    main.cpp
    project/scene_manager.cpp
    project/action_manager.cpp
    project/object_manager.cpp
    project/geo_data_manager.cpp
    project/geo_data_handling/geo_data_import.cpp
    project/rendering/mesh_object.cpp
    project/rendering/render_subsystem.cpp
    project/rendering/camera.cpp
    project/input_handling/input_handler.cpp
    project/geometry_generation/geometry_generation.cpp
    project/action_handling/camera_actions.cpp
    ../thirdparty/glad/glad.c
)

target_compile_features(myexe PUBLIC cxx_std_23)
target_include_directories(myexe PUBLIC ${CMAKE_CURRENT_LIST_DIR}/../include)
target_include_directories(myexe PUBLIC ${CMAKE_CURRENT_LIST_DIR}/../thirdparty)

##########################################################################################
# Libraries
##########################################################################################

#GLFW
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4)
FetchContent_MakeAvailable(glfw)
target_link_libraries(myexe glfw)

#GLM
FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.0)
FetchContent_MakeAvailable(glm)
target_link_libraries(myexe glm)

#json
FetchContent_Declare(json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.11.3)
FetchContent_MakeAvailable(json)
target_link_libraries(myexe nlohmann_json::nlohmann_json)

#imgui
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG v1.91.9)
FetchContent_MakeAvailable(imgui)
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
target_link_libraries(imgui glfw)
target_link_libraries(myexe imgui)


