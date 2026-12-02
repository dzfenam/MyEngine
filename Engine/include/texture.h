#pragma once
#include <string>

namespace Engine {

    class Texture {
    public:
        Texture(const std::string& path);
        ~Texture();

        // Forbids copying existing Textures
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        unsigned int GetID() const { return ID; }

        int width = 0;
        int height = 0;

    private:
        unsigned int ID = 0;
    };

}