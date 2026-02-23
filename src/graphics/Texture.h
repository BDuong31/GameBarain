#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <string>

class Texture {
public:
    GLuint ID; // ID của texture trong OpenGL 
    int width, height, nrChannels; // Thông tin về kích thước và số kênh màu của ảnh

    Texture() = default; // Constructor mặc định
    Texture(const std::string& path); // Constructor để tải texture từ file
    void Bind(GLuint unit = 0) const; // Bind texture vào một đơn vị texture cụ thể (mặc định là 0)
    void Unbind() const; // Unbind texture khỏi đơn vị texture
    void Delete(); // Xóa texture khỏi OpenGL
};

#endif // TEXTURE_H
