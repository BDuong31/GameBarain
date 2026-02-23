// #include "ScreenGameplay.h"
// #include <iostream>

// // Tài nguyên shader (vertex và fragment) cho rendering
// static const char* vertexShaderSource = R"(
//     #version 150
//     in vec3 aPos;
//     in vec2 aTexCoord;
//     out vec2 TexCoords;
//     void main() {
//         gl_Position = vec4(aPos, 1.0);
//         TexCoords = aTexCoord;
//     }
//     )";

// static const char* fragmentShaderSource = R"(
//     #version 150
//     in vec2 TexCoords;
//     out vec4 FragColor;
//     uniform sampler2D texture1;
//     void main() {
//         FragColor = texture(texture1, TexCoords);
//     }
// )";

// // Dữ liệu vertices cho hình nền
// float verticesBackground[] = {
//     // Vị trí        // UV
//     -1.0f, -1.0f, 0.0f, 0.0f,  
//      1.0f, -1.0f, 1.0f, 0.0f,  
//      1.0f,  1.0f, 1.0f, 1.0f,  
//     -1.0f,  1.0f, 0.0f, 1.0f   
// };

// // Chỉ số cho hình nền
// unsigned int indicesBackground[] = { 0, 1, 2, 2, 3, 0 };

// // Dữ liệu vertices cho nút
// static float buttonVertices[] = {
//     0.85f, 1.0f, 0.0f, 0.0f, 0.0f,  // Trái dưới
//     1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Phải dưới
//     1.0f, 0.8f, 0.0f, 1.0f, 1.0f,  // Phải trên
//     0.85f, 0.8f, 0.0f, 0.0f, 1.0f   // Trái trên
// };

// // Vị trí và kích thước của các vòng tròn
// std::vector<Circle> circles = {
//     {-0.7f, 0.55f, 0.15f, 0.2f},
//     {-0.2f, 0.45f, 0.15f, 0.2f},
//     {-0.6f, -0.15f, 0.15f, 0.2f},
//     {-0.3f, -0.65f, 0.15f, 0.2f},
//     {-0.07f, -0.07f, 0.15f, 0.2f},
//     { 0.1f,-0.65f, 0.15f, 0.2f},
//     { 0.45f, -0.07f, 0.15f, 0.2f},
//     { 0.7f,-0.65f, 0.15f, 0.2f},
//     { 0.65f, 0.35f, 0.15f, 0.2f},
//     { 0.3f, 0.35f, 0.15f, 0.2f},
// };

// // Callback chuột
// void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
// }

// // Constructor
// ScreenGamePlay::ScreenGamePlay() : 
//     sharacter{0.0f, 0.0f, 0.2f, 0.2f}, 
//     npc{0.0f, 0.0f, 0.2f, 0.2f}, 
//     isMoving{false}, 
//     isNpc{false}, 
//     isOver{false}, 
//     level{1}, 
//     randStep{3}, 
//     strLevel{"Level 1"} {}

// // Hàm callback cho sự kiện chuột
// void ScreenGamePlay::Init(GLFWwindow* window) {
//     glfwSetMouseButtonCallback(window, mouse_button_callback);
// }

// // Hàm callback cho sự kiện chuột
// void ScreenGamePlay::Update() {
//     UpdateTime();
//     UpdateCharacterPosition();
//     UpdateNpcPosition();
// }

// // Hàm render để vẽ các đối tượng lên màn hình
// void ScreenGamePlay::Render(){
    
// }
// void ScreenGamePlay::UpdateTime() {
// }

// void ScreenGamePlay::UpdateCharacterPosition() {
// }

// void ScreenGamePlay::UpdateNpcPosition() {
// }