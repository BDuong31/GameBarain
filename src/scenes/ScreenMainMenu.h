// #ifndef SCREEN_MAIN_MENU_H
// #define SCREEN_MAIN_MENU_H

// #include <GL/glew.h>
// #include <GLFW/glfw3.h>
// #include "Texture.h"
// #include "audio/AudioManager.h"
// #include "Title.h"
// #include <vector>
// #include <string>

// class ScreenMainMenu {
// public:
//     ScreenMainMenu(); // Constructor
//     ~ScreenMainMenu(); // Destructor

//     void Init(); // Khởi tạo các tài nguyên cần thiết
//     void Update(); // Cập nhật logic của menu (nếu cần)
//     void Render(); // Vẽ menu
//     void HandleClick(float xNDC, float yNDC); // Xử lý sự kiện click chuột

// private:
//     GLuint VAO, VBO, EBO; // OpenGL Đối tượng cho background
//     GLuint buttonVAO, buttonVBO, buttonEBO; // OpenGL Đối tượng cho button
//     GLuint shaderProgram; // Shader program cho rendering
//     std::vector<Texture> textures; // Danh sách texture (background, button, v.v.)
//     Texture buttonTexture; // Texture cho button
//     AudioManager& audioManager = AudioManager::getInstance(); // Quản lý âm thanh
//     Title title; // Đối tượng Title để render text
//     int currentFrame; // Biến để theo dõi frame hiện tại cho animation
//     double lastTime; // Biến để theo dõi thời gian cho animation
// };

// #endif // SCREEN_MAIN_MENU_H
