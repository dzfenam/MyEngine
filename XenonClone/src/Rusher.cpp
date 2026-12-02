#include "Rusher.h"

Rusher::Rusher(Engine::Level& level, float x, float y, float dirX, float dirY)
    : Enemy(level, MakeRusherDesc(), x, y, dirX, dirY) {
}