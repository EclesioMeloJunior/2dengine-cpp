#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <glm/glm.hpp>
#include <spdlog/spdlog.h>

#include "Game.h"
#include "ECS.h"
#include "TwodengineConfig.h"

Game::Game() {
    isRunning = false;
}

Game::~Game() {}

void Game::Initialize() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        spdlog::error("Error initializing SDL.");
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
        spdlog::error("Error creating window.");
        return;
    }

    rd = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!rd) {
        spdlog::error("Error creating renderer.");
        return;
    }

    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);

    isRunning = true;
    spdlog::info("Game initialized.");
}

void Game::Setup() {
    
}

void Game::Update() {
    int timeToWait = MILLISECONDS_PER_FRAME - (SDL_GetTicks() - prevTicksFrame);
    if (timeToWait > 0 && timeToWait <= MILLISECONDS_PER_FRAME) {
        SDL_Delay(timeToWait);
    }

    double deltaTime = (SDL_GetTicks() - prevTicksFrame) / 1000.0f;
    
    prevTicksFrame = SDL_GetTicks();
    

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
                std::string pressedLog = std::string("key pressed: ") + std::to_string(evt.key.keysym.sym);
                spdlog::info(pressedLog);

                if (evt.key.keysym.sym == SDLK_ESCAPE) {
                    isRunning = false;
                }
                break;
        }
    }
}

void Game::Render() {
    SDL_SetRenderDrawColor(rd, 21, 21, 21, 255);
    if (SDL_RenderClear(rd) != 0) {
        spdlog::error("Error clearing renderer.");
        return;
    }

    SDL_RenderPresent(rd);
}

void Game::Destroy() {
    SDL_DestroyRenderer(rd);
    SDL_DestroyWindow(window);
    SDL_Quit();

    spdlog::info("Game destroyed.");
}