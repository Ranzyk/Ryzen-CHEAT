#pragma once
#include "cheat.h"

class Aimbot {
public:
    static void Run(Player& local, std::vector<Player>& players, ViewMatrix& viewMatrix, 
                    float fov, float smooth, float smoothValue, int bone);
};