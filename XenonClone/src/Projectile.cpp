#include "Projectile.h"
#include <cmath>
#include "Actor.h"
#include "../assets/interfaces/IDamageable.h"

namespace {
    Engine::BodyDesc MakeProjectileBody(const ProjectileDesc& desc, float x, float y) {
        Engine::BodyDesc bodyDesc;
        bodyDesc.x = x;
        bodyDesc.y = y;
        bodyDesc.width = desc.width;
        bodyDesc.height = desc.height;
        bodyDesc.type = Engine::BodyType::Dynamic;
        bodyDesc.fixedRotation = true;
        bodyDesc.isBullet = desc.isBullet;
        bodyDesc.density = desc.density;
        bodyDesc.layer = desc.layer;
        bodyDesc.collidesWith = desc.collidesWith;
        return bodyDesc;
    }
}


Projectile::Projectile(Engine::Level& level, const ProjectileDesc& desc, float x, float y, float dirX, float dirY)
    : Actor(level, MakeProjectileBody(desc, x, y), desc.spritePath, desc.spriteColumns, desc.spriteRows, desc.colorKey),
    desc(desc),
    explosion(desc.explosionPath, desc.explosionColumns, desc.explosionRows, desc.colorKey) {

    float length = std::sqrt(dirX * dirX + dirY * dirY);
    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
    }

    angle = std::atan2(dirX, -dirY) * 180.0f / 3.14159265f;

    sprite.PlayAnimation(desc.animStartFrame, desc.animEndFrame, desc.animLoop, desc.animFrameDuration);
    body.SetVelocity(dirX * desc.speed, dirY * desc.speed);
}

void Projectile::Update(float deltaTime) {
    if (state == State::Flying) {
        sprite.Update(deltaTime);

        if (body.IsTouching(Engine::Layer::Border)) {
            body.SetActive(false);
            Destroy();
        }
        else {
            auto hits = body.GetContacts(desc.collidesWith & ~Engine::Layer::Border);
            if (!hits.empty()) {
                Engine::Actor* actor = static_cast<Engine::Actor*>(hits.front());
                IDamageable* target = dynamic_cast<IDamageable*>(actor);
                if (target) target->TakeDamage(desc.damage);

                Die();
            }
        }
    }
    else {
        explosion.Update(deltaTime);
        if (!explosion.IsPlaying()) {
            Destroy();
        }
    }
}

void Projectile::Die() {
    if (state == State::Flying) {
        body.SetVelocity(0.0f, 0.0f);
        body.SetActive(false);
        explosion.PlayAnimation(0, desc.explosionColumns * desc.explosionRows - 1, false, desc.explosionFrameDuration);
        state = State::Exploding;
    }
}

void Projectile::Render(Engine::Renderer& renderer) {
    if (state == State::Flying) {
        sprite.Render(renderer, body.GetX(), body.GetY(), 0.0f, 0.0f, angle);
    }
    else {
        explosion.Render(renderer, body.GetX(), body.GetY(), desc.explosionWidth, desc.explosionHeight);
    }
}