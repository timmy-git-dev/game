#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <iostream>

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return std::cerr << SDL_GetError() << '\n', 1;

    SDL_Window* window = SDL_CreateWindow(
        "SDL2 Test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        960, 540,
        SDL_WINDOW_SHOWN
    );

    if (!window)
        return std::cerr << SDL_GetError() << '\n', SDL_Quit(), 1;

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);

    if (!renderer)
        return std::cerr << SDL_GetError() << '\n',
               SDL_DestroyWindow(window), SDL_Quit(), 1;

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}