#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <stdexcept>
#include <faast/DevMode.hpp> //read the readme in "faast" for more ;)

class blocks { //for the world saving
    public:
        #define _tileSize 10 //in pixels
        #define AIR 1
        #define _PLAYER 0
        #define GRASS 2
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

        int _TilesRendertW;
        int _TilesRendertH;

        void _createDebugWorld(bool _outputWorldData) {
            __World.push_back({});
            __World[0].name.push_back({});
            __World[0].name = "Debug_World";
            __World[0].maxX = 15;
            __World[0].maxY = 5;

            for(int i = 0; i < __World[0].maxX; i++) {
                __World[0].data.push_back({});
                __World[0].data[i].push_back(i);
                std::cout << "pushed back: " << i << std::endl;
            } std::cout << "stopped pushing back X\n";
            for(int i = 0; i < __World[0].maxY; i++) {
                __World[0].data[1].push_back({});
                __World[0].data[1].push_back(i);

                __World[0].data[3].push_back({});
                __World[0].data[3].push_back(i);

                __World[0].data[3].push_back({});
                __World[0].data[3].push_back(i);

                __World[0].data[3].push_back({});
                __World[0].data[3].push_back(i);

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