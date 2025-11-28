#pragma once

class Renderer;

class Game {
public:
    Game();
    ~Game();

    bool Initialize();
    void Run();
    void Shutdown();

private:
    void HandleEvents();
    void Update();
    void Render();

    bool m_running;
    Renderer* m_renderer;
};