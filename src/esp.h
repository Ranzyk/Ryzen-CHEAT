#pragma once
#include "cheat.h"

class ESP {
public:
    static void Draw(Player& local, std::vector<Player>& players, ViewMatrix& viewMatrix, int width, int height);
};