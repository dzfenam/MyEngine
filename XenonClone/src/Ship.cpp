#include "Ship.h"
#include <cmath>
#include "../assets/GameLayers.h"


Ship::Ship(Engine::Level& level)
    : Actor(level,
        MakeShipBody(level.GetWidth() / 2.0f, level.GetHeight() - SpawnBottomMargin, ShipWidth, ShipHeight),
        "assets/images/Ship2.bmp", 7, 3, { 255, 0, 255 }),
    explosion("assets/images/explode32.bmp", 5, 2, { 255, 0, 255 }) {
    sprite.PlayAnimation(3, 3);
    spawnX = level.GetWidth() / 2.0f;
    spawnY = level.GetHeight() - SpawnBottomMargin;
}

void Ship::Update(float deltaTime) {
    if (state == State::Alive) {
        float directionX = 0.0f;
        float directionY = 0.0f;

        if (Engine::InputManager::IsDown("MoveLeft"))  directionX -= 1.0f;
        if (Engine::InputManager::IsDown("MoveRight")) directionX += 1.0f;
        if (Engine::InputManager::IsDown("MoveUp"))    directionY -= 1.0f;
        if (Engine::InputManager::IsDown("MoveDown"))  directionY += 1.0f;

        float length = std::sqrt(directionX * directionX + directionY * directionY);
        if (length > 0.0f) {
            directionX /= length;
            directionY /= length;
        }

        int newTarget = 3;
        if (directionX < 0.0f) newTarget = 0;
        if (directionX > 0.0f) newTarget = 6;

        if (newTarget != targetFrame) {
            targetFrame = newTarget;
            int offset = sprite.GetFrame() >= 7 ? 7 : 0;
            sprite.PlayAnimation(sprite.GetFrame(), targetFrame + offset, false, 0.05f);
        }

        if (InvincibleTimer > 0.0f){ 
            InvincibleTimer -= deltaTime; 
			isInvincible = true;
        }
		else if (isInvincible) isInvincible = false;

        

        bool wantTransparent = InvincibleTimer > 0.0f && (int)(InvincibleTimer * 10) % 2 == 1;
        bool isTransparent = sprite.GetFrame() >= 7;

        if (wantTransparent != isTransparent) {
            int shift = wantTransparent ? 7 : -7;
            sprite.PlayAnimation(sprite.GetFrame() + shift, targetFrame + (wantTransparent ? 7 : 0), false, 0.05f);
        }

        body.SetVelocity(directionX * speed, directionY * speed);

        if (hitFlashTimer > 0.0f) hitFlashTimer -= deltaTime;
        sprite.SetTint(Engine::Color(255, 255, 255), hitFlashTimer > 0.0f ? 0.6f : 0.0f);

        Actor::Update(deltaTime);

        if (fireTimer > 0.0f) {
            fireTimer -= deltaTime;
        }

        if (Engine::InputManager::IsDown("Fire") && fireTimer <= 0.0f) {
            ShootProjectile();
        }
    }
    else if (state == State::Exploding) {
        explosion.Update(deltaTime);
        if (!explosion.IsPlaying()) {
            state = State::Dead;
        }
    }
    else if (state == State::Dead) {
        respawnTimer -= deltaTime;
        if (respawnTimer <= 0.0f) {
            Respawn();
        }
    }

   
}

void Ship::ShootProjectile() {
    ProjectileDesc bulletDesc = MakePlayerProjectileDesc();
    bulletDesc.damage = Damage;
    level.Spawn<Projectile>(bulletDesc, GetX(), GetY() - ShipHeight / 2.0f, 0.0f, -1.0f);
    fireTimer = FireInterval;
}

void Ship::TakeDamage(int damage) {
    if (state != State::Alive) return;
	if (isInvincible) return;
	hp -= damage;
    hitFlashTimer = HitFlashDuration;
    if(hp <= 0) {
        Die();
	}
    //std::cout << "[DEBUG] Player levou " << damage << " de dano. HP atual: " << hp << std::endl;

}

void Ship::Die() {
    if (state != State::Alive) return;

    body.SetVelocity(0.0f, 0.0f);
    body.SetActive(false);                          
    explosion.PlayAnimation(0, 9, false, 0.05f);    
    state = State::Exploding;

	respawnTimer = RespawnDelay;
}

void Ship::Respawn() {
    hp = MaxHp;
    hitFlashTimer = 0.0f;
    fireTimer = 0.0f;

    targetFrame = 3;
    sprite.PlayAnimation(3, 3);

    body.SetPosition(spawnX, spawnY);
    body.SetVelocity(0.0f, 0.0f);
    body.SetActive(true);

    InvincibleTimer = 3.0f;             
    isInvincible = true;

    state = State::Alive;
}

void Ship::Render(Engine::Renderer& renderer) {
    if (state == State::Alive) {
        Actor::Render(renderer);
        //body.DebugDraw(renderer, Engine::Color(0, 100, 255)); 
    }
    else if (state == State::Exploding) {
        explosion.Render(renderer, GetX(), GetY(), explosionWidth, explosionHeight);
    }
}