#ifndef SCREEN_H
#define SCREEN_H

class ScreenBase {
public:
    virtual void Init() = 0;      // Khởi tạo màn hình
    virtual void Update() = 0;    // Xử lý logic cập nhật
    virtual void Render() = 0;    // Vẽ màn hình
    virtual void Cleanup() = 0;   // Giải phóng tài nguyên
};

#endif
