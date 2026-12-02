#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include "texture.h"
#include "shaders.h"

namespace Engine {

    class ResourceManager {
    public:
        static Texture* LoadTexture(const std::string& path);
        static Shader* LoadShader(const std::string& name, const std::string& vertexSource, const std::string& fragmentSource);

        static void Clear();

    private:
        static std::unordered_map<std::string, std::unique_ptr<Texture>> Textures;
        static std::unordered_map<std::string, std::unique_ptr<Shader>> Shaders;
    };
}