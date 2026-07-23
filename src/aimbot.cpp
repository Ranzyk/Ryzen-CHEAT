#include "aimbot.h"
#include "memory.h"
#include <cmath>

void Aimbot::Run(Player& local, std::vector<Player>& players, ViewMatrix& viewMatrix,
                 float fov, float smooth, float smoothValue, int bone) {
    if (players.empty() || !GetAsyncKeyState(VK_LBUTTON) & 0x8000) return;
    
    Player* target = nullptr;
    float closestDistance = fov;
    
    for (auto& player : players) {
        float screenCenterX = 1920 / 2;
        float screenCenterY = 1080 / 2;
        
        Vector3 targetPos = player.screenHead; // Head by default
        float deltaX = targetPos.x - screenCenterX;
        float deltaY = targetPos.y - screenCenterY;
        float distance = sqrtf(deltaX*deltaX + deltaY*deltaY);
        
        if (distance < closestDistance) {
            closestDistance = distance;
            target = &player;
        }
    }
    
    if (!target) return;
    
    Vector3 delta = target->headPosition - local.position;
    Vector3 angles;
    
    float hyp = sqrtf(delta.x*delta.x + delta.y*delta.y);
    angles.y = atan2f(delta.y, delta.x) * 180.0f / 3.14159265f;
    angles.x = -atan2f(delta.z, hyp) * 180.0f / 3.14159265f;
    angles.z = 0;
    
    // Read current angles
    Vector3 currentAngles;
    uintptr_t viewAnglesAddr = Memory::GetEngineBase() + 0xDEADBEEF; // Replace with actual offset
    
    // Apply smoothing
    Vector3 newAngles;
    newAngles.x = currentAngles.x + (angles.x - currentAngles.x) / smooth;
    newAngles.y = currentAngles.y + (angles.y - currentAngles.y) / smooth;
    newAngles.z = 0;
    
    Memory::Write(viewAnglesAddr, newAngles);
}