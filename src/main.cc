#define SDL_MAIN_HANDLED

#include <SDL2/SDL.h>
#include <glad/gl.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <vector>
#include <comon/shader.hh>
#include <comon/GameLogic.hh>
#include <comon/GameDebug.hh>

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
        "rendering World Alpha",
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

    int _viewportWidth = 0;
    int _viewportHeight = 0;
    player _player;
    World _world;
    Dev _dev;
    _dev.activateDevMode(true);
    std::vector<GLenum> _reportedOpenGLErrors;

    auto logOpenGLErrors = [&]() {
        GLenum _error;
        while ((_error = glGetError()) != GL_NO_ERROR) {
            if (std::find(
                    _reportedOpenGLErrors.begin(),
                    _reportedOpenGLErrors.end(),
                    _error
                ) == _reportedOpenGLErrors.end()) {
                std::ostringstream _errorMessage;
                _errorMessage << "OpenGL error 0x" << std::hex << _error;
                _dev.Error(_errorMessage.str());
                _reportedOpenGLErrors.push_back(_error);
            }
        }
    };

    auto updateViewport = [&]() {
        int _drawableWidth, _drawableHeight;
        SDL_GL_GetDrawableSize(_window, &_drawableWidth, &_drawableHeight);

        update::_updateViewport(_window, &_viewportWidth, &_viewportHeight);
        _world._TilesRendertW =
            (_viewportWidth + _tileSize - 1) / _tileSize;
        _world._TilesRendertH =
            (_viewportHeight + _tileSize - 1) / _tileSize;

        GLint _glViewport[4] = {};
        glGetIntegerv(GL_VIEWPORT, _glViewport);

        const int _expectedViewportX = 0;
        const int _expectedViewportY = 0;
        const int _expectedTilesX =
            (_glViewport[2] + _tileSize - 1) / _tileSize;
        const int _expectedTilesY =
            (_glViewport[3] + _tileSize - 1) / _tileSize;
        const float _tileWidthNDC = _viewportWidth > 0
            ? (2.0f * _tileSize) / _viewportWidth
            : 0.0f;
        const float _tileHeightNDC = _viewportHeight > 0
            ? (2.0f * _tileSize) / _viewportHeight
            : 0.0f;
        const float _scaleX = _tileWidthNDC / _player._PSize;
        const float _scaleY = _tileHeightNDC / _player._PSize;
        const float _borderScaleX = _viewportWidth > 1
            ? (2.0f * (_viewportWidth - 1)) /
                (_viewportWidth * _player._PSize)
            : 0.0f;
        const float _borderScaleY = _viewportHeight > 1
            ? (2.0f * (_viewportHeight - 1)) /
                (_viewportHeight * _player._PSize)
            : 0.0f;
        const float _firstX = -1.0f + 0.5f * _tileWidthNDC;
        const float _firstY = 1.0f - 0.5f * _tileHeightNDC;
        const float _lastX = -1.0f +
            (_world._TilesRendertW - 0.5f) * _tileWidthNDC;
        const float _lastY = 1.0f -
            (_world._TilesRendertH - 0.5f) * _tileHeightNDC;
        const float _gridRight = _viewportWidth > 0
            ? _world._TilesRendertW * _tileWidthNDC * _glViewport[2] / 2.0f
            : 0.0f;
        const float _gridBottom = _viewportHeight > 0
            ? _world._TilesRendertH * _tileHeightNDC * _glViewport[3] / 2.0f
            : 0.0f;
        const float _visibleWidth = std::min(
            static_cast<float>(_glViewport[2]), _gridRight);
        const float _visibleHeight = std::min(
            static_cast<float>(_glViewport[3]), _gridBottom);
        const float _tilePixelsX = _tileWidthNDC * _glViewport[2] / 2.0f;
        const float _tilePixelsY = _tileHeightNDC * _glViewport[3] / 2.0f;
        const float _gridMismatchX = _visibleWidth - _glViewport[2];
        const float _gridMismatchY = _visibleHeight - _glViewport[3];
        const bool _viewportMismatch =
            _glViewport[0] != _expectedViewportX ||
            _glViewport[1] != _expectedViewportY ||
            _glViewport[2] != _drawableWidth ||
            _glViewport[3] != _drawableHeight;
        const bool _tileCountMismatch =
            _world._TilesRendertW != _expectedTilesX ||
            _world._TilesRendertH != _expectedTilesY;

        std::ostringstream _gridDiagnostics;
        _gridDiagnostics << std::fixed << std::setprecision(3)
            << "Grid: drawable=" << _drawableWidth << "x" << _drawableHeight
            << ", GL viewport=(" << _glViewport[0] << "," << _glViewport[1]
            << " " << _glViewport[2] << "x" << _glViewport[3] << ")"
            << ", viewportSize=" << _viewportWidth << "x" << _viewportHeight
            << ", tileSize=" << _tileSize << "px"
            << ", tiles=" << _world._TilesRendertW << "x"
            << _world._TilesRendertH
            << ", tileNDC=" << _tileWidthNDC << "x" << _tileHeightNDC
            << ", scale=" << _scaleX << "x" << _scaleY
            << ", borderScale=" << _borderScaleX << "x" << _borderScaleY
            << ", firstNDC=(" << _firstX << "," << _firstY << ")"
            << ", lastNDC=(" << _lastX << "," << _lastY << ")"
            << ", gridBoundsViewportPx=(0,0)-(" << _gridRight << ","
            << _gridBottom << "), visibleGridPx=" << _visibleWidth << "x"
            << _visibleHeight
            << ", borderBoundsViewportPx=(0.5,0.5)-("
            << std::max(0, _glViewport[2] - 1) + 0.5f << ", "
            << std::max(0, _glViewport[3] - 1) + 0.5f << ")"
            << ", actualTilePx=" << _tilePixelsX << "x" << _tilePixelsY
            << ", uViewScale=1, uViewOffset=(0,0)"
            << ", mismatchPx=" << _gridMismatchX << "x" << _gridMismatchY;
        _dev.Debug(_gridDiagnostics.str());

        if (_viewportMismatch || _tileCountMismatch ||
            std::abs(_gridMismatchX) > 0.01f ||
            std::abs(_gridMismatchY) > 0.01f ||
            std::abs(_tilePixelsX - _tileSize) > 0.01f ||
            std::abs(_tilePixelsY - _tileSize) > 0.01f) {
            std::ostringstream _warning;
            _warning << "Grid dimension mismatch: expected viewport=("
                << _expectedViewportX << "," << _expectedViewportY << " "
                << _drawableWidth << "x" << _drawableHeight
                << "), actual=(" << _glViewport[0] << "," << _glViewport[1]
                << " " << _glViewport[2] << "x" << _glViewport[3]
                << "), expected tiles=" << _expectedTilesX << "x"
                << _expectedTilesY << ", actual tiles="
                << _world._TilesRendertW << "x" << _world._TilesRendertH;
            _dev.Warning(_warning.str());
        }

        logOpenGLErrors();
    };
    updateViewport();

    // Set VSync, such that SDL will only swap the render-buffer if the time matches your monitors refresh rate (i.e: 60hz or 144hz for example.)
    SDL_GL_SetSwapInterval(1);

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

   glGenBuffers(1, &vertexbuffer);
   glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
   glBufferData(GL_ARRAY_BUFFER, sizeof(g_vertex_buffer_data), g_vertex_buffer_data, GL_STATIC_DRAW);

   // Create the shaders, note that you can keep individual vertex and fragment shader handles if you want to
   // "mix and match" vertex/fragment shaders, but you will need separate programs for each pair of shaders.
    GLuint _program = LoadShaders("dat/example.vert", "dat/example.frag");
   bool _gridUniformsValid = _program != 0;
   if (_gridUniformsValid) {
       const GLint _positionLoc = glGetUniformLocation(_program, "uPosition");
       const GLint _scaleLoc = glGetUniformLocation(_program, "uScale");
       const GLint _colorLoc = glGetUniformLocation(_program, "uColor");
       const GLint _viewScaleLoc = glGetUniformLocation(_program, "uViewScale");
       const GLint _viewOffsetLoc = glGetUniformLocation(_program, "uViewOffset");

       std::ostringstream _uniformDiagnostics;
       _uniformDiagnostics << "Grid shader uniform locations: uPosition="
           << _positionLoc << ", uScale=" << _scaleLoc
           << ", uColor=" << _colorLoc << ", uViewScale=" << _viewScaleLoc
           << ", uViewOffset=" << _viewOffsetLoc;
       _dev.Debug(_uniformDiagnostics.str());

       _gridUniformsValid =
           _positionLoc >= 0 &&
           _scaleLoc >= 0 &&
           _colorLoc >= 0 &&
           _viewScaleLoc >= 0 &&
           _viewOffsetLoc >= 0;
       if (!_gridUniformsValid) {
           _dev.Error("Grid shader is missing one or more required uniforms");
       }
   } else {
       _dev.Error("Grid shader program could not be created");
   }
   logOpenGLErrors();

    bool      _running = true;
    bool      _timeRunning = true;
    int64_t   _timeN = 0; //time New | int for better precision
    int       _timeS = 5; //time speed
    
    SDL_Event _event;
    blocks _blocks;
    renderer __Wrender; //renders the world
    GameDebug _GDebug;

    _world._createDebugWorld(true);
    _world.ListFiles();
    _GDebug.Enable("RG");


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

        //temporary rendering t

        // This full block of code is used just for binding the shader and it's parameters, to draw different "meshes" with a
        // single program, you can (and for performance reasons, should) keep the program bound for all usages of that shader.
        if (_GDebug.IsEnabled("RG") && _gridUniformsValid) {
            glUseProgram(_program);
            glBindVertexArray(VertexArrayID);
            glEnableVertexAttribArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
            __Wrender.drawWorld(
                _program,
                VertexArrayID,
                &_world,
                _viewportWidth,
                _viewportHeight
            );
            glDisableVertexAttribArray(0);
        }
        logOpenGLErrors();

        if(_timeRunning) {
            _timeN += _timeS;
            if(_timeN >= 100) { //1 tick = 100 mtick/s
                _timeN = 0;
            }
        }

        SDL_GL_SwapWindow(_window);
    }

    SDL_GL_DeleteContext(_context);
    SDL_DestroyWindow(_window);
    SDL_Quit();

    return 0;
}