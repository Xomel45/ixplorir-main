cmake_minimum_required(VERSION 4.0)
project(ixplorir LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Static linking (на Windows через llvm-mingw)
if(WIN32)
    add_link_options(-static -static-libgcc -static-libstdc++)
endif()

include(FetchContent)

# GLFW (без примеров и тестов)
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# volk (Vulkan meta-loader — без прямой линковки к libvulkan)
FetchContent_Declare(volk
    GIT_REPOSITORY https://github.com/zeux/volk.git
    GIT_TAG        vulkan-sdk-1.3.280.0
)
FetchContent_MakeAvailable(volk)

# Dear ImGui
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.91.6
)
FetchContent_MakeAvailable(imgui)

# ImGui как статическая библиотека с нужными бэкендами
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp
)
target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui PUBLIC glfw volk)
target_compile_definitions(imgui PUBLIC IMGUI_IMPL_VULKAN_USE_VOLK)

# stb (stb_image)
FetchContent_Declare(stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(stb)

add_library(stb_image STATIC src/ui/stb_image_impl.cpp)
target_include_directories(stb_image PUBLIC ${stb_SOURCE_DIR})

# Путь до shared.h из ixplorir-driver
set(IXPLORIR_DRIVER_SHARED_DIR
    "${CMAKE_SOURCE_DIR}/../ixplorir-driver/driver"
    CACHE PATH "Path to ixplorir-driver shared headers")

# Исходники приложения
set(SOURCES
    src/main.cpp
    src/ui/ui.cpp
    src/ui/icon_manager.cpp
    src/core/file_ops.cpp
)

if(WIN32)
    list(APPEND SOURCES src/platform/windows/driver_bridge.cpp)
endif()

add_executable(ixplorir ${SOURCES})

target_include_directories(ixplorir PRIVATE
    src
    ${IXPLORIR_DRIVER_SHARED_DIR}
)

target_link_libraries(ixplorir PRIVATE glfw volk imgui stb_image)

if(WIN32)
    target_link_libraries(ixplorir PRIVATE advapi32)
endif()
