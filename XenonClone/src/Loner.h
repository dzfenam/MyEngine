#pragma once
#include "enemy.h"
#include "Projectile.h"

namespace {
    EnemyDesc MakeLonerDesc() {
        EnemyDesc desc;
        desc.spritePath = "assets/images/LonerA.bmp";
        desc.columns = 4;
        desc.rows = 4;
        desc.lastFrame = 15;
        desc.hp = 100;
        desc.speed = 80.0f;
        desc.sensorDetects = GameLayer::Player | Engine::Layer::Border;
        return desc;
    }

    ProjectileDesc MakeLonerProjectileDesc() {
        ProjectileDesc desc;
        desc.spritePath = "assets/images/EnWeap6.bmp";
        desc.spriteColumns = 8;
        desc.spriteRows = 1;
        desc.animStartFrame = 0;
        desc.animEndFrame = 7;

        desc.explosionPath = "assets/images/explode64.bmp";
        desc.explosionColumns = 5;
        desc.explosionRows = 2;
        desc.explosionFrameDuration = 0.05f;
        desc.explosionWidth = 16.0f;
        desc.explosionHeight = 16.0f;

        desc.width = 8.0f;
        desc.height = 16.0f;
        desc.speed = 200.0f;
        desc.layer = GameLayer::Projectile;
        desc.collidesWith = GameLayer::Player | Engine::Layer::Border;
        return desc;
    }
}


class Loner : public Enemy {
public:
    Loner(Engine::Level& level, float x, float y, float dirX, Engine::Actor* target);

protected:
    void OnUpdate(float deltaTime) override;

private:
    void Shoot();
    Engine::Actor* target;

    float moveDir = 1.0f;
    float fireTimer = 2.0f;
    static constexpr float FireInterval = 2.0f;
    int projectileDamage = 30;
    bool canShoot = true;
};