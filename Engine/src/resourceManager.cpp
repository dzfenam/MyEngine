#include "resourceManager.h"

namespace Engine {

    std::unordered_map<std::string, std::unique_ptr<Texture>> ResourceManager::Textures;
    std::unordered_map<std::string, std::unique_ptr<Shader>> ResourceManager::Shaders;

    Texture* ResourceManager::LoadTexture(const std::string& path) {
        auto it = Textures.find(path);
        if (it != Textures.end()) return it->second.get();

        auto texture = std::make_unique<Texture>(path);
        Texture* raw = texture.get();
        Textures[path] = std::move(texture);
        return raw;
    }

    Shader* ResourceManager::LoadShader(const std::string& name, const std::string& vertexSource, const std::string& fragmentSource) {
        auto it = Shaders.find(name);
        if (it != Shaders.end()) return it->second.get();

        auto shader = std::make_unique<Shader>(vertexSource, fragmentSource);
        Shader* raw = shader.get();
        Shaders[name] = std::move(shader);
        return raw;
    }

    void ResourceManager::Clear() {
        Shaders.clear();  
        Textures.clear();
    }
}