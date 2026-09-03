set(CM_VERSION 3.20)
cmake_minimum_required(VERSION ${CM_VERSION} FATAL_ERROR)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SOURCE 
	src/Main.cpp
	src/Application.cpp
	external/src/glad.c
	)
set(PROJECT_NAME "Simple3DViewPort")
	
project(${PROJECT_NAME} CXX)
include(FetchContent)

# Fetch GLFW
FetchContent_Declare(
	GLFW
	GIT_REPOSITORY https://github.com/glfw/glfw.git
	GIT_TAG 3.5.1
	)
FetchContent_MakeAvailable(glfw)

# Fetch GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
)
FetchContent_MakeAvailable(glm)



#=============================================================
#==== ADD EXECUTABLE ====
#=============================================================
add_executable(${PROJECT_NAME}
	${SOURCE}
)

# CMAKE_CURRENT_SOURCE_DIR - встроенная переменная cmake хранит путь к текущему запущенному CMakeLists
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include 
	${CMAKE_CURRENT_SOURCE_DIR}/external/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    glm
)