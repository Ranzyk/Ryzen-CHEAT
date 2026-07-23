#pragma once
#include <windows.h>
#include <vector>
#include "offsets.h"
#include "memory.h"

struct Vector3 {
    float x, y, z;
    Vector3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    
    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }
    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }
    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }
    float Distance(const Vector3& other) const;
    Vector3 Normalize() const;
    float Length() const;
};

struct ViewMatrix {
    float matrix[4][4];
};

struct Player {
    uintptr_t address;
    Vector3 position;
    Vector3 headPosition;
    int health;
    int team;
    bool isAlive;
    bool isDormant;
    float distance;
    Vector3 screenPos;
    Vector3 screenHead;
};

class Cheat {
public:
    Cheat();
    ~Cheat();
    
    void Update();
    void Run();
    
    // Настройки
    bool espEnabled = true;
    bool aimbotEnabled = true;
    bool bhopEnabled = true;
    bool glowEnabled = true;
    bool triggerbotEnabled = false;
    float aimFov = 30.0f;
    float aimSmooth = 5.0f;
    float aimSmoothValue = 0.5f;
    int aimBone = 0; // 0 = head, 1 = neck, 2 = body
    
    // Геттеры
    std::vector<Player>& GetPlayers() { return players; }
    Player& GetLocalPlayer() { return localPlayer; }
    ViewMatrix& GetViewMatrix() { return viewMatrix; }
    bool IsInitialized() { return isInitialized; }
    
private:
    void UpdateLocalPlayer();
    void UpdatePlayers();
    void UpdateViewMatrix();
    
    bool WorldToScreen(const Vector3& worldPos, Vector3& screenPos);
    
    Player localPlayer;
    std::vector<Player> players;
    ViewMatrix viewMatrix;
    bool isInitialized = false;
    HWND gameWindow = nullptr;
    int screenWidth = 1920;
    int screenHeight = 1080;
};