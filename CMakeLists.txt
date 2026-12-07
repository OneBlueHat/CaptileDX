cmake_minimum_required(VERSION 3.27)
project(CaptileDX LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(console_color
    GIT_REPOSITORY https://github.com/Patrix9999/console-color.git
    GIT_TAG a9a747c192551b452e7337eab854cd81d3567484
)
FetchContent_MakeAvailable(console_color)

include(FetchContent)
FetchContent_Declare(
    eventpp
    GIT_REPOSITORY https://github.com/wqking/eventpp
    GIT_TAG        d2db8af2a46c79f8dc75759019fba487948e9442 # v0.1.3
)
FetchContent_MakeAvailable(eventpp)

option(CAPTILE_FETCH_WINDOWS_DEPS "Fetch Windows-targeted dependencies when building for Windows" ON)

set(CAPTILE_FETCHING_WINDOWS FALSE)
if(WIN32 AND CAPTILE_FETCH_WINDOWS_DEPS)
    set(CAPTILE_FETCHING_WINDOWS TRUE)
endif()

# These dependencies are fetched for every build so no checked-out third-party
# sources are needed in the source tree.
set(SOIL2_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(soil2
    GIT_REPOSITORY https://github.com/SpartanJ/SOIL2.git
    GIT_TAG 18c62dfe47ef706f74f1b9791e0155d7debc245d
)
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.8
    GIT_SHALLOW TRUE
)
FetchContent_Declare(miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.21
    GIT_SHALLOW TRUE
)
FetchContent_Declare(tinyobjloader
    GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
    GIT_TAG v2.0.0rc13
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(soil2 imgui miniaudio tinyobjloader)

if(CAPTILE_FETCHING_WINDOWS)
    # Source dependencies are built by the active toolchain (e.g., MinGW64),
    # producing Windows binaries even when cross-compiling from Linux.
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

    set(glew-cmake_BUILD_SHARED OFF CACHE BOOL "" FORCE)
    set(glew-cmake_BUILD_STATIC ON CACHE BOOL "" FORCE)
    set(USE_GLU OFF CACHE BOOL "" FORCE)
    set(ONLY_LIBS ON CACHE BOOL "" FORCE)

    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
    )
    FetchContent_Declare(glew
        GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
        GIT_TAG glew-cmake-2.2.0
        GIT_SHALLOW TRUE
    )
    FetchContent_Declare(glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(glfw glew glm)

    if(NOT TARGET GLEW::GLEW)
        if(TARGET libglew_static)
            add_library(GLEW::GLEW ALIAS libglew_static)
        else()
            message(FATAL_ERROR "The fetched GLEW project did not define libglew_static")
        endif()
    endif()
else()
    # Native builds can use system-provided windowing and OpenGL loader libraries.
    find_package(GLEW REQUIRED)
    find_package(glfw3 REQUIRED)
    find_package(glm CONFIG QUIET)
endif()

# The app includes <soil2/SOIL2.h>, while upstream ships SOIL2.h in an
# uppercase SOIL2 directory. Create a lowercase include shim on case-sensitive
# filesystems (including Linux hosts doing MinGW cross-compilation).
set(SOIL2_COMPAT_INCLUDE_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/include")
file(MAKE_DIRECTORY "${SOIL2_COMPAT_INCLUDE_DIR}/soil2")
configure_file(
    "${soil2_SOURCE_DIR}/src/SOIL2/SOIL2.h"
    "${SOIL2_COMPAT_INCLUDE_DIR}/soil2/SOIL2.h"
    COPYONLY
)

find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

set(IMGUI_DIR "${imgui_SOURCE_DIR}")
add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_glfw.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(imgui PUBLIC
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# Keep platform-specific target names so Linux and Windows builds stay distinct
# within a single project while producing the same base executable name.
if(WIN32)
    set(CAPTILE_EXECUTABLE_TARGET captile_dx_windows)
else()
    set(CAPTILE_EXECUTABLE_TARGET captile_dx_linux)
endif()

add_executable(${CAPTILE_EXECUTABLE_TARGET}
    src/main.cpp
    src/engine/core/inits.cpp
    src/engine/object/animation.cpp
    src/engine/core/control.cpp
    src/engine/render/camera.cpp
    src/engine/render/shading/shader.cpp
    src/engine/render/shader_registry.cpp
    src/engine/render/shading/litshader.cpp
    src/engine/object/object.cpp
    src/engine/render/light.cpp
    src/engine/render/texture.cpp
    src/engine/render/shading/phong.cpp
    src/engine/render/shading/flat.cpp
    src/engine/render/shading/gouraud.cpp
    src/engine/core/audio/audioengine.cpp
    src/engine/core/audio/soundeffect.cpp
    src/engine/core/audio/soundresource.cpp
    src/engine/object/entity.cpp
    src/engine/object/scene.cpp
    src/engine/log.cpp
    src/engine/core/event.cpp
    src/engine/render/model.cpp
    src/engine/render/model_registry.cpp
    src/engine/render/texture_registry.cpp
    src/game/captile_game.cpp
    src/game/captilegameui.cpp
)
set_target_properties(${CAPTILE_EXECUTABLE_TARGET} PROPERTIES
    OUTPUT_NAME "captile_dx"
)

target_include_directories(${CAPTILE_EXECUTABLE_TARGET} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${tinyobjloader_SOURCE_DIR}"
    "${SOIL2_COMPAT_INCLUDE_DIR}"
    "${console_color_SOURCE_DIR}"
    "${miniaudio_SOURCE_DIR}"
)

if(NOT CAPTILE_FETCHING_WINDOWS)
    # Keep support for existing local Linux SOIL2 installations if available.
    target_include_directories(${CAPTILE_EXECUTABLE_TARGET} PRIVATE /usr/local/include)
    target_link_directories(${CAPTILE_EXECUTABLE_TARGET} PRIVATE /usr/local/lib)
endif()

target_link_libraries(${CAPTILE_EXECUTABLE_TARGET} PRIVATE
    OpenGL::GL
    GLEW::GLEW
    Threads::Threads
    glfw
    soil2
    imgui
    console-color
    eventpp
)

if(TARGET glm::glm)
    target_link_libraries(${CAPTILE_EXECUTABLE_TARGET} PRIVATE glm::glm)
endif()

if(MSVC)
    target_compile_options(${CAPTILE_EXECUTABLE_TARGET} PRIVATE /we4715 /we4716)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${CAPTILE_EXECUTABLE_TARGET} PRIVATE -Werror=return-type)
endif()

if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_link_options(${CAPTILE_EXECUTABLE_TARGET} PRIVATE -static)
endif()

# Shader validation uses a host tool, not a Windows-target executable.
find_program(GLSLANG_VALIDATOR NAMES glslangValidator glslang)
if(GLSLANG_VALIDATOR)
    message(STATUS "Found glslangValidator: ${GLSLANG_VALIDATOR}")
    set(SHADER_FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/phong.vert"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders/phong.frag"
    )
    add_custom_target(ValidateShaders ALL
        COMMAND "${GLSLANG_VALIDATOR}" ${SHADER_FILES}
        DEPENDS ${SHADER_FILES}
        COMMENT "Validating GLSL shaders..."
    )
    add_dependencies(${CAPTILE_EXECUTABLE_TARGET} ValidateShaders)
else()
    message(WARNING "glslangValidator not found. Shader build-time syntax checking is disabled.")
endif()
