// #include "ScreenMainMenu.h"
// #include <iostream>

// // Tài nguyên shader (vertex và fragment) cho rendering
// const char* vertexShaderSource = R"(
// #version 150
// in vec3 aPos;
// in vec2 aTexCoord;
// out vec2 TexCoords;
// void main() {
//     gl_Position = vec4(aPos, 1.0);
//     TexCoords = aTexCoord;
// }
// )";

// const char* fragmentShaderSource = R"(
// #version 150
// in vec2 TexCoords;
// out vec4 FragColor;
// uniform sampler2D texture1;
// void main() {
//     FragColor = texture(texture1, TexCoords);
// }
// )";

// // Hàm kiểm tra lỗi biên dịch shader
// void CheckShaderCompile(GLuint shader, const std::string& name) {
//     GLint success;
//     GLchar infoLog[512];
//     glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
//     if (!success) {
//         glGetShaderInfoLog(shader, 512, NULL, infoLog);
//         std::cerr << "❌ Shader " << name << " compilation failed:\n" << infoLog << std::endl;
//     }
// }

// // Hàm kiểm tra lỗi liên kết shader program
// void CheckProgramLink(GLuint program) {
//     GLint success;
//     GLchar infoLog[512];
//     glGetProgramiv(program, GL_LINK_STATUS, &success);
//     if (!success) {
//         glGetProgramInfoLog(program, 512, NULL, infoLog);
//         std::cerr << "❌ Shader Program linking failed:\n" << infoLog << std::endl;
//     }
// }

// // Dữ liệu vertices
// float vertices[] = {
//     -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
//      1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
//      1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
//     -1.0f,  1.0f, 0.0f, 0.0f, 1.0f
// };

// // Chỉ số cho rendering
// unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

// // Dữ liệu vertices cho button
// float buttonVertices[] = {
//     -0.5f, -1.0f, 0.0f, 0.0f, 0.0f,  // Trái dưới
//      0.5f, -1.0f, 0.0f, 1.0f, 0.0f,  // Phải dưới
//      0.5f, -0.2f, 0.0f, 1.0f, 1.0f,  // Phải trên
//     -0.5f, -0.2f, 0.0f, 0.0f, 1.0f   // Trái trên
// };

// // Chỉ số cho button
// unsigned int buttonIndices[] = { 0, 1, 2, 2, 3, 0 };

// // Constructor
// ScreenMainMenu::ScreenMainMenu() 
//     // Khởi tạo các biến thành viên
//     : 
//       currentFrame(0), 
//       lastTime(0),
//       VAO(0), VBO(0), EBO(0), buttonVAO(0), buttonVBO(0), buttonEBO(0), shaderProgram(0) {}

// // Destructor để giải phóng tài nguyên
// ScreenMainMenu::~ScreenMainMenu() {
//     // Xóa các texture đã tải
//     for (auto& texture : textures) texture.Delete();
//     buttonTexture.Delete();

//     // Xóa các buffer và shader program
//     if (VAO) glDeleteVertexArrays(1, &VAO);
//     if (VBO) glDeleteBuffers(1, &VBO);
//     if (EBO) glDeleteBuffers(1, &EBO);
    
//     if (buttonVAO) glDeleteVertexArrays(1, &buttonVAO);
//     if (buttonVBO) glDeleteBuffers(1, &buttonVBO);
//     if (buttonEBO) glDeleteBuffers(1, &buttonEBO);
    
//     if (shaderProgram) glDeleteProgram(shaderProgram);
// }

// // Hàm khởi tạo, thiết lập shader, VAO/VBO/EBO, và tải texture
// void ScreenMainMenu::Init() {
//     // Biên dịch vertex shader 
//     GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
//     glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
//     glCompileShader(vertexShader);
//     CheckShaderCompile(vertexShader, "Vertex");

//     // Biên dịch fragment shader
//     GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
//     glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
//     glCompileShader(fragmentShader);
//     CheckShaderCompile(fragmentShader, "Fragment");

//     // Liên kết shader program
//     shaderProgram = glCreateProgram();
//     glAttachShader(shaderProgram, vertexShader);
//     glAttachShader(shaderProgram, fragmentShader);
//     glLinkProgram(shaderProgram);
//     CheckProgramLink(shaderProgram);
    
//     // Xóa shader sau khi liên kết
//     glDeleteShader(vertexShader);
//     glDeleteShader(fragmentShader);

//     // Khởi tạo VAO, VBO, EBO cho hình nền
//     glGenVertexArrays(1, &VAO);
//     glGenBuffers(1, &VBO);
//     glGenBuffers(1, &EBO);

//     // Bind và thiết lập dữ liệu cho hình nền
//     glBindVertexArray(VAO);
//     glBindBuffer(GL_ARRAY_BUFFER, VBO);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

//     // Bind và thiết lập dữ liệu cho chỉ số
//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

//     // Thiết lập attribute pointers
//     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
//     glEnableVertexAttribArray(0);
//     glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
//     glEnableVertexAttribArray(1);

//     // Unbind VAO để tránh bị ảnh hưởng bởi các thao tác sau này
//     glBindVertexArray(0);
//     // Khởi tạo VAO, VBO, EBO cho button
//     glGenVertexArrays(1, &buttonVAO);
//     glGenBuffers(1, &buttonVBO);
//     glGenBuffers(1, &buttonEBO);

//     // Bind và thiết lập dữ liệu cho button
//     glBindVertexArray(buttonVAO);
//     glBindBuffer(GL_ARRAY_BUFFER, buttonVBO);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(buttonVertices), buttonVertices, GL_STATIC_DRAW);

//     // Bind và thiết lập dữ liệu cho chỉ số button
//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buttonEBO);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(buttonIndices), buttonIndices, GL_STATIC_DRAW);

//     // Thiết lập attribute pointers cho button
//     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
//     glEnableVertexAttribArray(0);
//     glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
//     glEnableVertexAttribArray(1);

//     // Unbind VAO để tránh bị ảnh hưởng bởi các thao tác sau này
//     glBindVertexArray(0);

    
//     // Tải texture cho hình nền (có 11 frame để tạo hiệu ứng động)  
//     for (int i = 0; i <= 10; i++) {
//         textures.emplace_back("../assets/Textures/Background/galaxy" + std::to_string(i) + ".png");
//     }
//     lastTime = glfwGetTime();

//     // Tải texture cho button
//     buttonTexture = Texture("../assets/Textures/button.png");

//     // Tải nhạc nền và phát
//     audioManager.loadMusic("background", "../assets/Sounds/Relax.mp3");
//     audioManager.playMusic("background", -1);
// }

// // Hàm cập nhật để thay đổi frame của hình nền theo thời gian
// void ScreenMainMenu::Update() {
//     // Cập nhật frame của hình nền mỗi 0.35 giây để tạo hiệu ứng động
//     if (glfwGetTime() - lastTime >= 0.35) {
//         currentFrame = (currentFrame + 1) % 11;
//         lastTime = glfwGetTime();
//     }
// }

// // Hàm render để vẽ hình nền, button
// void ScreenMainMenu::Render() {
//     if (textures.empty()) return;

//     glClear(GL_COLOR_BUFFER_BIT);
//     glUseProgram(shaderProgram);

//     // Render hình nền
//     textures[currentFrame].Bind();
//     glBindVertexArray(VAO);
//     glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
//     glBindVertexArray(0);
    
//     // Render button
//     buttonTexture.Bind();
//     glBindVertexArray(buttonVAO);
//     glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
//     glBindVertexArray(0);

//     // Render text
//     glBindVertexArray(0);
//     glUseProgram(0);
//     float textWidth = title.GetTextWidth("Brain Game | Baso", 1.0f);
//     float centerX = (800.0f - textWidth) / 2.0f;
    
//     // Render tiêu đề ở giữa phía trên màn hình
//     title.RenderText("Brain Game | Baso", centerX, 500.0f, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));

// }

// // Hàm xử lý sự kiện click chuột, kiểm tra nếu click vào button thì in ra thông báo
// void ScreenMainMenu::HandleClick(float xNDC, float yNDC) {
//     if (xNDC >= -0.5f && xNDC <= 0.5f && yNDC >= -1.0f && yNDC <= -0.2f) {
//         std::cout << "Button clicked!" << std::endl;
//     }
// }
