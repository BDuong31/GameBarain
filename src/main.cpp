#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Texture.h"
#include "audio/AudioManager.h"
#include "Title.h"
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <cstdlib>  
#include <iomanip>
#include <sstream>
#include <ctime>    

// Tài nguyên shader (vertex và fragment) cho rendering
static const char* vertexShaderSource = R"(
#version 150
in vec3 aPos;
in vec2 aTexCoord;
out vec2 TexCoords;
void main() {
    gl_Position = vec4(aPos, 1.0);
    TexCoords = aTexCoord;
}
)";

static const char* fragmentShaderSource = R"(
#version 150
in vec2 TexCoords;
out vec4 FragColor;
uniform sampler2D texture1;
void main() {
    FragColor = texture(texture1, TexCoords);
}
)";

// Dũ liệu vertices cho background
float verticesBackground[] = {
    // Vị trí        // UV
    -1.0f, -1.0f, 0.0f, 0.0f,  
     1.0f, -1.0f, 1.0f, 0.0f,  
     1.0f,  1.0f, 1.0f, 1.0f,  
    -1.0f,  1.0f, 0.0f, 1.0f   
};

// Dữ liệu indices cho background
unsigned int indicesBackground[] = { 0, 1, 2, 2, 3, 0 };

// Dữ liệu vertices cho button
static float buttonVertices[] = {
    0.85f, 1.0f, 0.0f, 0.0f, 0.0f,  // Trái dưới
    1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Phải dưới
    1.0f, 0.8f, 0.0f, 1.0f, 1.0f,  // Phải trên
    0.85f, 0.8f, 0.0f, 0.0f, 1.0f   // Trái trên
};

// Dữ liệu indices cho button
static unsigned int buttonIndices[] = { 0, 1, 2, 2, 3, 0 };

// Định nghĩa thông tin về hình tròn
struct Circle {
    float x, y; // Vị trí của hình tròn
    float scaleX, scaleY; // Kích thước của hình tròn
};

// Khởi tạo danh sách các hình tròn với vị trí và kích thước
std::vector<Circle> circles = {
    {-0.7f, 0.55f, 0.15f, 0.2f},
    {-0.2f, 0.45f, 0.15f, 0.2f},
    {-0.6f, -0.15f, 0.15f, 0.2f},
    {-0.3f, -0.65f, 0.15f, 0.2f},
    {-0.07f, -0.07f, 0.15f, 0.2f},
    { 0.1f,-0.65f, 0.15f, 0.2f},
    { 0.45f, -0.07f, 0.15f, 0.2f},
    { 0.7f,-0.65f, 0.15f, 0.2f},
    { 0.65f, 0.35f, 0.15f, 0.2f},
    { 0.3f, 0.35f, 0.15f, 0.2f},
};

// Hàm vẽ hình tròn
void drawCircle(const Texture& texture, const Circle& circle) {
    // Thiết lập VAO và VBO cho hình tròn
    GLuint circleVAO, circleVBO;
    glGenVertexArrays(1, &circleVAO);
    glGenBuffers(1, &circleVBO);

    // Tính toán vị trí và kích thước của hình tròn
    float vertices[] = {
        // Vị trí             // UV
        -circle.scaleX + circle.x, -circle.scaleY + circle.y, 0.0f, 0.0f, 0.0f,  // Trái dưới
         circle.scaleX + circle.x, -circle.scaleY + circle.y, 0.0f, 1.0f, 0.0f,  // Phải dưới
         circle.scaleX + circle.x,  circle.scaleY + circle.y, 0.0f, 1.0f, 1.0f,  // Phải trên
        -circle.scaleX + circle.x,  circle.scaleY + circle.y, 0.0f, 0.0f, 1.0f   // Trái trên
    };

    // Dữ liệu indices cho hình tròn
    unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

    // Thiết lập VAO, VBO, EBO cho hình tròn
    glBindVertexArray(circleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, circleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Thiết lập EBO cho hình tròn
    GLuint EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Thiết lập vị trí vertex và UV
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Bind texture
    texture.Bind();

    // Vẽ hình tròn
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    // Dọn dẹp
    glDeleteBuffers(1, &circleVBO);
    glDeleteVertexArrays(1, &circleVAO);
    glDeleteBuffers(1, &EBO);
}

// Định nghĩa thông tin về nhân vật
struct Sharacter {
    float x, y;  // Vị trí của nhân vật
    float scaleX, scaleY;  // Kích thước của nhân vật
};

// Khởi tạo nhân vật
//std::srand(static_cast<unsigned int>(std::time(0)));
int randIndex = std::rand() % circles.size(); // Chọn ngẫu nhiên một hình tròn từ danh sách để đặt nhân vật ban đầu
float randomX = circles[randIndex].x; // Vị trí X ngẫu nhiên của nhân vật dựa trên hình tròn được chọn
float randomY = circles[randIndex].y; // Vị trí Y ngẫu nhiên của nhân vật dựa trên hình tròn được chọn
Sharacter sharacter = {randomX, randomY, 0.2f, 0.2f}; // Khởi tạo nhân vật với vị trí ngẫu nhiên và kích thước mặc định
float rotationAngle = 0.0f; // Góc quay ban đầu của nhân vật (0 độ, hướng về phía trước)
float targetX = sharacter.x; // Mục tiêu X ban đầu của nhân vật (bằng vị trí hiện tại)
float targetY = sharacter.y; // Mục tiêu Y ban đầu của nhân vật (bằng vị trí hiện tại)
int randNpc = std::rand() % circles.size(); // Chọn ngẫu nhiên một hình tròn từ danh sách để đặt NPC ban đầu
float npcX = circles[randNpc].x; // Vị trí X ngẫu nhiên của NPC dựa trên hình tròn được chọn
float npcY = circles[randNpc].y; // Vị trí Y ngẫu nhiên của NPC dựa trên hình tròn được chọn
Sharacter npc = { npcX, npcY, 0.2f, 0.2f}; // Khởi tạo NPC với vị trí ngẫu nhiên và kích thước mặc định
float targetXNpc = npc.x; // Mục tiêu X ban đầu của NPC (bằng vị trí hiện tại)
float targetYNpc = npc.y; // Mục tiêu Y ban đầu của NPC (bằng vị trí hiện tại)
float npcAngle = 0.0f; // Góc quay ban đầu của NPC (0 độ, hướng về phía trước)
bool isMoving = false;  // Trạng thái di chuyển của nhân vật (ban đầu là không di chuyển)
bool isNpc = true; // Trạng thái di chuyển của NPC (ban đầu là di chuyển)
int randStep = 3 + std::rand() % 3; // Số bước ngẫu nhiên mà NPC sẽ di chuyển trước khi tăng cấp (từ 3 đến 5 bước)
int level = 1; // Cấp độ ban đầu của trò chơi (bắt đầu từ cấp 1)
std::string strlevel = "level 1"; // Chuỗi hiển thị cấp độ ban đầu (bắt đầu từ "level 1")

// Hàm tăng cấp độ
void levelUp(){ 
    // Cập nhật số bước ngẫu nhiên mới cho NPC
    randStep = 3 + std::rand() % 3;

    // Tăng cấp độ và cập nhật chuỗi hiển thị cấp độ
    level += 1;
    strlevel = "level " + std::to_string(level);
    isNpc = true;
    std::cout << level << std::endl;
}

bool isOver = false;
bool isStart = true;

// Hàm vẽ nhân vật
void drawSharacter(const Texture& texture, const Sharacter& sharacter,const float& Angle) {
    // Thiết lập VAO và VBO cho nhân vật
    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Tính toán vị trí và kích thước của nhân vật
    float cosA = cos(Angle);
    float sinA = sin(Angle);

    // Dữ liệu vertices cho nhân vật (bao gồm vị trí và UV), sẽ được xoay theo góc `rotationAngle`
    float vertices[] = {
        -sharacter.scaleX, -sharacter.scaleY, 0.0f, 0.0f, 0.0f,
         sharacter.scaleX, -sharacter.scaleY, 0.0f, 1.0f, 0.0f,
         sharacter.scaleX,  sharacter.scaleY, 0.0f, 1.0f, 1.0f,
        -sharacter.scaleX,  sharacter.scaleY, 0.0f, 0.0f, 1.0f
    };

    // Xoay các đỉnh của nhân vật theo góc `rotationAngle` và dịch chuyển chúng đến vị trí của nhân vật
    for (int i = 0; i < 4; i++) {
        float x = vertices[i * 5];
        float y = vertices[i * 5 + 1];

        vertices[i * 5]     = cosA * x - sinA * y + sharacter.x;
        vertices[i * 5 + 1] = sinA * x + cosA * y + sharacter.y;
    }

    // Dữ liệu indices cho nhân vật
    unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

    // Thiết lập VAO, VBO, EBO cho nhân vật
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Thiết lập EBO cho nhân vật
    GLuint EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Thiết lập vertex
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Bind texture
    texture.Bind();

    // Vẽ nhân vật
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    // Dọn dẹp
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &EBO);
}

// Danh sách các bước di chuyển của NPC để kiểm tra đường đi của người chơi
std::vector<std::pair<float, float>> npcPath;

// Hàm kiểm tra đường đi của người chơi so với đường đi của NPC
void checkPlayerPath() {
    // Kiểm tra xem vị trí mục tiêu của người chơi có nằm trong đường đi của NPC hay không
    bool isValidMove = false;

    // Duyệt qua tất cả các bước di chuyển của NPC để kiểm tra
    for (const auto& step : npcPath) {
        if (step.first == targetX && step.second == targetY) {
            isValidMove = true;
            break;
        }
    }

    // Nếu người chơi đi sai đường, hiển thị thông báo và kết thúc trò chơi
    if (!isValidMove) {
        std::cout << "Bạn đã đi sai!" << std::endl;
        isOver = true;
    }
}

// Callback chuột
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    // Kiểm tra nếu nút chuột trái được nhấn
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        // Lấy vị trí chuột khi nhấn
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos); 

        // Chuyển đổi tọa độ chuột từ pixel -> OpenGL (-1 -> 1)
        int width, height;
        glfwGetWindowSize(window, &width, &height);
        float xNDC = (xpos / width) * 2.0f - 1.0f;
        float yNDC = 1.0f - (ypos / height) * 2.0f;

        // Kiểm tra nếu trò chơi đã kết thúc, hiển thị popup và kiểm tra vị trí click để replay hoặc exit
        if (isOver){
            // Xác định vùng của nút "Exit" và "Replay
            float exitLeft   =  0.05f;
            float exitRight  =  0.45f;
            float exitTop    = 0.101f;
            float exitBottom = -0.105f;

            float replayLeft   =  -0.45f;
            float replayRight  =  -0.05f;
            float replayTop    = 0.1f;
            float replayBottom = -0.1f;

            // Kiểm tra nếu click vào nút "Exit"
            if (xNDC >= exitLeft && xNDC <= exitRight &&
                yNDC >= exitBottom && yNDC <= exitTop) {
                glfwSetWindowShouldClose(window, true); // Đóng cửa sổ và kết thúc trò chơi
            }

            // Kiểm tra nếu click vào nút "Replay"
            if (xNDC >= replayLeft && xNDC <= replayRight &&
                yNDC >= replayBottom && yNDC <= replayTop) {
                // Khởi tạo lại trạng thái trò chơi để bắt đầu lại
                isOver = false;
                level = 1;
                strlevel = "level 1";
                randStep = 3 + std::rand() % 3;
                npcPath.clear();
                randIndex = std::rand() % circles.size();
                randomX = circles[randIndex].x;
                randomY = circles[randIndex].y;
                sharacter = {randomX, randomY, 0.2f, 0.2f};
                rotationAngle = 0.0f;
                targetX = sharacter.x;
                targetY = sharacter.y;
                randNpc = std::rand() % circles.size();
                npcX = circles[randNpc].x;
                npcY = circles[randNpc].y;
                npc = { npcX, npcY, 0.2f, 0.2f};
                targetXNpc = npc.x;
                targetYNpc = npc.y;
                npcAngle = 0.0f;
                isMoving = false;
                isNpc = true;
                randStep = 3 + std::rand() % 3;
                level = 1;
                strlevel = "level 1";
                isStart = true;
            }
        }
        else {
            // Kiểm tra xem chuột có nằm trong hình tròn không
            for (auto& circle : circles) {
                float distance = sqrt(pow(xNDC - circle.x, 2) + pow(yNDC - circle.y, 2));
            
                if (distance < circle.scaleX) {  // Nếu click gần hình tròn
                    float distance = sqrt(pow(xNDC - circle.x, 2) + pow(yNDC - circle.y, 2));
                    
                    // Nếu click vào hình tròn, đặt mục tiêu di chuyển của nhân vật đến vị trí của hình tròn đó
                    if (distance < circle.scaleX) {  
                        targetX = circle.x;
                        targetY = circle.y;
                        if (!isNpc){
                            isMoving = true; 
                            sharacter = {sharacter.x, sharacter.y, 0.5f, 0.8f};
                        };
                        checkPlayerPath();
                        return;
                    }// Đã di chuyển đến hình tròn, thoát ra
                }
            }
        }
    }
}

// Hàm cập nhật vị trí của nhân vật dựa trên mục tiêu di chuyển
void updateCharacterPosition() {
    // Nếu NPC đang di chuyển, nhân vật sẽ không di chuyển
    if (isNpc) { 
        isMoving = false;
     };

    // Nếu nhân vật đang di chuyển, cập nhật vị trí của nhân vật theo hướng mục tiêu
    if (isMoving) {
        // Tính toán vector hướng từ vị trí hiện tại đến mục tiêu
        float dx = targetX - sharacter.x;
        float dy = targetY - sharacter.y;
        float length = sqrt(dx * dx + dy * dy);

        // Nếu đã đến gần mục tiêu, dừng di chuyển và đặt lại kích thước của nhân vật
        if (length < 0.01f) {
            isMoving = false; 
            isNpc = true;
            sharacter = {sharacter.x, sharacter.y, 0.2f, 0.2f};
        } else { // Nếu chưa đến mục tiêu, tiếp tục di chuyển theo hướng đã tính toán
            dx /= length;
            dy /= length;
            float speed = 0.01f;
            sharacter.x += dx * speed;
            sharacter.y += dy * speed;
            rotationAngle = atan2(targetY - sharacter.y, targetX - sharacter.x) + 89.5f;
        }
    }
}

// Hàm cập nhật vị trí của NPC dựa trên mục tiêu di chuyển
void updateNpcPosition() {
    if (isMoving) { 
    }; // Kiểm tra trạng thái di chuyển

    // Nếu NPC đang di chuyển, cập nhật vị trí của NPC theo hướng mục tiêu
    if (isNpc) {
        float dx, dy, length;

        // Nếu NPC đã đến gần mục tiêu, chọn ngẫu nhiên một mục tiêu mới từ danh sách hình tròn (tránh chọn lại vị trí hiện tại) và đặt lại kích thước của NPC
        if (targetXNpc == npc.x && targetYNpc == npc.y){
            do {
                randNpc = std::rand() % circles.size();
                targetXNpc = circles[randNpc].x;
                targetYNpc = circles[randNpc].y;
            } while (targetXNpc == npc.x && targetYNpc == npc.y);

            // Đặt lại kích thước của NPC khi chọn mục tiêu mới
            npc = { npc.x, npc.y, 0.35f, 0.3f};
        }

        // Tính toán vector hướng từ vị trí hiện tại đến mục tiêu
        dx = targetXNpc - npc.x;
        dy = targetYNpc - npc.y;
        length = sqrt(dx * dx + dy * dy);

        // Lưu vị trí mới của NPC vào npcPath nếu nó khác với vị trí cuối cùng đã lưu (để kiểm tra đường đi của người chơi)
        if (npcPath.empty() || (npc.x != npcPath.back().first || npc.y != npcPath.back().second)) {
            npcPath.push_back({npc.x, npc.y}); // Lưu vị trí mới của NPC
        }

        // Nếu đã đến gần mục tiêu, đặt lại vị trí của NPC và kiểm tra nếu đã hoàn thành đủ bước di chuyển để tăng cấp độ
        if (length < 0.01f) {
            npc.x = targetXNpc;
            npc.y = targetYNpc;
            npc = { targetXNpc, targetYNpc, 0.2f, 0.2f};
            isNpc = false;
            randStep -=1;
            if (randStep == 0 ){
                levelUp();
            }
        } else { // Nếu chưa đến mục tiêu, tiếp tục di chuyển theo hướng đã tính toán
            dx /= length;
            dy /= length;
            float speed = 0.01f;
            npc.x += dx * speed;
            npc.y += dy * speed;
            npcAngle = atan2(targetYNpc - npc.y, targetXNpc - npc.x) + 4.5f;
        }
    }
}

// Hàm định dạng thời gian hiển thị
std::string times = "00:00";

// Lưu thời gian bắt đầu của trò chơi để tính toán thời gian đã trôi qua
auto startTime = std::chrono::high_resolution_clock::now(); // Lưu thời gian bắt đầu

// Hàm định dạng thời gian từ giây sang định dạng MM:SS
std::string formatTime(float seconds){
    int minutes = seconds / 60;
    int second = seconds - minutes * 60;
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << minutes << ":"
               << std::setfill('0') << std::setw(2) << second;
    return ss.str();
}

// Hàm cập nhật thời gian hiển thị dựa trên thời gian đã trôi qua kể từ khi trò chơi bắt đầu
void updateTime() {
    auto currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> elapsedTime = currentTime - startTime;

    times = formatTime(elapsedTime.count());
}

//. Hàm vẽ popup khi trò chơi kết thúc
void drawPopup(const Texture& replayTexture, const Texture& exitTexture) {
    // Dữ liệu vertices cho nút "Replay"
    static float replayVertices[] = {
        -0.45f, -0.1f, 0.0f, 0.0f, 0.0f,  // Trái dưới
        -0.05f, -0.1f, 0.0f, 1.0f, 0.0f,  // Phải dưới
        -0.05f,  0.1f, 0.0f, 1.0f, 1.0f,  // Phải trên
        -0.45f,  0.1f, 0.0f, 0.0f, 1.0f   // Trái trên
    };
    
    // Dữ liệu indices cho nút "Replay"
    static unsigned int replayIndices[] = { 0, 1, 2, 2, 3, 0 };
    
    // Thiết lập vertices cho nút "Replay"
    static float exitVertices[] = {
        0.05f, -0.105f, 0.0f, 0.0f, 0.0f,  // Trái dưới
        0.45f, -0.105f, 0.0f, 1.0f, 0.0f,  // Phải dưới
        0.45f, 0.101f, 0.0f, 1.0f, 1.0f,  // Phải trên
        0.05f, 0.101f, 0.0f, 0.0f, 1.0f   // Trái trên
    };
    
    // Dữ liệu indices cho nút "Exit"
    static unsigned int exitIndices[] = { 0, 1, 2, 2, 3, 0 };
    
    // Thiết lập VAO, VBO, EBO cho nút "Replay"
    GLuint replayVAO, replayVBO, replayEBO;
    glGenVertexArrays(1, &replayVAO);
    glGenBuffers(1, &replayVBO);
    glGenBuffers(1, &replayEBO);

    glBindVertexArray(replayVAO);
    glBindBuffer(GL_ARRAY_BUFFER, replayVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(replayVertices), replayVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, replayEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(replayIndices), replayIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Bind texture và vẽ nút "Replay"
    replayTexture.Bind();

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glDeleteBuffers(1, &replayVBO);
    glDeleteVertexArrays(1, &replayVAO);
    glDeleteBuffers(1, &replayEBO);

    // Thiết lập VAO, VBO, EBO cho nút "Exit"
    GLuint exitVAO, exitVBO, exitEBO;
    glGenVertexArrays(1, &exitVAO);
    glGenBuffers(1, &exitVBO);
    glGenBuffers(1, &exitEBO);

    glBindVertexArray(exitVAO);
    glBindBuffer(GL_ARRAY_BUFFER, exitVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(exitVertices), exitVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, exitEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(exitIndices), exitIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Bind texture và vẽ nút "Exit"
    exitTexture.Bind();

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glDeleteBuffers(1, &exitVBO);
    glDeleteVertexArrays(1, &exitVAO);
    glDeleteBuffers(1, &exitEBO);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Error: Failed to initialize GLFW\n";
        return -1;
    }

    // Thiết lập phiên bản OpenGL và profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    // Tạo cửa sổ GLFW với kích thước 800x600 và tiêu đề "Brain Game - Baso"
    GLFWwindow* window = glfwCreateWindow(800, 600, "Brain Game - Baso", NULL, NULL);
    if (!window) {
        std::cerr << "❌ Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    // Thiết lập context hiện tại và đăng ký callback chuột
    glfwMakeContextCurrent(window);
    glfwSetMouseButtonCallback(window, mouse_button_callback); // Đăng ký callback
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Khởi tạo GLEW để quản lý các hàm OpenGL
    if (glewInit() != GLEW_OK) {
        std::cerr << "❌ Failed to initialize GLEW\n";
        return -1;
    }

    // Biên dịch vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // Kiểm tra lỗi biên dịch vertex shader
    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "Error: Vertex shader compilation failed: " << infoLog << std::endl;
        return -1;
    }

    // Biên dịch fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Kiểm tra lỗi biên dịch fragment shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "Error: Fragment shader compilation failed: " << infoLog << std::endl;
        return -1;
    }

    // Liên kết shaders thành một shader program
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Kiểm tra lỗi liên kết shader program
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "Error: Shader program linking failed: " << infoLog << std::endl;
        return -1;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Thiết lập dữ liệu vertices và indices cho background
    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesBackground), verticesBackground, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indicesBackground), indicesBackground, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Thiết lập dữ liệu vertices và indices cho button
    GLuint buttonVAO, buttonVBO, buttonEBO;
    glGenVertexArrays(1, &buttonVAO);
    glGenBuffers(1, &buttonVBO);
    glGenBuffers(1, &buttonEBO);

    glBindVertexArray(buttonVAO);
    glBindBuffer(GL_ARRAY_BUFFER, buttonVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(buttonVertices), buttonVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buttonEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(buttonIndices), buttonIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Tải textures
    std::vector<Texture> textures;
    textures.emplace_back("../assets/Textures/Background/galaxybackground0.png");
    textures.emplace_back("../assets/Textures/Background/galaxybackground1.png");
    Texture buttonTexture("../assets/Textures/exit-icon.png");
    Texture circleTexture("../assets/Textures/circle.png");
    std::vector<Texture> figureTexture;
    figureTexture.emplace_back("../assets/Textures/baso0.png");
    figureTexture.emplace_back("../assets/Textures/baso1.png");
    figureTexture.emplace_back("../assets/Textures/baso2.png");
    figureTexture.emplace_back("../assets/Textures/baso3.png");
    std::vector<Texture> npcTexture;
    npcTexture.emplace_back("../assets/Textures/ech0.png");
    npcTexture.emplace_back("../assets/Textures/ech1.png");
    Texture replayTexture("../assets/Textures/replay.png");
    Texture exitTexture("../assets/Textures/exit.png");

    // Biến để quản lý animation
    double lastTime = glfwGetTime();
    int currentFrame = 0;
    int currentFrameFigure = 0;
    int frameCycle = 0;  // Biến đếm chu trình của currentFrameFigure

    // Quản lý âm thanh
    AudioManager& audioManager = AudioManager::getInstance();
    audioManager.loadMusic("background", "../assets/Sounds/Relax.mp3");
    audioManager.playMusic("background", -1);

    Title title;

    // Vòng lặp chính của trò chơi
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        // Vẽ background
        glUseProgram(shaderProgram);
        textures[currentFrame % 2].Bind(); 
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        // Vẽ các hình tròn
        for (const auto& circle : circles) {
            drawCircle(circleTexture, circle);  // Vẽ hình tròn với texture và tham số (x, y, scaleX, scaleY)
        }

        // Vẽ nhân vật và NPC
        if (isMoving) {
            // Nếu nhân vật đang di chuyển, sử dụng texture thứ 4 (baso3) để hiển thị trạng thái di chuyển
            drawSharacter(figureTexture[3], sharacter, rotationAngle);
        } else {
            // Nếu nhân vật không di chuyển, sử dụng texture dựa trên chuỗi 0 → 1 → 2 → 1 → 0 để tạo hiệu ứng hoạt hình khi đứng yên
            drawSharacter(figureTexture[currentFrameFigure], sharacter, rotationAngle);
        }

        // Nếu NPC đang di chuyển, sử dụng texture thứ 2 (ech1) để hiển thị trạng thái di chuyển của NPC, ngược lại sử dụng texture thứ 1 (ech0) để hiển thị trạng thái đứng yên của NPC
        if (isNpc){
            // Nếu NPC đang di chuyển, sử dụng texture thứ 2 (ech1) để hiển thị trạng thái di chuyển của NPC
            drawSharacter(npcTexture[1], npc, npcAngle);
        } else {
            // Nếu NPC không di chuyển, sử dụng texture thứ 1 (ech0) để hiển thị trạng thái đứng yên của NPC
            drawSharacter(npcTexture[0], npc, npcAngle);
        }
        // Vẽ button
        buttonTexture.Bind();
        glBindVertexArray(buttonVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        // Vẽ text hiển thị cấp độ và thời gian, hoặc popup khi trò chơi kết thúc
        if (isOver){
            //std::cout << "Game Over" << std::endl;
            //title.RenderText("Game Over", 276.0f, 500.0f, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));
            drawPopup(replayTexture, exitTexture);
        } else {
            // Nếu trò chơi chưa kết thúc, hiển thị cấp độ và thời gian hiện tại
            title.RenderText(strlevel, 650.0f, 570.0f, 0.5f, glm::vec3(1.0f, 1.0f, 1.0f));
            title.RenderText(times, 580.0f, 570.0f, 0.5f, glm::vec3(1.0f, 1.0f, 1.0f));
        }

        // Cập nhật animation của background bằng cách thay đổi currentFrame mỗi 0.35 giây, đồng thời cập nhật currentFrameFigure theo chuỗi 0 → 1 → 2 → 1 → 0 để tạo hiệu ứng hoạt hình cho nhân vật khi đứng yên
        if (glfwGetTime() - lastTime >= 0.35) {
            currentFrame = (currentFrame + 1) % 2; // Cập nhật currentFrame để thay đổi background mỗi 0.35 giây

        // Cập nhật frame nhân vật theo chuỗi 0 → 1 → 2 → 1 → 0
        if (frameCycle == 0) {
            currentFrameFigure = 0;
        } else if (frameCycle == 1) {
            currentFrameFigure = 1;
        } else if (frameCycle == 2) {
            currentFrameFigure = 2;
        } else if (frameCycle == 3) {
            currentFrameFigure = 1;
        } else if (frameCycle == 4) {
            currentFrameFigure = 0;
        }

        // Cập nhật frame hình tròn để đảm bảo tuần tự (0 → 1 → 2 → 1 → 0)
        frameCycle = (frameCycle + 1) % 5;
            lastTime = glfwGetTime();
        }

        // Cập nhật thời gian hiển thị, vị trí của nhân vật và NPC trong mỗi khung hình
        updateTime();
        updateCharacterPosition();
        updateNpcPosition();

        // Hiển thị khung hình và xử lý sự kiện
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Dọn dẹp tài nguyên trước khi kết thúc chương trình
    for (int i = 0; i < 2; i++) textures[i].Delete();
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &buttonVAO);
    glDeleteBuffers(1, &buttonVBO);
    glDeleteBuffers(1, &buttonEBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}
