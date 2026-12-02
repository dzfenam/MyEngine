#pragma once
#include <engine.h>
#include <cstdint>
#include <string>
#include "../assets/GameLayers.h"
#include "../assets/interfaces/IDamageable.h"

struct EnemyDesc {
    std::string spritePath;
    int columns = 1;
    int rows = 1;
    int lastFrame = 0;                       
    float size = 32.0f;
    int hp = 60;
    int contactDamage = 10;
    float speed = 100.0f;
    uint64_t sensorDetects = GameLayer::Player;
};

class Enemy : public Engine::Actor, public IDamageable {
public:
    Enemy(Engine::Level& level, const EnemyDesc& desc, float x, float y, float dirX, float dirY);

    void Update(float deltaTime) override;
    void Render(Engine::Renderer& renderer) override;

    void TakeDamage(int damage) override;
    void Die() override;

protected:
    virtual void OnUpdate(float deltaTime) { (void)deltaTime; }

    float GetSize() const { return size; }

private:
    enum class State { Moving, Exploding };
    State state = State::Moving;

    bool IsOffScreen() const;

    float size;
    int hp;
    int contactDamage;

    bool enteredScreen = false;

    float damageTimer = 0.0f;
    static constexpr float DamageInterval = 0.15f;

    float hitFlashTimer = 0.0f;
    static constexpr float HitFlashDuration = 0.1f;

    Engine::SpriteSheet explosion;
};