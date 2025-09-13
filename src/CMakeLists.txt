add_executable(renderer
    main.cpp
    project/scene_manager.cpp
    project/action_manager.cpp
    project/object_manager.cpp
    project/geo_data_manager.cpp
    project/geo_data_handling/geo_data_import.cpp
    project/rendering/mesh_object.cpp
    project/rendering/render_subsystem.cpp
    project/rendering/camera.cpp
    project/rendering/imgui_subsystem.cpp
    project/input_handling/input_handler.cpp
    project/geometry_generation/geometry_generation.cpp
    project/action_handling/camera_actions.cpp
    ../thirdparty/glad/glad.c
)
target_compile_features(renderer PRIVATE cxx_std_23)
target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_LIST_DIR})
target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../include)
target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../thirdparty)

target_link_libraries(renderer PRIVATE 
    imgui
    glm
    glfw
    nlohmann_json::nlohmann_json
)

set_target_properties(renderer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")