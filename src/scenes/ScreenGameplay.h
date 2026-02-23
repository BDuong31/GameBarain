// #ifndef SCREENGAMEPLAY_H
// #define SCREENGAMEPLAY_H

// #include <GL/glew.h>
// #include <GLFW/glfw3.h>
// #include "Texture.h"
// #include "audio/AudioManager.h"
// #include "Title.h"
// #include <iostream>
// #include <vector>
// #include <string>
// #include <thread>
// #include <chrono>
// #include <cstdlib>
// #include <iomanip>
// #include <sstream>
// #include <ctime>

// // Định nghĩa lưu trữ thông tin về hình tròn
// struct Circle {
//     float x, y;
//     float scaleX, scaleY;
// };

// // Định nghĩa lưu trữ thông tin về nhân vật
// struct Sharacter {
//     float x, y;
//     float scaleX, scaleY;
// };

// class ScreenGamePlay {
// public:
//     ScreenGamePlay(); // Constructor để khởi tạo các biến và tài nguyên cần thiết
//     void Init(GLFWwindow* window); // Hàm khởi tạo, tải textures, thiết lập shaders, và các biến ban đầu
//     void Update(); // Hàm cập nhật logic trò chơi, di chuyển nhân vật, kiểm tra va chạm, và cập nhật thời gian
//     void Render(); // Hàm vẽ tất cả các thành phần của trò chơi lên
//     void HandleMouseClick(double xpos, double ypos); // Hàm xử lý sự kiện click chuột, kiểm tra xem người chơi có click vào nút nào không
//     bool IsGameOver() const; // Hàm kiểm tra xem trò chơi đã kết thúc chưa, dựa trên biến isOver

// private:
//     void LoadTextures(); // Hàm tải tất cả các textures cần thiết cho trò chơi
//     void SetupShaders(); // Hàm thiết lập shader program cho việc vẽ
//     void DrawCircle(const Texture& texture, const Circle& circle); // Hàm vẽ hình tròn sử dụng texture
//     void DrawSharacter(const Texture& texture, const Sharacter& sharacter, float angle); // Hàm vẽ nhân vật sử dụng texture và góc quay
//     void UpdateCharacterPosition(); // Hàm cập nhật vị trí của nhân vật dựa trên biến isMoving và targetX/Y
//     void UpdateNpcPosition(); // Hàm cập nhật vị trí của NPC dựa trên biến isNpc và targetXNpc/YNpc
//     void CheckPlayerPath(); // Hàm kiểm tra xem người chơi có đi đúng đường hay không, cập nhật level và thời gian nếu cần
//     void LevelUp(); // Hàm tăng cấp độ khi người chơi hoàn thành một level
//     void UpdateTime(); // Hàm cập nhật thời gian chơi và định dạng nó thành chuỗi hiển thị
//     void DrawPopup(); // Hàm vẽ popup khi trò chơi kết thúc, hiển thị thời gian và cấp độ đạt được

//     GLuint shaderProgram; // ID của shader program sử dụng để vẽ
//     std::vector<Circle> circles; // Vector lưu trữ thông tin về các hình
//     Sharacter sharacter; // Biến lưu trữ thông tin về nhân vật chính
//     Sharacter npc; // Biến lưu trữ thông tin về NPC
//     std::vector<std::pair<float, float>> npcPath; // Vector lưu trữ đường đi của NPC
//     std::vector<Texture> textures; // Vector lưu trữ các texture cho hình tròn và nhân vật
//     std::vector<Texture> figureTextures; // Vector lưu trữ các texture cho nhân vật chính
//     std::vector<Texture> npcTextures;  // Vector lưu trữ các texture cho NPC
//     Texture buttonTexture, circleTexture, replayTexture, exitTexture; // Texture cho nút bấm, hình tròn, nút replay và exit
//     Title title; // Đối tượng Title để render text
    
//     float rotationAngle, npcAngle; // Biến lưu trữ góc quay của nhân vật và NPC
//     float targetX, targetY; // Biến lưu trữ vị trí mục tiêu mà nhân vật sẽ di chuyển đến
//     float targetXNpc, targetYNpc; // Biến lưu trữ vị trí mục tiêu mà NPC sẽ di chuyển đến
//     bool isMoving, isNpc, isOver, isStart; // Biến lưu trữ trạng thái di chuyển của nhân vật, trạng thái di chuyển của NPC, trạng thái kết thúc trò chơi và trạng thái bắt đầu trò chơi
//     int randStep, level; // Biến lưu trữ bước di chuyển ngẫu nhiên của NPC và cấp độ hiện tại của trò chơi
//     std::string strLevel, timeStr; // Biến lưu trữ chuỗi hiển thị cấp độ và thời gian chơi
//     std::chrono::high_resolution_clock::time_point startTime; // Biến lưu trữ thời điểm bắt đầu chơi để tính toán thời gian chơi
// };

// #endif // SCREENGAMEPLAY_H
