cmake_minimum_required(VERSION 3.20)

project( AnimalAgentSim
	VERSION 0
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED)

add_executable( run
	source/main.cpp
	source/GameClass.cpp
	source/GameMath.cpp
)

target_include_directories(run PRIVATE
	${CMAKE_SOURCE_DIR}/include
)
target_link_libraries(run PRIVATE SDL3::SDL3)
