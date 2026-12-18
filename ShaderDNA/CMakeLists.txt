
add_executable(ShaderDNA
    Main.cpp
    Renderer.h
    Renderer.cpp
    ShaderLoader.h
    GUI.h
    GUI.cpp
    Framebuffer.h
    Shaders.h
    Paths.h
    Paths.cpp
)

set_target_properties(ShaderDNA PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9b
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
	json
	URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

FetchContent_MakeAvailable(glfw glm imgui json)

find_package(OpenGL REQUIRED)

set(IMGUI_DIR "${imgui_SOURCE_DIR}")

add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"

    "${IMGUI_DIR}/backends/imgui_impl_glfw.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
)

target_include_directories(imgui PUBLIC
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
)

add_library(glad STATIC
    external/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include"
)

# Core logic, shared by the app and the tests
add_library(ShaderDNACore STATIC Genome.cpp Genome.h DNA.h GenomeStorage.h)
target_include_directories(ShaderDNACore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(ShaderDNACore PUBLIC glm::glm nlohmann_json::nlohmann_json)
set_target_properties(ShaderDNACore PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)


target_link_libraries(ShaderDNA PRIVATE
    glfw
    glm::glm
    imgui
    glad
    OpenGL::GL
    ShaderDNACore
)
if(WIN32)
    target_link_libraries(ShaderDNA PRIVATE dwmapi)
endif()

# Copy shaders and assets next to the executable. This is a separate target
# instead of a POST_BUILD step, so edited shaders are copied without relinking.
add_custom_target(ShaderDNA_Resources
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shader"
        "$<TARGET_FILE_DIR:ShaderDNA>/shader"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:ShaderDNA>/assets"
    COMMENT "Copying shaders and assets"
    VERBATIM
)

add_dependencies(ShaderDNA ShaderDNA_Resources)