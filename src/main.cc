#define SDL_MAIN_HANDLED

#include <SDL2/SDL.h>
#include <glad/gl.h>
#include <iostream>
#include <comon/shader.hh>
#include <comon/GameLogic.hh>
#include <comon/WorldRenderer.hh>

int main() {
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cout << SDL_GetError() << '\n';
        return 1;
    }

    // Request OpenGL 3.3 Core.
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* _window = SDL_CreateWindow(
        "Example",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        960, 540,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (!_window) {
        std::cout << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_GLContext _context = SDL_GL_CreateContext(_window);

    if (!_context) {
        std::cout << SDL_GetError() << '\n';
        SDL_DestroyWindow(_window);
        SDL_Quit();
        return 1;
    }

    // Load OpenGL functions AFTER creating the context.
    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
        SDL_GL_DeleteContext(_context);
        SDL_DestroyWindow(_window);
        SDL_Quit();
        return 1;
    }

    auto updateViewport = [&]() {
        int width, height;
        SDL_GL_GetDrawableSize(_window, &width, &height);
        const int viewportSize = width < height ? width : height;
        glViewport(
            (width - viewportSize) / 2,
            (height - viewportSize) / 2,
            viewportSize,
            viewportSize
        );
    };
    updateViewport();

    // Set VSync, such that SDL will only swap the render-buffer if the time matches your monitors refresh rate (i.e: 60hz or 144hz for example.)
    SDL_GL_SetSwapInterval(1);

    player _player;
    // Testing to determine the OpenGL version.
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << '\n';

    const GLfloat _halfPSize = _player._PSize / 2.0f;
    static const GLfloat g_vertex_buffer_data[] = {
        -_halfPSize, -_halfPSize, 0.0f,
         _halfPSize, -_halfPSize, 0.0f,
         _halfPSize,  _halfPSize, 0.0f,
        -_halfPSize,  _halfPSize, 0.0f,
    };
    // Note: Most "GLuint"s refer to handles, or IDs to OpenGL objects stored on the GPU. It is not an address to any memory, and a handle to different
    //       objects may have the same ID, but are not the same.

    // Create the vertex buffer's ID, note that this is used in combination with glEnableVertexAttribArray to assign the buffer to the "layout = 0" in the shader.
    // Typically, you would bind the vertex array, then do glEnableVertexAttribArray each frame, but because we only have 1 , it never un-binds.
    GLuint VertexArrayID;
    glGenVertexArrays(1, &VertexArrayID);
    glBindVertexArray(VertexArrayID);
    

   // Create the vertex buffer, note that this is just 1 example of a "buffer", which is essentially just data passed to the GPU as a sequence of bytes.
   // In this specific case, it is sent to the GPU and used for every vertex shader call, and is the sizeof() the entire buffer. Later, glVertexAttribPointer is used each frame
   // to indicate that every 3 floats are for a single "vertex" in a vertex shader, which make up it's 3 xyz coordinates.
   GLuint vertexbuffer;
   GLuint IndexBuffer;

   glGenBuffers(1, &IndexBuffer);
   glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IndexBuffer);
   glGenBuffers(1, &vertexbuffer);
   glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
   glBufferData(GL_ARRAY_BUFFER, sizeof(g_vertex_buffer_data), g_vertex_buffer_data, GL_STATIC_DRAW);

   static const GLuint g_index_buffer_data[] = {
       0, 1, 2, //Triangle 1
       0, 2, 3 //Triangle 2
   };
   glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(g_index_buffer_data), g_index_buffer_data, GL_DYNAMIC_DRAW);

   // Create the shaders, note that you can keep individual vertex and fragment shader handles if you want to
   // "mix and match" vertex/fragment shaders, but you will need separate programs for each pair of shaders.
    GLuint _program = LoadShaders("dat/example.vert", "dat/example.frag");
   if (_program == 0) {
       glDeleteBuffers(1, &IndexBuffer);
       glDeleteBuffers(1, &vertexbuffer);
       glDeleteVertexArrays(1, &VertexArrayID);
       SDL_GL_DeleteContext(_context);
       SDL_DestroyWindow(_window);
       SDL_Quit();
       return 1;
   }

   const GLint playerColorLocation = glGetUniformLocation(_program, "uColor");
   const GLint playerPositionLocation = glGetUniformLocation(_program, "uPosition");
   const GLint playerScaleLocation = glGetUniformLocation(_program, "uScale");
   const GLint playerViewScaleLocation = glGetUniformLocation(_program, "uViewScale");
   if (playerColorLocation < 0 || playerPositionLocation < 0 || playerScaleLocation < 0 ||
       playerViewScaleLocation < 0) {
       std::cerr << "Shader is missing a required uniform\n";
       glDeleteProgram(_program);
       glDeleteBuffers(1, &IndexBuffer);
       glDeleteBuffers(1, &vertexbuffer);
       glDeleteVertexArrays(1, &VertexArrayID);
       SDL_GL_DeleteContext(_context);
       SDL_DestroyWindow(_window);
       SDL_Quit();
       return 1;
   }

   WorldRenderer worldRenderer;
   worldRenderer.Initialize(_program);

    bool      _running = true;
    bool      _timeRunning = true;
    int64_t   _timeN = 0; //time New | int for better precision
    int       _timeS = 5; //time speed
    
    SDL_Event _event;
    World _world;

    _world._createDebugWorld(true);
    _world.ListFiles();

    constexpr float tileSize = 0.4f;
    constexpr int groundTileX = 4;
    constexpr int groundTileY = 0;
    const WorldData& activeWorld = _world.__World[0];
    const float playerPositionX =
        (groundTileX - (activeWorld.maxX - 1) / 2.0f) * tileSize;
    const float groundTileCenterY =
        (groundTileY - (activeWorld.maxY - 1) / 2.0f) * tileSize;
    const float playerPositionY =
        groundTileCenterY + (tileSize + _player._PSize) / 2.0f;

    while (_running) {
        while (SDL_PollEvent(&_event)) {
            if (_event.type == SDL_QUIT)
            {
                _running = false;
            }

            if (_event.type == SDL_WINDOWEVENT && _event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            {
                updateViewport();
            }
        }

        glClearColor(0.7f, 0.7f, 0.7f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // This full block of code is used just for binding the shader and it's parameters, to draw different "meshes" with a
        // single program, you can (and for performance reasons, should) keep the program bound for all usages of that shader.
        const float worldViewScale = worldRenderer.Render(_world.__World[0]);

        glUseProgram(_program);
        glUniform3f(playerColorLocation, 1.0f, 0.5f, 0.0f);
        glUniform2f(playerPositionLocation, playerPositionX, playerPositionY);
        glUniform1f(playerScaleLocation, 1.0f);
        glUniform1f(playerViewScaleLocation, worldViewScale);
        glBindVertexArray(VertexArrayID);
        glEnableVertexAttribArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

        glDrawElements( GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr );
        glDisableVertexAttribArray(0);

        glBindVertexArray(0);

        if(_timeRunning) {
            _timeN += _timeS;
            if(_timeN >= 100) { //1 tick = 100 mtick/s
                _timeN = 0;
            }
        }

        SDL_GL_SwapWindow(_window);
    }

    worldRenderer.Shutdown();
    glDeleteProgram(_program);
    glDeleteBuffers(1, &IndexBuffer);
    glDeleteBuffers(1, &vertexbuffer);
    glDeleteVertexArrays(1, &VertexArrayID);
    SDL_GL_DeleteContext(_context);
    SDL_DestroyWindow(_window);
    SDL_Quit();

    return 0;
}