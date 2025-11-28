#pragma once
#include <SDL.h>

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool Initialize(const char* title, int width, int height);
    void Clear();
    void Present();
    void Shutdown();

    void SetDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255);
    void DrawRect(int x, int y, int w, int h);
    void FillRect(int x, int y, int w, int h);

    SDL_Renderer* GetSDLRenderer() const { return m_sdlRenderer; }

private:
    SDL_Window* m_window;
    SDL_Renderer* m_sdlRenderer;
};