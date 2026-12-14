#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <faast/DevMode.hpp> //read the readme in "faast" for more ;)

class blocks { //for the world saving
    public:
        #define AIR 1
        #define _PLAYER 0
        #define GRASS 2
}; class World { //to read the world save file
    private:
    Dev dev;
    blocks blocks;
    int __devWX = 15;
    int __devWY = 5;
    int colorLoc = -1;
    int tilePositionLocation = -1;
    struct _WorldsData {
        int levelTries; //how many lives for the player
        std::string name;
        std::vector<std::vector<int>> data;
        int maxY;
        int maxX;
    };
        std::string _WSFS = "dat/World/";
        std::filesystem::path WSF = _WSFS; //World save folder


        bool _WSF_Exist = std::filesystem::is_directory(WSF);

        public:

        std::vector<_WorldsData> __World;

        void Init(GLuint program) {
            colorLoc = glGetUniformLocation(program, "uColor");
            tilePositionLocation =
                glGetUniformLocation(program, "uPosition");
        }

        void _createDebugWorld(bool _outputWorldData) {
            __World.push_back({});
            __World[0].name.push_back({});
            __World[0].name = "Debug_World";
            __World[0].maxX = 15;
            __World[0].maxY = 5;

            __World[0].data.assign(
                __World[0].maxY,
                std::vector<int>(__World[0].maxX, AIR)
            );

            __World[0].data[2][3] = GRASS;
            __World[0].data[2][4] = GRASS;
            __World[0].data[2][5] = GRASS;

            if(_outputWorldData) {
                for(int y = 0; y < __World[0].maxY; y++) {
                    for(int x = 0; x < __World[0].maxX; x++) {
                        std::cout << __World[0].data[y][x];
                    }
                    std::cout << std::endl;
                }
            }

        } void DrawTile(int blockID, int x, int y) {
                if(blockID == AIR) {
                    return;
                }
                    float posX = x * 0.1f;
                    float posY = y * 0.1f;

                switch(blockID) {
                case GRASS:
                    glUniform3f(colorLoc, 0.0f, 1.0f, 0.0f);
                    break;
                }
                glUniform2f(tilePositionLocation, posX, posY );

                glDrawArrays(GL_TRIANGLES, 0, 6 );

            } void RenderWorld(_WorldsData& world) {
            for(int y = 0; y < world.maxY; y++) {
                for(int x = 0; x < world.maxX; x++) {
                    DrawTile( world.data[y][x], x, y );
                }
            }
            }

        void ListFiles() {
            std::cout << "test" << std::endl;
            if(!_WSF_Exist) { //looking if folder exists
                    dev.Error("Folder: " + _WSFS +" does not exist");
                    return;
                } for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(WSF)) {
                if (entry.path().extension() == ".world") {
                    std::cout << entry.path().filename() << '\n';
            }
            }
        }
        
}; class player {
    private:
        int _PLives;
        std::string _Pname;

    public:

      float _PSize = 0.4f;

        inline void _PSetLives(int _lives) { //set player lives
            _PLives = _lives;
        } inline void _PGiveLives(int _lives) { //give player lives
            _PLives += _lives;
        } inline std::string _getPName() { //geting the name from the player (for Leaderboard good)
            return _Pname;
        }
};