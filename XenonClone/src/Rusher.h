#pragma once
#include "Enemy.h"

namespace {
    EnemyDesc MakeRusherDesc() {
        EnemyDesc desc;
        desc.spritePath = "assets/images/rusher.bmp";
        desc.columns = 4;
        desc.rows = 6;
        desc.lastFrame = 23;
        desc.hp = 60;
        desc.speed = 150.0f;
        return desc;
    }
}

class Rusher : public Enemy {
public:
    Rusher(Engine::Level& level, float x, float y, float dirX, float dirY);
};