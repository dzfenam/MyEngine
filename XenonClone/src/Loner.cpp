#include "Loner.h"
#include <cmath>

    Loner::Loner(Engine::Level& level, float x, float y, float dirX, Engine::Actor* target)
        : Enemy(level, MakeLonerDesc(), x, y, (dirX >= 0.0f) ? 1.0f : -1.0f, 0.0f), target(target) {

        moveDir = (dirX >= 0.0f) ? 1.0f : -1.0f;
        sprite.SetFlipX(moveDir > 0.0f);
    }

    void Loner::OnUpdate(float deltaTime) {
        auto borderHits = body.GetSensorOverlaps(Engine::Layer::Border);
        if (!borderHits.empty() && borderHits.front()) {
            canShoot = false;
        }

        fireTimer -= deltaTime;
        if (fireTimer <= 0.0f && canShoot) {
            Shoot();
            fireTimer = FireInterval;
        }
    }

    void Loner::Shoot() {
        if (!target) return;

        ProjectileDesc bulletDesc = MakeLonerProjectileDesc();
        bulletDesc.damage = projectileDamage;

        float dx = target->GetX() - GetX();
        float dy = target->GetY() - GetY();

        level.Spawn<Projectile>(bulletDesc, GetX(), GetY(), dx, dy);
    }
