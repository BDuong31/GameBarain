#include "Title.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>

// Constructor: Khởi tạo shader, tải font và thiết lập VAO/VBO
Title::Title() {

    // Khởi tạo shader và tải font
    InitShader();
    LoadFont("../assets/TextMesh Pro/Fonts/LiberationSans.ttf");

    // Thiết lập VAO và VBO cho rendering text
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Destructor: Xóa VAO và VBO
Title::~Title() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

// Hàm tải font và tạo texture cho từng ký tự
void Title::LoadFont(const std::string& fontPath) {

    // Khởi tạo FreeType
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
        std::cerr << "Error: Could not initialize FreeType Library\n";
        return;
    }

    // Tải font và tạo texture cho từng ký tự
    FT_Face face;
    if (FT_New_Face(ft, fontPath.c_str(), 0, &face)) {
        std::cerr << "Error: Could not load font from path: " << fontPath << "\n";
        return;
    }

    // Thiết lập kích thước pixel cho font
    FT_Set_Pixel_Sizes(face, 0, 48);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // Tạo texture cho mỗi ký tự trong bảng ASCII
    for (unsigned char c = 0; c < 128; c++) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            std::cerr << "Error: Could not load character: " << c << "\n";
            continue;
        }

        // Tạo texture OpenGL cho glyph của ký tự
        GLuint texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED,
                     face->glyph->bitmap.width, face->glyph->bitmap.rows,
                     0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);

        // Thiết lập tham số texture
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Lưu thông tin glyph của ký tự vào struct Character
        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            static_cast<GLuint>(face->glyph->advance.x)
        };

        // Lưu thông tin glyph vào map Characters
        Characters.insert(std::pair<char, Character>(c, character));
    }

    // Dọn dẹp FreeType
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
}

// Hàm tính chiều rộng của chuỗi text dựa trên thông tin glyph của từng ký tự
float Title::GetTextWidth(std::string text, float scale) {
    float width = 0.0f;
    for (char c : text) {
        Character ch = Characters[c]; // Lấy thông tin glyph của từng ký tự
        width += (ch.Advance >> 6) * scale; // Chuyển đổi từ đơn vị pixel sang OpenGL
    }
    return width;
}

// Hàm render
void Title::RenderText(std::string text, float x, float y, float scale, glm::vec3 color) {
    // Sử dụng shader và thiết lập màu sắc cho text
    glUseProgram(textShader);
    glUniform3f(glGetUniformLocation(textShader, "textColor"), color.x, color.y, color.z);
    
    // Thiết lập ma trận chiếu cho rendering text
    glm::mat4 projection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f); 
    glUniformMatrix4fv(glGetUniformLocation(textShader, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    
    // Kích hoạt blending để hỗ trợ alpha channel của texture
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Render từng ký tự trong chuỗi text
    glBindVertexArray(VAO);
    for (char c : text) {
        if (Characters.find(c) == Characters.end()) continue;

        Character ch = Characters[c];

        // Tính toán vị trí và kích thước của quad để render ký tự
        float xpos = x + ch.Bearing.x * scale;
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;
        float w = ch.Size.x * scale;
        float h = ch.Size.y * scale;

        // Tạo vertices cho quad của ký tự
        GLfloat vertices[6][4] = {
            { xpos,     ypos + h, 0.0f, 0.0f },
            { xpos,     ypos,     0.0f, 1.0f },
            { xpos + w, ypos,     1.0f, 1.0f },

            { xpos,     ypos + h, 0.0f, 0.0f },
            { xpos + w, ypos,     1.0f, 1.0f },
            { xpos + w, ypos + h, 1.0f, 0.0f }
        };

        // Render ký tự bằng cách bind texture và cập nhật VBO
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        x += (ch.Advance >> 6) * scale;
    }

    // Dọn dẹp sau khi render
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

// Hàm khởi tạo shader cho rendering text
void Title::InitShader() {
    // Vertex shader và fragment shader cho rendering text  
    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec4 vertex;
        out vec2 TexCoords;
        uniform mat4 projection;
        void main() {
            gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);
            TexCoords = vertex.zw;
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec2 TexCoords;
        out vec4 color;
        uniform sampler2D text;
        uniform vec3 textColor;
        void main() {
            vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);
            color = vec4(textColor, texture(text, TexCoords).r) * sampled;
        }
    )";

    //. Tạo và biên dịch vertex shader và fragment shader, sau đó liên kết chúng thành một shader program
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    textShader = glCreateProgram(); 
    glAttachShader(textShader, vertexShader); 
    glAttachShader(textShader, fragmentShader);
    glLinkProgram(textShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}
