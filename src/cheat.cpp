#include "cheat.h"
#include "esp.h"
#include "aimbot.h"
#include "bhop.h"
#include "menu.h"
#include <cmath>
#include <algorithm>

Cheat::Cheat() {
    if (!Memory::Initialize()) {
        MessageBoxA(nullptr, "Failed to open CS2 process!", "Ryzen Cheat", MB_OK | MB_ICONERROR);
        return;
    }
    
    gameWindow = FindWindowA(nullptr, "Counter-Strike 2");
    if (gameWindow) {
        RECT rect;
        GetWindowRect(gameWindow, &rect);
        screenWidth = rect.right - rect.left;
        screenHeight = rect.bottom - rect.top;
    }
    
    isInitialized = true;
}

Cheat::~Cheat() {
    // Cleanup
}

void Cheat::Update() {
    if (!isInitialized) return;
    
    UpdateViewMatrix();
    UpdateLocalPlayer();
    UpdatePlayers();
}

void Cheat::Run() {
    if (!isInitialized || !Memory::GetProcessHandle()) return;
    
    Update();
    
    if (bhopEnabled) {
        Bhop::Run(localPlayer);
    }
    
    if (aimbotEnabled) {
        Aimbot::Run(localPlayer, players, viewMatrix, aimFov, aimSmooth, aimSmoothValue, aimBone);
    }
    
    if (triggerbotEnabled) {
        // Triggerbot logic
    }
    
    if (espEnabled) {
        ESP::Draw(localPlayer, players, viewMatrix, screenWidth, screenHeight);
    }
    
    if (glowEnabled) {
        // Glow logic
    }
}

void Cheat::UpdateLocalPlayer() {
    uintptr_t localAddr;
    if (!Memory::Read(Offsets::dwLocalPlayer, localAddr)) return;
    localPlayer.address = localAddr;
    
    Memory::Read(localPlayer.address + Offsets::m_vecOrigin, localPlayer.position);
    Memory::Read(localPlayer.address + Offsets::m_iHealth, localPlayer.health);
    Memory::Read(localPlayer.address + Offsets::m_iTeamNum, localPlayer.team);
    Memory::Read(localPlayer.address + Offsets::m_bIsAlive, localPlayer.isAlive);
    
    Vector3 viewOffset;
    Memory::Read(localPlayer.address + Offsets::m_vecViewOffset, viewOffset);
    localPlayer.headPosition = localPlayer.position + viewOffset;
}

void Cheat::UpdatePlayers() {
    players.clear();
    
    uintptr_t entityList;
    if (!Memory::Read(Offsets::dwEntityList, entityList)) return;
    
    for (int i = 1; i < 64; i++) {
        uintptr_t entityAddr;
        if (!Memory::Read(entityList + i * 0x8, entityAddr)) continue;
        if (!entityAddr) continue;
        
        Player player;
        player.address = entityAddr;
        
        Memory::Read(entityAddr + Offsets::m_vecOrigin, player.position);
        Memory::Read(entityAddr + Offsets::m_iHealth, player.health);
        Memory::Read(entityAddr + Offsets::m_iTeamNum, player.team);
        Memory::Read(entityAddr + Offsets::m_bIsAlive, player.isAlive);
        Memory::Read(entityAddr + Offsets::m_bDormant, player.isDormant);
        
        if (!player.isAlive || player.isDormant || player.team == localPlayer.team) continue;
        
        Vector3 viewOffset;
        Memory::Read(entityAddr + Offsets::m_vecViewOffset, viewOffset);
        player.headPosition = player.position + viewOffset;
        
        player.distance = localPlayer.position.Distance(player.position);
        
        if (WorldToScreen(player.position, player.screenPos) &&
            WorldToScreen(player.headPosition, player.screenHead)) {
            players.push_back(player);
        }
    }
    
    std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
        return a.distance < b.distance;
    });
}

void Cheat::UpdateViewMatrix() {
    Memory::Read(Offsets::dwViewMatrix, viewMatrix);
}

bool Cheat::WorldToScreen(const Vector3& worldPos, Vector3& screenPos) {
    float w = viewMatrix.matrix[3][0] * worldPos.x +
              viewMatrix.matrix[3][1] * worldPos.y +
              viewMatrix.matrix[3][2] * worldPos.z +
              viewMatrix.matrix[3][3];
    
    if (w < 0.001f) return false;
    
    float invW = 1.0f / w;
    
    float x = viewMatrix.matrix[0][0] * worldPos.x +
              viewMatrix.matrix[0][1] * worldPos.y +
              viewMatrix.matrix[0][2] * worldPos.z +
              viewMatrix.matrix[0][3];
    float y = viewMatrix.matrix[1][0] * worldPos.x +
              viewMatrix.matrix[1][1] * worldPos.y +
              viewMatrix.matrix[1][2] * worldPos.z +
              viewMatrix.matrix[1][3];
    
    screenPos.x = (screenWidth / 2.0f) + (x * invW * screenWidth / 2.0f);
    screenPos.y = (screenHeight / 2.0f) - (y * invW * screenHeight / 2.0f);
    
    return true;
}