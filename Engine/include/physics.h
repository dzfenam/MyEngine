#pragma once
#include <cstdint>
#include <vector>
#include "types.h"

namespace Engine {

    class Renderer;

    struct BodyDesc {
        float x = 0.0f;
        float y = 0.0f;
        float width = 32.0f;
        float height = 32.0f;
        BodyType type = BodyType::Dynamic;
        bool fixedRotation = false;
        float density = 1.0f;
        bool isBullet = false;
        uint64_t layer = Layer::Default;
        uint64_t collidesWith = Layer::None;
        void* userData = nullptr;

    };

    struct ShapeDesc {
        float width = 32.0f;
        float height = 32.0f;
        float offsetX = 0.0f;
        float offsetY = 0.0f;
        float density = 1.0f;
        bool isSensor = false;
        uint64_t layer = Layer::Default;
        uint64_t collidesWith = Layer::None;
    };

    class PhysicsWorld {
    public:
        PhysicsWorld(float gravityX, float gravityY);
        ~PhysicsWorld();

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;

        void Update(float deltaTime);

        void CreateBorder(float width, float height);

        unsigned int GetHandle() const { return handle; }

    private:
        unsigned int handle = 0;
        float accumulator = 0.0f;

        static constexpr float TimeStep = 1.0f / 60.0f;
        static constexpr float MaxFrameTime = 0.25f;
        static constexpr int SubStepCount = 4;
    };

    class Body {
    public:
        Body(PhysicsWorld& world, const BodyDesc& desc);
        ~Body();

        Body(const Body&) = delete;
        Body& operator=(const Body&) = delete;

        void SetVelocity(float vx, float vy);
        void SetPosition(float x, float y);

        float GetX() const;
        float GetY() const;
        float GetRotation() const;

        void AddShape(const ShapeDesc& desc);
        void AddSensor(float width, float height, uint64_t layer, uint64_t detects, float offsetX = 0.0f, float offsetY = 0.0f);

        void SetActive(bool active);
        void SetCollidesWith(uint64_t mask);

        std::vector<void*> GetContacts(uint64_t layerMask) const;
        bool IsTouching(uint64_t layerMask) const;

        std::vector<void*> GetSensorOverlaps(uint64_t layerMask) const;
        bool IsSensing(uint64_t layerMask) const;

        void SetUserData(void* userData);

        void DebugDraw(Renderer& renderer, Color color = Color(0, 255, 0)) const;

    private:
        unsigned long long handle = 0;
    };
}