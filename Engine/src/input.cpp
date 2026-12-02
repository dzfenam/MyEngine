#include "input.h"
#include <SDL3/SDL.h>
#include <iostream>

namespace Engine {

    //Input System
    std::unordered_map<std::string, std::vector<int>> InputManager::Bindings;
    std::vector<bool> InputManager::currentState;
    std::vector<bool> InputManager::previousState;

    static constexpr int PAD_BASE = 1024;
    static constexpr int PAD_AXIS_BASE = PAD_BASE + 128;

    //Gamepad
    static bool KeyIsActive(const std::vector<bool>& state, int code) {
        return code >= 0 && code < static_cast<int>(state.size()) && state[code];
    }

    Gamepad::~Gamepad() {
        Close();
    }

    void Gamepad::Close() {
        if (pad) {
            SDL_CloseGamepad(pad);
            pad = nullptr;
        }
    }

    SDL_Gamepad* Gamepad::Get() {
        if (pad && !SDL_GamepadConnected(pad)) {
            Close();
        }
        if (!pad) {
            int count = 0;
            SDL_JoystickID* ids = SDL_GetGamepads(&count);
            if (ids && count > 0) {
                pad = SDL_OpenGamepad(ids[0]);
            }
            if (ids) {
                SDL_free(ids);
            }
        }
        return pad;
    }

    void InputManager::Bind(const std::string& action, const std::string& key) {
        if (key.rfind("pad::", 0) == 0) {
            std::string name = key.substr(5);

            if (name.size() > 1 && (name.back() == '+' || name.back() == '-')) {
                int dir = (name.back() == '+') ? 1 : -1;
                std::string axisName = name.substr(0, name.size() - 1);
                SDL_GamepadAxis axis = SDL_GetGamepadAxisFromString(axisName.c_str());
                if (axis != SDL_GAMEPAD_AXIS_INVALID) {
                    int code = PAD_AXIS_BASE + static_cast<int>(axis) * 2 + (dir > 0 ? 1 : 0);
                    Bindings[action].push_back(code);
                    return;
                }
            }

            SDL_GamepadButton btn = SDL_GetGamepadButtonFromString(name.c_str());
            if (btn != SDL_GAMEPAD_BUTTON_INVALID) {
                Bindings[action].push_back(PAD_BASE + static_cast<int>(btn));
                return;
            }

            std::cout << "Input Error: unknown gamepad input '" << key << "'\n";
            return;
        }

        SDL_Scancode scancode = SDL_GetScancodeFromName(key.c_str());
        if (scancode == SDL_SCANCODE_UNKNOWN) {
            std::cout << "Input Error: unknown key '" << key << "'\n";
            return;
        }

        Bindings[action].push_back(static_cast<int>(scancode));
    }

    void InputManager::Update(SDL_Gamepad* pad) {
        int numKeys = 0;
        const bool* keys = SDL_GetKeyboardState(&numKeys);

        previousState = currentState;
        currentState.assign(PAD_AXIS_BASE + SDL_GAMEPAD_AXIS_COUNT * 2 + 4, false);

        for (int i = 0; i < numKeys && i < PAD_BASE; ++i) {
            currentState[i] = keys[i];
        }

        if (pad) {
            SDL_UpdateGamepads();

            for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b) {
                currentState[PAD_BASE + b] = SDL_GetGamepadButton(pad, static_cast<SDL_GamepadButton>(b));
            }

            constexpr Sint16 deadzone = 11000;
            for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a) {
                Sint16 val = SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(a));
                currentState[PAD_AXIS_BASE + a * 2 + 0] = (val <= -deadzone);
                currentState[PAD_AXIS_BASE + a * 2 + 1] = (val >= deadzone);
            }
        }
    }

    bool InputManager::IsDown(const std::string& action) {
        auto it = Bindings.find(action);
        if (it == Bindings.end()) return false;

        for (int code : it->second) {
            if (KeyIsActive(currentState, code)) return true;
        }
        return false;
    }

    bool InputManager::IsPressed(const std::string& action) {
        auto it = Bindings.find(action);
        if (it == Bindings.end()) return false;

        for (int code : it->second) {
            if (KeyIsActive(currentState, code) && !KeyIsActive(previousState, code)) return true;
        }
        return false;
    }

    bool InputManager::IsReleased(const std::string& action) {
        auto it = Bindings.find(action);
        if (it == Bindings.end()) return false;

        for (int code : it->second) {
            if (!KeyIsActive(currentState, code) && KeyIsActive(previousState, code)) return true;
        }
        return false;
    }
}