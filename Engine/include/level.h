#pragma once
#include <memory>
#include <vector>
#include "physics.h"
#include "actor.h"
#include "renderer.h"

namespace Engine {

    class Level {
    public:
        Level(int width, int height);
        virtual ~Level() = default;

        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        void Update(float deltaTime);
        void Render(Renderer& renderer);

        template<typename T, typename... Args>
        T& Spawn(Args&&... args) {
            auto actor = std::make_unique<T>(*this, std::forward<Args>(args)...);
            T& ref = *actor;
            pending.push_back(std::move(actor));
            return ref;
        }

        PhysicsWorld& GetPhysics() { return physics; }
        int GetWidth() const { return width; }
        int GetHeight() const { return height; }

    protected:
        virtual void OnUpdate(float deltaTime) { (void)deltaTime; }

        void CreateBorder(float borderWidth, float borderHeight);

    private:
        PhysicsWorld physics;
        int width;
        int height;

        std::vector<std::unique_ptr<Actor>> actors;
        std::vector<std::unique_ptr<Actor>> pending;   
    };
}