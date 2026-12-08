
#define SDL_MAIN_HANDLED

#include <SDL2/SDL.h>
#include <glad/gl.h>
#include <iostream>

int main()
{
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return std::cerr << SDL_GetError() << '\n', 1;

    // Request OpenGL 3.3 Core.
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* window = SDL_CreateWindow(
        "SDL2 + OpenGL",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        960, 540,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (!window)
        return std::cerr << SDL_GetError() << '\n', SDL_Quit(), 1;

    SDL_GLContext context = SDL_GL_CreateContext(window);

    if (!context)
        return std::cerr << SDL_GetError() << '\n',
               SDL_DestroyWindow(window), SDL_Quit(), 1;

    // Load OpenGL functions AFTER creating the context.
    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress))
        return std::cerr << "Failed to initialize GLAD\n",
               SDL_GL_DeleteContext(context),
               SDL_DestroyWindow(window), SDL_Quit(), 1;

    SDL_GL_SetSwapInterval(1);

    int width, height;
    SDL_GL_GetDrawableSize(window, &width, &height);
    glViewport(0, 0, width, height);

    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << '\n';

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            {
                int width, height;
                SDL_GL_GetDrawableSize(window, &width, &height);
                glViewport(0, 0, width, height);
            }
        }

        glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
