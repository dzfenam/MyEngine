#include "spriteSheet.h"
#include "resourceManager.h"

namespace Engine {

    SpriteSheet::SpriteSheet(const std::string& texturePath, int columns, int rows, Color transparentColor) {
        this->texture = ResourceManager::LoadTexture(texturePath);
        this->columns = (columns > 0) ? columns : 1;
        this->rows = (rows > 0) ? rows : 1;
        this->transparentColor = transparentColor;
    }

    void SpriteSheet::PlayAnimation(int start, int end, bool shouldLoop, float duration) {
        this->startFrame = start;
        this->endFrame = end;
        this->loop = shouldLoop;
        this->frameDuration = duration;

        this->step = (end >= start) ? 1 : -1;
        this->currentFrame = start;
        this->timer = 0.0f;
        this->playing = true;
    }

    void SpriteSheet::Update(float deltaTime) {
        if (!playing || frameDuration <= 0.0f) return;

        timer += deltaTime;

        while (timer >= frameDuration) {
            timer -= frameDuration;

            if (currentFrame == endFrame) {
                if (loop) {
                    currentFrame = startFrame;
                }
                else {
                    playing = false;
                    return;
                }
            }
            else {
                currentFrame += step;
            }
        }
    }

    void SpriteSheet::Render(Renderer& renderer, float x, float y, float width, float height, float rotation) {
        if (texture == nullptr || texture->GetID() == 0 || texture->width <= 0 || texture->height <= 0) return;

        if (width <= 0.0f) width = static_cast<float>(texture->width) / columns;
        if (height <= 0.0f) height = static_cast<float>(texture->height) / rows;

        if (flipX) width = -width;
        if (flipY) height = -height;

        int column = currentFrame % columns;
        int row = currentFrame / columns;

        float scaleX = 1.0f / columns;
        float scaleY = 1.0f / rows;

        renderer.DrawTexture(texture, x, y, width, height, rotation, column * scaleX, row * scaleY, transparentColor, scaleX, scaleY, tintColor, tintAmount);
    }
}