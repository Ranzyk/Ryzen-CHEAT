#include "utils.h"
#include <d3d9.h>
#include <d3dx9.h>

void Utils::DrawBox(IDirect3DDevice9* device, float x, float y, float w, float h, int color) {
    ID3DXLine* line;
    if (FAILED(D3DXCreateLine(device, &line))) return;
    
    D3DXVECTOR2 vertices[5];
    vertices[0] = D3DXVECTOR2(x, y);
    vertices[1] = D3DXVECTOR2(x + w, y);
    vertices[2] = D3DXVECTOR2(x + w, y + h);
    vertices[3] = D3DXVECTOR2(x, y + h);
    vertices[4] = D3DXVECTOR2(x, y);
    
    line->SetWidth(1.0f);
    line->Begin();
    line->Draw(vertices, 5, color);
    line->End();
    line->Release();
}

void Utils::DrawHealthBar(IDirect3DDevice9* device, float x, float y, float w, float h, int health) {
    float fill = (health / 100.0f) * h;
    int color = GetHealthColor(health);
    
    ID3DXLine* line;
    if (FAILED(D3DXCreateLine(device, &line))) return;
    
    D3DXVECTOR2 vertices[2];
    vertices[0] = D3DXVECTOR2(x, y + h - fill);
    vertices[1] = D3DXVECTOR2(x + w, y + h);
    
    line->SetWidth(w);
    line->Begin();
    line->Draw(vertices, 2, color);
    line->End();
    line->Release();
}

void Utils::DrawLine(IDirect3DDevice9* device, float x1, float y1, float x2, float y2, int color) {
    ID3DXLine* line;
    if (FAILED(D3DXCreateLine(device, &line))) return;
    
    D3DXVECTOR2 vertices[2] = {
        D3DXVECTOR2(x1, y1),
        D3DXVECTOR2(x2, y2)
    };
    
    line->SetWidth(1.0f);
    line->Begin();
    line->Draw(vertices, 2, color);
    line->End();
    line->Release();
}

void Utils::DrawText(IDirect3DDevice9* device, float x, float y, const char* text, int color) {
    ID3DXFont* font;
    if (FAILED(D3DXCreateFontA(device, 16, 0, FW_NORMAL, 0, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                               "Arial", &font))) return;
    
    RECT rect = { (int)x, (int)y, 0, 0 };
    font->DrawTextA(NULL, text, -1, &rect, DT_NOCLIP, color);
    font->Release();
}

int Utils::GetHealthColor(int health) {
    if (health > 75) return 0xFF00FF00;  // Green
    if (health > 40) return 0xFFFFFF00;  // Yellow
    return 0xFFFF0000;                   // Red
}