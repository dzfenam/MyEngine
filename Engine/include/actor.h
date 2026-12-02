#pragma once
#include <string>
#include "types.h"
#include "physics.h"
#include "renderer.h"
#include "spriteSheet.h"

namespace Engine {

    class Level;

    class Actor {
    public:
        Actor(Engine::Level& level,                 
            const Engine::BodyDesc& bodyDesc,
            const std::string& spritePath,         
            int columns,
            int rows,
            Engine::Color transparentColor = Engine::Color());

        virtual ~Actor() = default;

        Actor(const Actor&) = delete;
        Actor& operator=(const Actor&) = delete;

        virtual void Update(float deltaTime);
        virtual void Render(Engine::Renderer& renderer);

        float GetX() const { return body.GetX(); }
        float GetY() const { return body.GetY(); }

        void Destroy() { destroyed = true; }           
        bool IsDestroyed() const { return destroyed; }    

    protected:
        Engine::Level& level;

        Engine::SpriteSheet sprite;
        Engine::Body body;

    private:
        bool destroyed = false;   
    
    };
}