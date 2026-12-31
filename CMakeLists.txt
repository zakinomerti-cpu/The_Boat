cmake_minimum_required( VERSION 3.20 )
project(the_boat)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/FileBuffer.cpp
        src/memory.cpp
        src/Sprite.cpp
		src/math.obj
		src/Background.cpp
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
    d3d9
    d3dx9
)