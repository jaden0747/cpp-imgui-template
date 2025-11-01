cmake_minimum_required(VERSION 3.17)
project(application VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DFLAC__NO_DLL")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DFLAC__NO_DLL")


# Makes it so a command line doesn't start up with the program too (for windows only)
if (WIN32)
	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -mwindows")
	#set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS}  /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
endif()

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake-modules)
#find_path(OpenCV_DIR "OpenCVConfig.cmake" C:/dev/sdk/opencv/build_mingw/install DOC "Root directory of OpenCV")
link_directories(libs/glfw)

include_directories(
	libs/glad
	libs/KHR
	libs/imgui
	libs/implot
	libs/glfw
	include
)

add_subdirectory(thirdparty/spdlog)
include_directories(thirdparty/spdlog/include)

#target_link_options(application -mwindows)
file(GLOB_RECURSE SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
add_executable(application ${SOURCES})


find_package(OpenGL REQUIRED)

# add libs you need
#set(OpenCV_LIBS opencv_core opencv_imgproc opencv_highgui opencv_imgcodecs)

target_link_libraries(application PRIVATE ${OPENGL_gl_LIBRARY})

# Link against vendored GLFW static library name if present
find_library(GLFW_LIB glfw3 PATHS libs/glfw build/libs/glfw)
if (GLFW_LIB)
	target_link_libraries(application PRIVATE ${GLFW_LIB})
else()
	message(WARNING "Could not find glfw3 library; ensure it is built/available")
endif()

target_link_libraries(application PRIVATE spdlog)

# macOS frameworks needed by GLFW/OpenGL
if(APPLE)
	find_library(COCOA_LIBRARY Cocoa)
	find_library(IOKIT_LIBRARY IOKit)
	find_library(COREVIDEO_LIBRARY CoreVideo)
	target_link_libraries(application PRIVATE ${COCOA_LIBRARY} ${IOKIT_LIBRARY} ${COREVIDEO_LIBRARY})
endif()
# file(COPY resources DESTINATION /)



