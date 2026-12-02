#pragma once
#include <string>
#include <unordered_map>
#include <vector>

struct SDL_Gamepad;

namespace Engine {

    class Gamepad {
    public:
        Gamepad() = default;
        ~Gamepad();

        Gamepad(const Gamepad&) = delete;
        Gamepad& operator=(const Gamepad&) = delete;

        SDL_Gamepad* Get();
        void Close();

    private:
        SDL_Gamepad* pad = nullptr;
    };

    class InputManager {
    public:
        static void Bind(const std::string& action, const std::string& key);

        static bool IsDown(const std::string& action);
        static bool IsPressed(const std::string& action);
        static bool IsReleased(const std::string& action);

        static void Update(SDL_Gamepad* pad);
    private:
        static std::unordered_map<std::string, std::vector<int>> Bindings;

        static std::vector<bool> currentState;
        static std::vector<bool> previousState;
    };
}
