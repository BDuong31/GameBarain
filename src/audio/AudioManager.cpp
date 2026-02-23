#include "AudioManager.h"
#include <iostream>

// Triển khai mẫu Singleton để quản lý âm thanh trong trò chơi
AudioManager& AudioManager::getInstance() {
    static AudioManager instance;
    return instance;
}

// Khởi tạo Audio Manager
AudioManager::AudioManager() {
    // Khởi tạo SDL Audio subsystem
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        std::cerr << "Error: Don't initialize SDL Audio! " << SDL_GetError() << std::endl;
        return;
    }

    // Khởi tạo SDL_mixer với định dạng âm thanh và kích thước buffer
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Error: Don't open audio! " << Mix_GetError() << std::endl;
    }
}

// Giải phóng tài nguyên và đóng SDL Audio subsystem
AudioManager::~AudioManager() {
    cleanup();
    Mix_CloseAudio();
    SDL_Quit();
}

// Hàm tải nhạc MP3
bool AudioManager::loadMusic(const std::string& name, const std::string& filePath) {
    // tải nhạc MP3
    Mix_Music* music = Mix_LoadMUS(filePath.c_str());
    if (!music) {
        std::cerr << "Error: Don't load MP3 music: " << filePath << " - " << Mix_GetError() << std::endl;
        return false;
    }

    // Lưu trữ nhạc đã tải
    musicTracks[name] = music;
    std::cout << "Music downloaded: " << name << std::endl;
    return true;
}

// Hàm tải hiệu ứng âm thanh
bool AudioManager::loadSound(const std::string& name, const std::string& filePath) {
    // tải hiệu ứng âm thanh
    Mix_Chunk* sound = Mix_LoadWAV(filePath.c_str());
    if (!sound) {
        std::cerr << "Error: Don't load sound effect: " << filePath << " - " << Mix_GetError() << std::endl;
        return false;
    }

    // Lưu trữ hiệu ứng âm thanh đã tải
    soundEffects[name] = sound;
    std::cout << "Sound effect downloaded: " << name << std::endl;
    return true;
}

// Hàm phát nhạc nền
void AudioManager::playMusic(const std::string& name, int loops) {
    // Kiểm tra nếu nhạc đã được tải và phát nhạc nền
    if (musicTracks.find(name) != musicTracks.end()) {
        Mix_PlayMusic(musicTracks[name], loops);
        std::cout << "Play music: " << name << std::endl;
    }
}

// Hàm phát hiệu ứng âm thanh
void AudioManager::playSound(const std::string& name) {
    // Kiểm tra nếu hiệu ứng âm thanh đã được tải và phát hiệu ứng âm thanh
    if (soundEffects.find(name) != soundEffects.end()) {
        Mix_PlayChannel(-1, soundEffects[name], 0);
        std::cout << "Play sound effects: " << name << std::endl;
    }
}

// Hàm dừng nhạc nền
void AudioManager::stopMusic() {
    Mix_HaltMusic();
    std::cout << "Stop background music" << std::endl;
}

// Hàm điều chỉnh âm lượng nhạc nền
void AudioManager::setMusicVolume(int volume) {
    Mix_VolumeMusic(volume);
}

// Hàm điều chỉnh âm lượng hiệu ứng âm thanh
void AudioManager::setSoundVolume(const std::string& name, int volume) {
    // Kiểm tra nếu hiệu ứng âm thanh đã được tải và điều chỉnh âm lượng
    if (soundEffects.find(name) != soundEffects.end()) {
        Mix_VolumeChunk(soundEffects[name], volume);
    }
}

// Hàm giải phóng tài nguyên
void AudioManager::cleanup() {
    // Giải phóng tất cả nhạc và hiệu ứng âm thanh đã tải
    for (auto& music : musicTracks) {
        Mix_FreeMusic(music.second);
    }

    // Giải phóng tất cả hiệu ứng âm thanh đã tải
    for (auto& sound : soundEffects) {
        Mix_FreeChunk(sound.second);
    }

    // Xóa các bản ghi trong maps
    musicTracks.clear();
    soundEffects.clear();
}
