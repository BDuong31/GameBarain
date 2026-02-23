#include "Texture.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <iostream>

// Constructor: Tải texture từ file và tạo texture trong OpenGL
Texture::Texture(const std::string& path) {
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    // Thiết lập wrapping và filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Tải ảnh sử dụng stb_image
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    
    if (data) {
        GLenum format;
        if (nrChannels == 1) format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;
        else format = GL_RGB; 

        // Tạo texture trong OpenGL
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << "Loaded texture: " << path << " (" << width << "x" << height << ", " << nrChannels << " channels)\n";
    } else {
        std::cerr << "Error: Failed to load texture: " << path << "\n";
    }
    
    // Giải phóng bộ nhớ của ảnh đã tải
    stbi_image_free(data);
}

// Bind texture vào một đơn vị texture cụ thể
void Texture::Bind(GLuint unit) const {
    glActiveTexture(GL_TEXTURE0 + unit); 
    glBindTexture(GL_TEXTURE_2D, ID); 
}

// Unbind texture khỏi đơn vị texture
void Texture::Unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0); 
}

// Xóa texture khỏi OpenGL
void Texture::Delete() {
    glDeleteTextures(1, &ID);
}
