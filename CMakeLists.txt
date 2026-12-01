project(FIH)
cmake_minimum_required(VERSION 3.11)
# Require modern C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#### Setup Directories ####
#Main output directory
SET(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")
# Ouput all DLLs from all libs into main build folder
SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

#### Add External Dependencies ####
add_subdirectory("lib/SFML")
set(SFML_INCS "lib/SFML/include")
link_directories("${CMAKE_BINARY_DIR}/lib/SFML/lib")

#### FIH build target ####
add_executable(FIH main.cpp game_system.cpp scene.cpp entity.cpp player.cpp fish_logic.cpp fish.cpp hook.cpp)
target_include_directories(FIH PRIVATE ${SFML_INCS})
target_link_libraries(FIH sfml-graphics)

### copy assets ###
add_custom_target(copy_resources ALL COMMAND ${CMAKE_COMMAND}
	-E copy_directory
		"${PROJECT_SOURCE_DIR}/resources"
		"${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources"
)

add_dependencies(FIH copy_resources)
