#include "level.h"

namespace Engine {

    Level::Level(int width, int height)
        : physics(0.0f, 0.0f), width(width), height(height) { 
    }

    void Level::Update(float deltaTime) {
        OnUpdate(deltaTime);

        for (auto& actor : actors) {
            actor->Update(deltaTime);
        }

        physics.Update(deltaTime);

        std::erase_if(actors, [](const std::unique_ptr<Actor>& a) { return a->IsDestroyed(); });

        for (auto& actor : pending) {
            actors.push_back(std::move(actor));
        }
        pending.clear();
    }

    void Level::Render(Renderer& renderer) {
        for (auto& actor : actors) {
            actor->Render(renderer);
        }
    }

    void Level::CreateBorder(float borderWidth, float borderHeight) {
        physics.CreateBorder(borderWidth, borderHeight);
    }

}