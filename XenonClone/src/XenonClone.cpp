#include "Game.h"
#include "Level0.h"
#include <memory>

class XenonClone : public Game {
public:
    GameConfig Config() const override {
        GameConfig config;
        config.title = "Xenon Clone";
        config.width = 640;
        config.height = 480;
        return config;
    }

    void Setup(Engine::Window& window) override {
        background = std::make_unique<Engine::ParallaxLayer>("assets/images/Background.bmp", 0.0f, 0.015f);
        AsteroidBK = std::make_unique<Engine::ParallaxLayer>("assets/images/AsteroidBackground.bmp", 0.0f, -0.02f);

        // Keyboard
        Engine::InputManager::Bind("MoveUp", "W");
        Engine::InputManager::Bind("MoveUp", "Up");

        Engine::InputManager::Bind("MoveLeft", "A");
        Engine::InputManager::Bind("MoveLeft", "Left");

        Engine::InputManager::Bind("MoveRight", "D");
        Engine::InputManager::Bind("MoveRight", "Right");

        Engine::InputManager::Bind("MoveDown", "S");
        Engine::InputManager::Bind("MoveDown", "Down");

        Engine::InputManager::Bind("Fire", "F");
        Engine::InputManager::Bind("Fire", "Space");

        // Gamepad
        Engine::InputManager::Bind("MoveUp", "pad::dpup");
        Engine::InputManager::Bind("MoveUp", "pad::lefty-");

        Engine::InputManager::Bind("MoveLeft", "pad::dpleft");
        Engine::InputManager::Bind("MoveLeft", "pad::leftx-");

        Engine::InputManager::Bind("MoveRight", "pad::dpright");
        Engine::InputManager::Bind("MoveRight", "pad::leftx+");

        Engine::InputManager::Bind("MoveDown", "pad::dpdown");
        Engine::InputManager::Bind("MoveDown", "pad::lefty+");

        Engine::InputManager::Bind("Fire", "pad::a");
        Engine::InputManager::Bind("Fire", "pad::righttrigger+");


        level = std::make_unique<Level0>(window.width, window.height);
        windowRef = &window;
    }

    void Update(float deltaTime) override {
        background->Update(deltaTime);
        AsteroidBK->Update(deltaTime);
        level->Update(deltaTime);
    }

    void Render(Engine::Renderer& renderer) override {
        background->Render(renderer, *windowRef);
        AsteroidBK->Render(renderer, *windowRef, true, false, { 255, 0, 255 });
        level->Render(renderer);
    }

private:
    const Engine::Window* windowRef = nullptr;
    std::unique_ptr<Engine::ParallaxLayer> background;
    std::unique_ptr<Engine::ParallaxLayer> AsteroidBK;
    std::unique_ptr<Level0> level;
};

std::unique_ptr<Game> CreateGame() {
    return std::make_unique<XenonClone>();
}