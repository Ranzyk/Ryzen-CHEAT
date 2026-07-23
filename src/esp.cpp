#include "esp.h"
#include "utils.h"
#include <d3d9.h>
#include <d3dx9.h>

extern IDirect3DDevice9* pDevice;

void ESP::Draw(Player& local, std::vector<Player>& players, ViewMatrix& viewMatrix, int width, int height) {
    if (!pDevice) return;
    
    for (auto& player : players) {
        float x1 = player.screenHead.x;
        float y1 = player.screenHead.y;
        float x2 = player.screenPos.x;
        float y2 = player.screenPos.y;
        
        float boxHeight = y2 - y1;
        float boxWidth = boxHeight * 0.35f;
        
        float healthPercent = player.health / 100.0f;
        int color = Utils::GetHealthColor(player.health);
        
        // Box
        Utils::DrawBox(pDevice, x1 - boxWidth/2, y1, boxWidth, boxHeight, color);
        
        // Health bar
        Utils::DrawHealthBar(pDevice, x1 - boxWidth/2 - 6, y1, 4, boxHeight, player.health);
        
        // Snapline
        Utils::DrawLine(pDevice, width/2, height, x2, y2, 0x60FFFFFF);
        
        // Distance
        char dist[32];
        sprintf_s(dist, "%.0fm", player.distance);
        Utils::DrawText(pDevice, x1, y1 - 20, dist, 0xFFFFFFFF);
        
        // Name
        char name[32];
        sprintf_s(name, "Player %d", &player - &players[0]);
        Utils::DrawText(pDevice, x1 - boxWidth/2, y1 - 40, name, 0xFFFFFF00);
    }
}