#pragma once
#include <engine.h>
#include "Projectile.h"
#include "../assets/interfaces/IDamageable.h"


namespace {
    Engine::BodyDesc MakeShipBody(float x, float y, float w, float h) {
        Engine::BodyDesc desc;
        desc.x = x;
        desc.y = y;
        desc.width = w;
        desc.height = h;
        desc.type = Engine::BodyType::Dynamic;
        desc.fixedRotation = true;
        desc.layer = GameLayer::Player;
        desc.collidesWith = Engine::Layer::Border | GameLayer::Enemy | GameLayer::Projectile;
        return desc;
    }


    ProjectileDesc MakePlayerProjectileDesc() {
        ProjectileDesc desc;
        desc.spritePath = "assets/images/missile.bmp";
        desc.spriteColumns = 2;
        desc.spriteRows = 3;
        desc.animStartFrame = 0;
        desc.animEndFrame = 1;

        desc.explosionPath = "assets/images/explode64.bmp";
        desc.explosionColumns = 5;
        desc.explosionRows = 2;
        desc.explosionFrameDuration = 0.05f;
        desc.explosionWidth = 16.0f;
        desc.explosionHeight = 16.0f;

        desc.width = 8.0f;
        desc.height = 16.0f;
        desc.speed = 400.0f;
        desc.layer = GameLayer::Projectile;
        desc.collidesWith = Engine::Layer::Border | GameLayer::Enemy;
        return desc;
    }
}

class Ship : public Engine::Actor, public IDamageable {
public:
    Ship(Engine::Level& level);
    ~Ship() override = default;

    void Update(float deltaTime) override;
    void Render(Engine::Renderer& renderer) override;

    void TakeDamage(int damage) override;
    void Die() override;

    void Respawn();

    bool IsDead() const { return state == State::Dead; }

private:
    enum class State { Alive, Exploding, Dead };
    State state = State::Alive;

    static constexpr float SpawnBottomMargin = 80.0f;
    static constexpr float ShipWidth = 32.0f;
    static constexpr float ShipHeight = 64.0f;
    static constexpr float FireInterval = 0.2f;
    static constexpr float RespawnDelay = 2.0f;

	void ShootProjectile();

    Engine::SpriteSheet explosion;
    float explosionWidth = 32.0f;
    float explosionHeight = 32.0f;

    float spawnX = 0.0f;
    float spawnY = 0.0f;
    float respawnTimer = 0.0f;

    float hitFlashTimer = 0.0f;
    static constexpr float HitFlashDuration = 0.1f;
   
    static constexpr int MaxHp = 100;
    int hp = MaxHp;
    int Damage = 20;
    float speed = 250.0f;
	bool isInvincible = true;
    float InvincibleTimer = 3.0f;
    int targetFrame = 3;
    float fireTimer = 0.0f;

};