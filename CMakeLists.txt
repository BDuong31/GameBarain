cmake_minimum_required(VERSION 3.10)
project(Game2D)

set(CMAKE_CXX_STANDARD 17)

# 🖥️ Phát hiện hệ điều hành
if(APPLE)
    message("-- Compiling on macOS")
    set(CMAKE_MACOSX_RPATH 1)
endif()

# 🏗️ Thư mục chứa mã nguồn
set(SOURCE_DIR ${CMAKE_SOURCE_DIR}/src)
set(GRAPHICS_DIR ${SOURCE_DIR}/graphics)

# 📂 Thêm tất cả file CPP vào project
file(GLOB_RECURSE SOURCES ${SOURCE_DIR}/*.cpp)

# 📌 Thêm thư mục chứa file header vào include path
include_directories(${SOURCE_DIR} ${GRAPHICS_DIR})

# 📌 Tìm và liên kết OpenGL
find_package(OpenGL REQUIRED)
include_directories(${OPENGL_INCLUDE_DIRS})

# 📌 Tìm và liên kết GLEW từ Homebrew
find_path(GLEW_INCLUDE_DIR GL/glew.h PATHS /opt/homebrew/include /usr/local/include)
find_library(GLEW_LIBRARY NAMES GLEW glew32 PATHS /opt/homebrew/lib /usr/local/lib)

if (GLEW_INCLUDE_DIR AND GLEW_LIBRARY)
    message(STATUS "Found GLEW: ${GLEW_LIBRARY}")
    include_directories(${GLEW_INCLUDE_DIR})
else()
    message(FATAL_ERROR "GLEW NOT FOUND! Install it via Homebrew: `brew install glew`")
endif()

# 📌 Tìm và liên kết GLFW
find_package(GLFW3 REQUIRED)

# 📌 Tìm và liên kết SDL2, SDL2_mixer (nếu bạn sử dụng SDL2, nếu không có thể loại bỏ)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_MIXER REQUIRED SDL2_mixer)

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_MIXER_INCLUDE_DIRS})
link_directories(${SDL2_LIBRARY_DIRS} ${SDL2_MIXER_LIBRARY_DIRS})

# 📌 Thêm stb_image.cpp vào danh sách source files
file(GLOB STB_SOURCE ${GRAPHICS_DIR}/stb_image.cpp)
list(APPEND SOURCES ${STB_SOURCE})

# 📌 Thêm source code của Title vào danh sách biên dịch (chưa liên kết)
list(APPEND SOURCES ${SOURCE_DIR}/graphics/Title.cpp)

# 🎮 Tạo executable game (phải khai báo trước khi liên kết thư viện)
add_executable(Game2D ${SOURCES})

# 📌 Tìm và liên kết FreeType (sau khi add_executable)
find_package(Freetype REQUIRED)
include_directories(${FREETYPE_INCLUDE_DIRS})

# 🔗 Liên kết thư viện
target_link_libraries(Game2D 
    ${OPENGL_LIBRARIES} 
    ${GLEW_LIBRARY} 
    ${SDL2_LIBRARIES} 
    ${SDL2_MIXER_LIBRARIES}
    glfw  
    ${FREETYPE_LIBRARIES}  # 🔗 Di chuyển FreeType xuống đây
)
