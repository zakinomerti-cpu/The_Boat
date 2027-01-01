cmake_minimum_required( VERSION 3.20 )
project(the_boat)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
		minlzma
		GIT_REPOSITORY https://github.com/ionescu007/minlzma.git
		GIT_TAG v1.1.5
		GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(minlzma)
target_compile_definitions(minlzlib PRIVATE "_In_=")

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/FileBuffer.cpp
        src/memory.cpp
        src/Sprite.cpp
		src/math.obj
		src/Background.cpp
		src/VirtualMachine.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
		"${minlzma_SOURCE_DIR}"
		"${minlzma_SOURCE_DIR}/minlzlib"
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
        SOURCE_DIR=${CMAKE_SOURCE_DIR}
        WINVER=0x0410
        _WIN32_WINNT=0x0410
)

target_compile_options(${PROJECT_NAME} PRIVATE
        -Os
        -fno-exceptions
        -fno-rtti
        -fno-threadsafe-statics
        -fno-math-errno
		-mno-stack-arg-probe
		-freflection
)

target_link_options(${PROJECT_NAME} PRIVATE
        -nostdlib
        -Wl,-e,_entry
        -Wl,--subsystem,console:4.0
        -Wl,--strip-all
)


target_link_libraries(${PROJECT_NAME} PRIVATE
    gdiplus
    msvcrt
	winmm
    d3d9
    d3dx9
	minlzlib
)