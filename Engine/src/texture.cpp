#include "texture.h"
#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <iostream>

namespace Engine {

    //Textures
    Texture::Texture(const std::string& path) {
        SDL_Surface* surface = SDL_LoadBMP(path.c_str());
        if (!surface) {
            std::cout << "BMP Loading Error: " << SDL_GetError() << '\n';
            return;
        }

        SDL_Surface* formatted = SDL_ConvertSurface(surface, SDL_PIXELFORMAT_RGBA32);
        SDL_DestroySurface(surface);

        if (!formatted) {
            std::cout << "Surface Conversion Error: " << SDL_GetError() << '\n';
            return;
        }

        glGenTextures(1, &ID);
        glBindTexture(GL_TEXTURE_2D, ID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, formatted->w, formatted->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, formatted->pixels);

        this->width = formatted->w;
        this->height = formatted->h;

        SDL_DestroySurface(formatted);
    }

    Texture::~Texture() {
        if (ID != 0) {
            glDeleteTextures(1, &ID);
        }
    }

}