#pragma once
#include <string>
#include "types.h"
#include "texture.h"
#include "renderer.h"

namespace Engine {
	
    class SpriteSheet {
    public:
        SpriteSheet(const std::string& texturePath, int columns, int rows, Color transparentColor = Color());

        void PlayAnimation(int start, int end, bool shouldLoop = true, float duration = 0.1f);
        void Update(float deltaTime);
        void Render(Renderer& renderer, float x, float y, float width = 0.0f, float height = 0.0f, float rotation = 0.0f);

        void SetTint(Color color, float amount) { tintColor = color; tintAmount = amount; }

        void SetFlip(bool x, bool y) { flipX = x; flipY = y; }
        void SetFlipX(bool flip) { flipX = flip; }
        void SetFlipY(bool flip) { flipY = flip; }

        int GetFrame() const { return currentFrame; }
        bool IsPlaying() const { return playing; }

    private:
        Texture* texture = nullptr;
        int columns = 1;
        int rows = 1;
        Color transparentColor;

        int startFrame = 0;
        int endFrame = 0;
        int step = 1;
        bool loop = true;
        float frameDuration = 0.1f;

        float timer = 0.0f;
        int currentFrame = 0;
        bool playing = false;

        Color tintColor;
        float tintAmount = 0.0f;

        bool flipX = false;
        bool flipY = false;
    };
}