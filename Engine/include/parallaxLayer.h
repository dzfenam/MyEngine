#pragma once
#include <string>
#include "types.h"
#include "texture.h"
#include "renderer.h"
#include "window.h"

namespace Engine {

    class ParallaxLayer {
    public:
        ParallaxLayer(const std::string& texturePath, float speedX, float speedY);

        void Update(float deltaTime);
        void Render(Renderer& renderer, const Window& window, bool fitWidth = true, bool fitHeight = true, Color transparentColor = Color());
        void SetSpeed(float newSpeedX, float newSpeedY);

    private:
        Texture* texture = nullptr;
        float speedX = 0.0f;
        float speedY = 0.0f;
        float offsetX = 0.0f;
        float offsetY = 0.0f;
    };

}