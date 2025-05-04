#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <glm/glm.hpp>
#include <imgui/imgui.h>
#include <sol/sol.hpp>
#include "TwodengineConfig.h"

#include "Game.h"

int main()
{
    Game game;

    game.Initialize();
    game.Run();
    game.Destroy();

    return 0;
}
 