#pragma once
#include <engine.h>
#include "Ship.h"
#include "Rusher.h"
#include "Loner.h"

class Level0 : public Engine::Level {
public:
    Level0(int width, int height);

protected:
    void OnUpdate(float deltaTime) override;

private:
    void SpawnPattern(int pattern);
    void SpawnRusher(float x, float y);
    void SpawnLoner(float x, float y);

    Ship* player = nullptr;

    float patternTimer = 3.0f;
    int currentPattern = 0;
};