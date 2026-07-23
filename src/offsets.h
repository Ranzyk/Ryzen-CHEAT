#pragma once
#include <cstdint>

// ============ ОФФСЕТЫ (Заменить на актуальные) ============
// Получить актуальные здесь: https://github.com/frk1/hazedumper

namespace Offsets {
    // client.dll
    constexpr uintptr_t dwLocalPlayerPawn = 0x23A5238;
    constexpr uintptr_t dwEntityList = 0x254FE70;
    constexpr uintptr_t dwViewMatrix = 0x2570000;
    constexpr uintptr_t dwGlowManager = 0x23A1708;
    constexpr uintptr_t dwForceJump = 0x16B5A20;
    constexpr uintptr_t dwAttack = 0x2094F80;
    
    // Entity
    constexpr uintptr_t m_iHealth = 0x34C;
    constexpr uintptr_t m_iTeamNum = 0x3EB;
    constexpr uintptr_t m_vecOrigin = 0x1274;
    constexpr uintptr_t m_vecViewOffset = 0xC58;
    constexpr uintptr_t m_bIsAlive = 0x354;
    constexpr uintptr_t m_bDormant = 0x1A0;
    constexpr uintptr_t m_iGlowIndex = 0x3C0;
    constexpr uintptr_t m_iShotsFired = 0x231C  ;
    constexpr uintptr_t m_aimPunchAngle = 0x1774;
    constexpr uintptr_t m_iCrosshairId = 0x1458;
}