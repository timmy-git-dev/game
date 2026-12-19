#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <SDL2/SDL.h>
#include <glad/gl.h>
#include <algorithm>
#include <faast/DevMode.hpp> //read the readme in "faast" for more ;)
#include "GameDebug.hh"

class blocks { //the blocks
    public:
        #define _tileSize 30 //in pixels

        #define AIR 1

        #define _PLAYER 0
        #define _PLAYERC 0.392157f, 0.117647f, 0.431373f
        #define GRASS 2
        #define GRASSC 0.117647f, 0.823529f, 0.196078f
}; class World { //to read the world save file
    private:
    Dev dev;
    blocks blocks;
    int __devWX = 15;
    int __devWY = 5;
    struct _WorldsData {
        int levelTries; //how many lives for the player
        std::string name;
        std::vector<std::vector<int>> data;
        int maxY;
        int maxX;
    };
        std::string _WSFS = "dat/world/";
        std::filesystem::path WSF = _WSFS; //World save folder
        std::vector<_WorldsData> __World;

        bool _WSF_Exist = std::filesystem::is_directory(WSF);

        public:

        int _TilesRendertW = 0;
        int _TilesRendertH = 0;

        void _createDebugWorld(bool _outputWorldData) {
            __World.push_back({});
            __World[0].name.push_back({});
            __World[0].name = "Debug_World";
            __World[0].maxX = 15;
            __World[0].maxY = 5;

            // for(int i = 0; i < __World[0].maxX; i++) {
            //     __World[0].data.push_back({});
            //     __World[0].data[i].push_back(i);
            //     std::cout << "pushed back: " << i << std::endl;
            // } std::cout << "stopped pushing back X\n";
            for(int i = 0; i < __World[0].maxY; i++) {
                // __World[0].data[1].push_back({});
                // __World[0].data[1].push_back(i);

                // __World[0].data[3].push_back({});
                // __World[0].data[3].push_back(i);

                // __World[0].data[3].push_back({});
                // __World[0].data[3].push_back(i);

                // __World[0].data[3].push_back({});
                // __World[0].data[3].push_back(i);

                __World[0].data.assign( __World[0].maxY, std::vector<int>(__World[0].maxX, AIR));

            for (int x = 0; x < __World[0].maxX; ++x) {
                __World[0].data[0][x] = GRASS;
            }

            if(_outputWorldData) {
                for(int y = 0; y < __World[0].maxY; y++) {
                    for(int x = 0; x < __World[0].maxX; x++) {
                        std::cout << __World[0].data[y][x];
                    }
                    std::cout << std::endl;
                }
            }

        }

        }

        void ListFiles() {
                if(_WSF_Exist) {
                    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(WSF)) {
                        if (entry.path().extension() == ".world") {
                            std::cout << entry.path().filename() << '\n';
                        }
                    }
                } else {
                
                    //create the folder
                    dev.Warning("Creating World Folder");
                    std::filesystem::create_directory(WSF);
                    
                    // Create an ofstream object
                    std::ofstream file;

                    // Open the file in output mode
                    file.open(WSF / "Debug_World.world");

                    // Check if the file was created successfully
                    if (!file.is_open()) {
                        dev.Error("Error in creating file!");
                        return;
                    }

                    std::cout << "File created successfully.";

                    // Close the file
                    file.close();
                }
            }
        }; class player {
    private:
        int _PLives;
        std::string _Pname;

    public:

      float _PSize = 0.2f;

        inline void _PSetLives(int _lives) { //set player lives
            _PLives = _lives;
        } inline void _PGiveLives(int _lives) { //give player lives
            _PLives += _lives;
        } inline std::string _getPName() { //geting the name from the player (for Leaderboard good)
            return _Pname;
        }
    };
     class renderer {
        private:
        
        public:

           void drawWorld(
               GLuint _program,
               GLuint _VAO,
               const World* _world,
               int _viewportWidth,
               int _viewportHeight
           ) {

                if (_viewportWidth <= 0 || _viewportHeight <= 0) return;

                const int _tilesX = _world->_TilesRendertW;
                const int _tilesY = _world->_TilesRendertH;

                const float _tileWidth =
                    (2.0f * _tileSize) / _viewportWidth;
                const float _tileHeight =
                    (2.0f * _tileSize) / _viewportHeight;
                const float _scaleX = _tileWidth / 0.2f;
                const float _scaleY = _tileHeight / 0.2f;

                glUseProgram(_program);
                glBindVertexArray(_VAO);

                GLint _posLoc = glGetUniformLocation(_program, "uPosition");
                GLint _scaleLoc = glGetUniformLocation(_program, "uScale");
                GLint _colorLoc = glGetUniformLocation(_program, "uColor");

                glUniform2f(_scaleLoc, _scaleX, _scaleY);

                glUniform1f(
                    glGetUniformLocation(_program, "uViewScale"),
                    1.0f
                );

                glUniform2f(
                    glGetUniformLocation(_program, "uViewOffset"),
                    0.0f, 0.0f
                );

                glUniform3f(_colorLoc, 1.0f, 0.0f, 0.0f);

                // Draw every tile outline, the viewport clips partial edge cells.
                for (int _y = 0; _y < _tilesY; _y++) {
                    for (int _x = 0; _x < _tilesX; _x++) {

                        float _posX =
                            -1.0f + (_x + 0.5f) * _tileWidth;

                        float _posY =
                            1.0f - (_y + 0.5f) * _tileHeight;

                        glUniform2f(_posLoc, _posX, _posY);

                        glDrawArrays(GL_LINE_LOOP, 0, 4);
                    }
                }

                if (_tilesX > 0 && _tilesY > 0 &&
                    _viewportWidth > 1 && _viewportHeight > 1) {
                    // Keep the one-pixel perimeter stroke inside the viewport clip.
                    const float _borderWidth =
                        2.0f * (_viewportWidth - 1) / _viewportWidth;
                    const float _borderHeight =
                        2.0f * (_viewportHeight - 1) / _viewportHeight;
                    glUniform2f(
                        _scaleLoc,
                        _borderWidth / 0.2f,
                        _borderHeight / 0.2f
                    );
                    glUniform2f(_posLoc, 0.0f, 0.0f);
                    glDrawArrays(GL_LINE_LOOP, 0, 4);
                }
        }
    }; //do later