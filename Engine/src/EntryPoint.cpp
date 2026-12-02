#include "engine.h"
#include "Game.h"

#include <memory>

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {

    GameConfig config = CreateGame()->Config();

    Engine::Window window(config.title, config.width, config.height);

    if (!window.IsValid()) {
        return -1;
    }

    Engine::Renderer2D renderer(window);

    std::unique_ptr<Game> game = CreateGame();
    game->Setup(window);

    while (window.PollEvents()) {
        game->Update(window.GetDeltaTime());

        renderer.BeginRender();
        game->Render(renderer);
        window.EndRender();
    }

    return 0;
}
