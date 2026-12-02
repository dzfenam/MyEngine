#pragma once
#include <memory>
#include <string>
#include "engine.h"

struct GameConfig {
    std::string title = "Game";
    int width = 640;
    int height = 480;
};

class Game {
public:
    virtual ~Game() = default;

    virtual GameConfig Config() const { return {}; }

    virtual void Setup(Engine::Window& window) { (void)window; }

    virtual void Update(float deltaTime) = 0;
    virtual void Render(Engine::Renderer& renderer) = 0;
};

std::unique_ptr<Game> CreateGame();
