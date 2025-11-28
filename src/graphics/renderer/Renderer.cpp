#include "Renderer.h"
#include <iostream>

Renderer::Renderer() : m_window(nullptr), m_sdlRenderer(nullptr) {
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize(const char* title, int width, int height) {
    m_window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_SHOWN
    );

    if (!m_window) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        return false;
    }

    m_sdlRenderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!m_sdlRenderer) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
        return false;
    }

    return true;
}

void Renderer::Clear() {
    SDL_RenderClear(m_sdlRenderer);
}

void Renderer::Present() {
    SDL_RenderPresent(m_sdlRenderer);
}

void Renderer::SetDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    SDL_SetRenderDrawColor(m_sdlRenderer, r, g, b, a);
}

void Renderer::DrawRect(int x, int y, int w, int h) {
    SDL_Rect rect = { x, y, w, h };
    SDL_RenderDrawRect(m_sdlRenderer, &rect);
}

void Renderer::FillRect(int x, int y, int w, int h) {
    SDL_Rect rect = { x, y, w, h };
    SDL_RenderFillRect(m_sdlRenderer, &rect);
}

void Renderer::Shutdown() {
    if (m_sdlRenderer) {
        SDL_DestroyRenderer(m_sdlRenderer);
        m_sdlRenderer = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
}