#include "Game.h"
#include "../graphics/renderer/Renderer.h"
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <SDL_net.h>
#include <iostream>
#include <random>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

Game::Game() : m_running(false), m_renderer(nullptr) {
}

Game::~Game() {
    Shutdown();
}

bool Game::Initialize() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) < 0) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return false;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0) {
        std::cerr << "SDL_image initialization failed: " << IMG_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    if (TTF_Init() == -1) {
        std::cerr << "SDL_ttf initialization failed: " << TTF_GetError() << std::endl;
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "SDL_mixer initialization failed: " << Mix_GetError() << std::endl;
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    if (SDLNet_Init() < 0) {
        std::cerr << "SDL_net initialization failed: " << SDLNet_GetError() << std::endl;
        Mix_CloseAudio();
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return false;
    }

    m_renderer = new Renderer();
    if (!m_renderer->Initialize("Forest Ranger - Missing Person Investigation", WINDOW_WIDTH, WINDOW_HEIGHT)) {
        delete m_renderer;
        m_renderer = nullptr;
        Shutdown();
        return false;
    }

    std::cout << "Forest Ranger - Missing Person Investigation Game" << std::endl;
    std::cout << "All SDL2 subsystems initialized successfully!" << std::endl;

    m_running = true;
    return true;
}

void Game::Run() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colorDist(0, 255);

    Uint32 lastTime = SDL_GetTicks();

    while (m_running) {
        HandleEvents();

        Uint32 currentTime = SDL_GetTicks();
        if (currentTime - lastTime > 100) {
            lastTime = currentTime;
            Update();
            Render();
        }
    }
}

void Game::HandleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            m_running = false;
        }
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
            m_running = false;
        }
    }
}

void Game::Update() {
}

void Game::Render() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colorDist(0, 255);

    m_renderer->SetDrawColor(colorDist(gen), colorDist(gen), colorDist(gen), 255);
    m_renderer->Clear();

    for (int i = 0; i < 10; i++) {
        int x = colorDist(gen) % (WINDOW_WIDTH - 50);
        int y = colorDist(gen) % (WINDOW_HEIGHT - 50);
        m_renderer->SetDrawColor(colorDist(gen), colorDist(gen), colorDist(gen), 255);
        m_renderer->FillRect(x, y, 50, 50);
    }

    m_renderer->Present();
}

void Game::Shutdown() {
    if (m_renderer) {
        delete m_renderer;
        m_renderer = nullptr;
    }

    SDLNet_Quit();
    Mix_CloseAudio();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}