include(FetchContent)

add_executable(myexe)
target_sources(myexe PRIVATE
    main.cpp
)
target_compile_features(myexe PUBLIC cxx_std_23)
target_include_directories(myexe PUBLIC ${CMAKE_CURRENT_LIST_DIR}/../include)

##########################################################################################
# Libraries
##########################################################################################


