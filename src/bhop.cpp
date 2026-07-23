#include "bhop.h"
#include "memory.h"
#include <windows.h>

void Bhop::Run(Player& local) {
    if (!(GetAsyncKeyState(VK_SPACE) & 0x8000)) return;
    
    bool isOnGround;
    if (!Memory::Read(local.address + 0xDEADBEEF, isOnGround)) return; // Replace with actual offset
    
    if (isOnGround) {
        uintptr_t forceJump = Memory::GetClientBase() + Offsets::dwForceJump;
        Memory::Write(forceJump, 6); // IN_JUMP
    }
}