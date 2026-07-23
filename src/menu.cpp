#pragma once
#include "cheat.h"

class Menu {
public:
    static bool Initialize(HWND hwnd, IDirect3DDevice9* device);
    static void Shutdown();
    static void Render(Cheat* cheat);
    static void HandleInput();
    static bool IsOpen() { return isOpen; }
    static void Toggle() { isOpen = !isOpen; }
    
private:
    static bool isOpen;
};