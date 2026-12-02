#pragma once
#include <string>
#include "input.h"

struct SDL_Window;

namespace Engine {
    class Window {
    public:
        Window(const std::string& title, int width, int height);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool PollEvents();
        void EndRender();
        void Delay(float seconds);
        bool IsValid() const { return window != nullptr && GLContext != nullptr; }

        int width = 0;
        int height = 0;

        float GetDeltaTime() const { return deltaTime; }

    private:
        Gamepad gamepad;
        SDL_Window* window = nullptr;
        void* GLContext = nullptr;
        bool IsRunning = true;
        unsigned long long lastTime = 0;
        float deltaTime = 0;
    };

}