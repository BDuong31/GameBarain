#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <string>
#include <map>

class AudioManager {
public:
    static AudioManager& getInstance();  // Singleton
    bool loadMusic(const std::string& name, const std::string& filePath);  // Tải nhạc MP3
    bool loadSound(const std::string& name, const std::string& filePath);  // Tải hiệu ứng âm thanh
    void playMusic(const std::string& name, int loops = -1);  // Phát nhạc nền
    void playSound(const std::string& name);  // Phát hiệu ứng âm thanh
    void stopMusic();  // Dừng nhạc nền
    void setMusicVolume(int volume);  // Điều chỉnh âm lượng nhạc nền
    void setSoundVolume(const std::string& name, int volume);  // Điều chỉnh âm lượng hiệu ứng
    void cleanup();  // Giải phóng tài nguyên

private:
    AudioManager(); // Constructor
    ~AudioManager(); // Destructor
    AudioManager(const AudioManager&) = delete; // Xoá copy constructor
    AudioManager& operator=(const AudioManager&) = delete; // Xoá copy assignment operator

    std::map<std::string, Mix_Music*> musicTracks; // Lưu trữ nhạc nền
    std::map<std::string, Mix_Chunk*> soundEffects; // Lưu trữ hiệu ứng âm thanh
};

#endif // AUDIOMANAGER_H
