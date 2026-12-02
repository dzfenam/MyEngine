#include "window.h"
#include "resourceManager.h"
#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <iostream>

namespace Engine {

    Window::Window(const std::string& title, int width, int height) {
        this->width = width;
        this->height = height;

        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
            std::cout << "Video Initialization Error: " << SDL_GetError() << std::endl;
            return;
        }

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

        window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL);
        if (window == nullptr) {
            std::cout << "Window Creation Error: " << SDL_GetError() << std::endl;
            return;
        }

        GLContext = SDL_GL_CreateContext(window);
        if (GLContext == nullptr) {
            std::cout << "OpenGL Context Error: " << SDL_GetError() << std::endl;
            return;
        }

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
            std::cout << "GLAD Initialization Error" << std::endl;
            return;
        }
    }

    Window::~Window() {
        ResourceManager::Clear();

        if (GLContext != nullptr) {
            SDL_GL_DestroyContext(static_cast<SDL_GLContext>(GLContext));
            GLContext = nullptr;
        }

        if (window != nullptr) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        gamepad.Close();
        SDL_Quit();
    }

    bool Window::PollEvents() {
        Uint64 currentTime = SDL_GetTicks();
        if (lastTime == 0) {
            lastTime = currentTime;
        }
        deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                IsRunning = false;
            }
        }

        InputManager::Update(gamepad.Get());

        return IsRunning;
    }

    void Window::EndRender() {
        SDL_GL_SwapWindow(window);
    }

    void Window::Delay(float seconds) {
        SDL_Delay(static_cast<Uint32>(seconds * 1000.0f));
    }
}