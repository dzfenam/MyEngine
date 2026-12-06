#include "Level0.h"
#include <algorithm>

namespace {
    constexpr float PatternInterval = 7.0f;
    constexpr int PatternCount = 5;
}

Level0::Level0(int width, int height)
    : Engine::Level(width, height) {
    player = &Spawn<Ship>(); 
    CreateBorder(static_cast<float>(width),static_cast<float>(height));
}

void Level0::SpawnRusher(float x, float y) {
    float dirY = (y > GetHeight()) ? -1.0f : 1.0f;
    Spawn<Rusher>(x, y, 0.0f, dirY);
}

void Level0::SpawnLoner(float x, float y) {
    float direction = (x < 0.0f) ? 1.0f : -1.0f;
    Spawn<Loner>(x, y, direction,player);
}

void Level0::SpawnPattern(int pattern) {
    const float w = static_cast<float>(GetWidth());
    const float h = static_cast<float>(GetHeight());
    const float margin = std::min(w, h) * 0.06f;

    const float top = -margin;
    const float bottom = h + margin;

    switch (pattern) {
    case 0:
        SpawnRusher(w * 0.15f, top);
        SpawnRusher(w * 0.35f, top);
        SpawnRusher(w * 0.50f, top);
        SpawnRusher(w * 0.65f, top);
        SpawnRusher(w * 0.85f, top);
        break;

    case 1:
        SpawnLoner(-margin, h * 0.50f);
        SpawnRusher(w * 0.25f, bottom);
        SpawnRusher(w * 0.75f, bottom);
        break;

    case 2:
        SpawnRusher(w * 0.20f, top);
        SpawnRusher(w * 0.40f, bottom);
        SpawnRusher(w * 0.60f, top);
        SpawnRusher(w * 0.80f, bottom);
        break;

    case 3:
        SpawnLoner(-margin, h * 0.30f);
        SpawnLoner(w + margin, h * 0.70f);

        SpawnRusher(w * 0.45f, top);
        SpawnRusher(w * 0.55f, bottom);
        break;

    case 4:
        SpawnLoner(w + margin, h * 0.20f);

        SpawnRusher(w * 0.15f, bottom);
        SpawnRusher(w * 0.38f, bottom);
        SpawnRusher(w * 0.62f, bottom);
        SpawnRusher(w * 0.85f, bottom);
        break;
    }
    
}

void Level0::OnUpdate(float deltaTime) {
    patternTimer += deltaTime;

    if (patternTimer >= PatternInterval) {
        patternTimer = 0.0f;
        SpawnPattern(currentPattern);
        currentPattern = (currentPattern + 1) % PatternCount;
    }
}