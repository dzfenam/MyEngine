#include "actor.h"
#include "level.h"  

namespace Engine {

    Actor::Actor(Engine::Level& level,
        const Engine::BodyDesc& bodyDesc,
        const std::string& spritePath,
        int columns,
        int rows,
        Engine::Color transparentColor)
        : level(level),                                   
        sprite(spritePath, columns, rows, transparentColor),
        body(level.GetPhysics(), bodyDesc) {              

        body.SetUserData(this);
    }

    void Actor::Update(float deltaTime) {
        sprite.Update(deltaTime);
    }

    void Actor::Render(Engine::Renderer& renderer) {
        sprite.Render(renderer, body.GetX(), body.GetY());
    }
}