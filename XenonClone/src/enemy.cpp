#include "Enemy.h"
#include <cmath>

namespace {
    Engine::BodyDesc MakeEnemyBody(const EnemyDesc& desc, float x, float y) {
        Engine::BodyDesc body;
        body.x = x;
        body.y = y;
        body.width = desc.size;
        body.height = desc.size;
        body.type = Engine::BodyType::Dynamic;
        body.fixedRotation = true;
        body.layer = GameLayer::Enemy;
        body.collidesWith = GameLayer::Projectile;
        return body;
    }
}

Enemy::Enemy(Engine::Level& level, const EnemyDesc& desc, float x, float y, float dirX, float dirY)
    : Actor(level, MakeEnemyBody(desc, x, y), desc.spritePath, desc.columns, desc.rows, { 255, 0, 255 }),
    size(desc.size),
    hp(desc.hp),
    contactDamage(desc.contactDamage),
    explosion("assets/images/explode16.bmp", 5, 2, { 255, 0, 255 }) {

    body.AddSensor(size, size, GameLayer::Enemy, desc.sensorDetects);

    float length = std::sqrt(dirX * dirX + dirY * dirY);
    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
    }

    body.SetVelocity(dirX * desc.speed, dirY * desc.speed);
    sprite.PlayAnimation(0, desc.lastFrame, true, 0.1f);
}

void Enemy::Update(float deltaTime) {
    if (state == State::Moving) {
        Actor::Update(deltaTime);

        if (enteredScreen) {
            if (IsOffScreen()) {
                Destroy();
                return;
            }
        }
        else if (!IsOffScreen()) {
            enteredScreen = true;
        }

        if (damageTimer > 0.0f) damageTimer -= deltaTime;

        if (damageTimer <= 0.0f) {
            auto hits = body.GetSensorOverlaps(GameLayer::Player);
            if (!hits.empty() && hits.front()) {
                Engine::Actor* actor = static_cast<Engine::Actor*>(hits.front());
                if (IDamageable* target = dynamic_cast<IDamageable*>(actor)) {
                    target->TakeDamage(contactDamage);
                    damageTimer = DamageInterval;
                }
            }
        }

        if (hitFlashTimer > 0.0f) hitFlashTimer -= deltaTime;
        sprite.SetTint(Engine::Color(255, 255, 255), hitFlashTimer > 0.0f ? 0.6f : 0.0f);

        OnUpdate(deltaTime);   
    }
    else {
        explosion.Update(deltaTime);
        if (!explosion.IsPlaying()) {
            Destroy();
        }
    }
}

void Enemy::Render(Engine::Renderer& renderer) {
    if (state == State::Moving) {
        Actor::Render(renderer);
		//body.DebugDraw(renderer, Engine::Color(255, 0, 0));
    }
    else {
        explosion.Render(renderer, GetX(), GetY(), size, size);
    }
}

void Enemy::TakeDamage(int damage) {
    if (state != State::Moving) return;

    hp -= damage;
    hitFlashTimer = HitFlashDuration;
    if (hp <= 0) Die();
}

void Enemy::Die() {
    if (state != State::Moving) return;

    body.SetVelocity(0.0f, 0.0f);
    body.SetActive(false);
    explosion.PlayAnimation(0, 9, false, 0.05f);
    state = State::Exploding;
}

bool Enemy::IsOffScreen() const {
    const float margin = size / 2.0f;
    return GetX() < -margin || GetX() > level.GetWidth() + margin ||
        GetY() < -margin || GetY() > level.GetHeight() + margin;
}