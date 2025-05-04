#include <iostream>
#include <SDL.h>
#include <SDL_image.h>

#include "Game.h"

Game::Game() {
    isRunning = false;
}

Game::~Game() {}

void Game::Initialize() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cerr << "Error initializing SDL." << std::endl;
        return;
    }

    SDL_DisplayMode displayMode;
    SDL_GetCurrentDisplayMode(0, &displayMode);

    windowWidth = 800;
    windowHeight = 600;
    
    window = SDL_CreateWindow(NULL, 
        SDL_WINDOWPOS_CENTERED, 
        SDL_WINDOWPOS_CENTERED,
        windowWidth,
        windowHeight,
        SDL_WINDOW_BORDERLESS
    );
    if (!window) {
        std::cerr << "Error creating window." << std::endl;
        return;
    }

    rd = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!rd) {
        std::cerr << "Error creating renderer." << std::endl;
        return;
    }

    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);

    isRunning = true;
    std::cout << "Game initialized." << std::endl;
}

void Game::Setup() {
    
}

void Game::Run() {
    Setup();
    while(isRunning) {
        ProcessInput();
        Update();
        Render();
    }
}

void Game::ProcessInput() {
    SDL_Event evt;
    while(SDL_PollEvent(&evt)) {
        switch(evt.type) {
            case SDL_QUIT:
                isRunning = false;
                break;
            case SDL_KEYDOWN:
                std::cout << "Key pressed: " << evt.key.keysym.sym << " " << SDLK_ESCAPE << std::endl;
                if (evt.key.keysym.sym == SDLK_ESCAPE) {
                    isRunning = false;
                }
                break;
        }
    }
}
    
void Game::Update() {}

void Game::Render() {
    SDL_SetRenderDrawColor(rd, 21, 21, 21, 255);
    
    if (SDL_RenderClear(rd) != 0) {
        std::cerr << "Error clearing renderer." << std::endl;
        return;
    }

    SDL_Rect player = { 10, 10, 20, 20 };
    SDL_SetRenderDrawColor(rd, 255, 255, 255, 255);
    SDL_RenderFillRect(rd, &player);

    SDL_RenderPresent(rd);
}

void Game::Destroy() {
    SDL_DestroyRenderer(rd);
    SDL_DestroyWindow(window);
    SDL_Quit();

    std::cout << "Game destroyed." << std::endl;
}