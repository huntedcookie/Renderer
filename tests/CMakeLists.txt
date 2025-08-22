add_executable(tests
    project/test_object_manager.cpp
)
target_include_directories(tests PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../include)
target_compile_features(tests PRIVATE cxx_std_20)
add_test(NAME tirextrackertest COMMAND tests
	#WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/testfiles
)

target_link_libraries(tests PRIVATE 
    imgui
    glm
    glfw
    nlohmann_json::nlohmann_json
    Catch2::Catch2WithMain
)