cmake_minimum_required(VERSION 3.26)

project(SoulKnight
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ===== SFML 3 配置 =====
set(SFML_DIR
    "D:/SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit/SFML-3.0.2/lib/cmake/SFML"
)

find_package(SFML 3 REQUIRED COMPONENTS
    Graphics
    Window
    System
    Audio
)

# ===== 源文件 =====
file(GLOB_RECURSE SoulKnight_SOURCES
    src/*.cpp
)

# 移除 main.cpp
list(REMOVE_ITEM SoulKnight_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

# ===== 核心库 =====
add_library(SoulKnightCore ${SoulKnight_SOURCES})

target_include_directories(SoulKnightCore PUBLIC include)

target_link_libraries(SoulKnightCore
    PUBLIC
        SFML::Graphics
        SFML::Window
        SFML::System
        SFML::Audio
)

# ===== 游戏程序 =====
add_executable(SoulKnight src/main.cpp)
target_link_libraries(SoulKnight PRIVATE SoulKnightCore)

# ===== 资源复制 =====
add_custom_command(TARGET SoulKnight POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:SoulKnight>/assets
)