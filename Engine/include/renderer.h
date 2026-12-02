#pragma once
#include "types.h"
#include "texture.h"
#include "window.h"

namespace Engine {
    class Renderer {
    public:
        virtual ~Renderer() = default;

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        virtual void BeginRender() = 0;
        virtual void DrawTexture(Texture* texture, float x, float y, float width, float height, float rotation, float offsetX = 0.0f, float offsetY = 0.0f, Color transparentColor = Color(), float uvScaleX = 1.0f, float uvScaleY = 1.0f, Color tintColor = Color(), float tintAmount = 0.0f) = 0;
        virtual void DrawDebugPolygon(const Vec2* points, int count, Color color) = 0;
    protected:
        Renderer() = default;
    };

    class Renderer2D : public Renderer {
    public:
        Renderer2D(const Window& window);
        ~Renderer2D() override;

        void BeginRender() override;
        void DrawTexture(Texture* texture, float x, float y, float width, float height, float rotation, float offsetX, float offsetY, Color transparentColor, float uvScaleX, float uvScaleY, Color tintColor, float tintAmount) override;
        void DrawDebugPolygon(const Vec2* points, int count, Color color) override;
    private:
        unsigned int VAO = 0;
        unsigned int VBO = 0;
        unsigned int ShaderProgram = 0;
        int modelLocation = -1;
        int projectionLocation = -1;
        int uvOffsetLocation = -1;
        int uvScaleLocation = -1;
        int useColorKeyLocation = -1;
        int colorKeyLocation = -1;
        int tintLocation = -1;

        unsigned int debugVAO = 0;
        unsigned int debugVBO = 0;
        unsigned int debugProgram = 0;
        int debugColorLocation = -1;
    };
}