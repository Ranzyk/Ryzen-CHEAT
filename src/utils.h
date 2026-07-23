#pragma once
#include <d3d9.h>
#include <d3dx9.h>

namespace Utils {
    void DrawBox(IDirect3DDevice9* device, float x, float y, float w, float h, int color);
    void DrawHealthBar(IDirect3DDevice9* device, float x, float y, float w, float h, int health);
    void DrawLine(IDirect3DDevice9* device, float x1, float y1, float x2, float y2, int color);
    void DrawText(IDirect3DDevice9* device, float x, float y, const char* text, int color);
    int GetHealthColor(int health);
}