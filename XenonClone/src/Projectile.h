#pragma once
#include <engine.h>
#include <cstdint>
#include <string>
#include "../assets/GameLayers.h"


struct ProjectileDesc {
    std::string spritePath;
    int spriteColumns = 1;
    int spriteRows = 1;
    int animStartFrame = 0;
    int animEndFrame = 0;
    bool animLoop = true;
    float animFrameDuration = 0.1f;

    std::string explosionPath;
    int explosionColumns = 1;
    int explosionRows = 1;
    float explosionFrameDuration = 0.05f;
    float explosionWidth = 16.0f;
    float explosionHeight = 16.0f;

    float width = 8.0f;
    float height = 16.0f;
    float speed = 400.0f;
    float density = 0.1f;
    bool isBullet = true;

    int damage = 20;

    uint64_t layer = GameLayer::Projectile;
    uint64_t collidesWith = Engine::Layer::Border | GameLayer::Enemy;
    Engine::Color colorKey = { 255, 0, 255 };
};

class Projectile : public Engine::Actor {
public:
    Projectile(Engine::Level& level, const ProjectileDesc& desc, float x, float y, float dirX, float dirY);

    void Update(float deltaTime) override;
    void Render(Engine::Renderer& renderer) override;

    void Die();

private:
    enum class State { Flying, Exploding };
    State state = State::Flying;

    ProjectileDesc desc;
    Engine::SpriteSheet explosion;
    float angle = 0.0f;
};