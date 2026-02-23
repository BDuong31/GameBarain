#ifndef TITLE_H
#define TITLE_H

#include <map>
#include <string>
#include <glm/glm.hpp>
#include <GL/glew.h>
#include <ft2build.h>
#include FT_FREETYPE_H

// Cấu trúc lưu thông tin glyph của từng ký tự
struct Character {
    GLuint TextureID;
    glm::ivec2 Size;
    glm::ivec2 Bearing;
    GLuint Advance;
};

class Title {
public:
    Title(); // Constructor để khởi tạo font và shader
    ~Title(); // Destructor để dọn dẹp tài nguyên

    float GetTextWidth(std::string text, float scale); // Hàm tính chiều rộng của chuỗi text
    void RenderText(std::string text, float x, float y, float scale, glm::vec3 color); // Hàm render text

private:
    std::map<char, Character> Characters; // Map lưu thông tin glyph của từng ký tự
    GLuint VAO, VBO, textShader; // VAO, VBO cho rendering text và shader program

    void LoadFont(const std::string& fontPath); // Hàm tải font và tạo texture cho từng ký tự
    void InitShader(); // Hàm khởi tạo shader cho rendering text
};

#endif // TITLE_H
