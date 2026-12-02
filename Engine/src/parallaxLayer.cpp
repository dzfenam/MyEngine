#include "parallaxLayer.h"
#include "resourceManager.h"

namespace Engine {

    ParallaxLayer::ParallaxLayer(const std::string& texturePath, float speedX, float speedY) {
        this->texture = ResourceManager::LoadTexture(texturePath);
        this->speedX = speedX;
        this->speedY = speedY;
    }

    void ParallaxLayer::Update(float deltaTime) {
        offsetX -= speedX * deltaTime;
        offsetY -= speedY * deltaTime;
    }

    void ParallaxLayer::Render(Renderer& renderer, const Window& window, bool fitWidth, bool fitHeight, Color transparentColor) {
        if (texture == nullptr || texture->width == 0 || texture->height == 0) return;

        float drawWidth = fitWidth ? static_cast<float>(window.width) : static_cast<float>(texture->width);
        float drawHeight = fitHeight ? static_cast<float>(window.height) : static_cast<float>(texture->height);

        renderer.DrawTexture(
            texture,
            drawWidth / 2.0f,
            drawHeight / 2.0f,
            drawWidth,
            drawHeight,
            0.0f,
            offsetX,
            offsetY,
            transparentColor
        );
    }

    void ParallaxLayer::SetSpeed(float newSpeedX, float newSpeedY) {
        speedX = newSpeedX;
        speedY = newSpeedY;
    }


}