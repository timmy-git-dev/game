#pragma once

#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <faast/DevMode.hpp> //read the readme in "faast" for more ;)

class blocks { //for the world saving
    public:
        #define AIR 1
        #define _PLAYER 0
        #define GRASS 2
};

struct WorldData {
    int levelTries = 0;
    std::string name;
    std::vector<std::vector<int>> data;
    int maxY = 0;
    int maxX = 0;
};

class World { //to read the world save file
    private:
    Dev dev;
    blocks blocks;
    int __devWX = 15;
    int __devWY = 5;
        std::string _WSFS = "dat/World/";
        std::filesystem::path WSF = _WSFS; //World save folder


        bool _WSF_Exist = std::filesystem::is_directory(WSF);

        public:

        std::vector<WorldData> __World;

        void _createDebugWorld(bool _outputWorldData) {
            __World.push_back({});
            __World[0].name = "Debug_World";
            __World[0].maxX = 15;
            __World[0].maxY = 5;

            __World[0].data.assign(
                __World[0].maxY,
                std::vector<int>(__World[0].maxX, AIR)
            );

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