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
    struct _WorldsData {
        int levelTries; //how many lives for the player
        std::string name;
        std::vector<std::vector<int>> data;
        int maxY;
        int maxX;
    };
        std::string _WSFS = "World/";
        std::filesystem::path WSF = _WSFS; //World save folder
        std::vector<_WorldsData> __World;

        bool _WSF_Exist = std::filesystem::is_directory(WSF);

        public:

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
                std::cout << "pushed back: " << i << std::endl;
            } std::cout << "stopped pushing back Y \n";

            for(int x = 0; x < __World[0].maxX; x++) {
                __World[0].data.push_back({});

                for(int y = 0; y < __World[0].maxY; y++) {
                    __World[0].data[x].push_back(0);
                }
            }
            

            int maxYL = 0;
            

            for(int i = 0; i < (__World[0].maxX); i++) {
                std::cout << " loop start\n";
                std::cout << "i=" << i << " size=" << __World[0].data[i].size() << std::endl;
                maxYL = 0;
                //at y 0
                __World[0].data[i][maxYL] = 1;
                //at y 1
                maxYL = 1;
                __World[0].data[i][maxYL] = 1;
                //at y 2
                maxYL = 2;
                __World[0].data[i][maxYL] = 1;
                //at y 3
                maxYL = 3;
                __World[0].data[i][maxYL] = 1;
                //at y 4
                maxYL = 4;
                __World[0].data[i][maxYL] = 1;
                std::cout << "loop\n";
            }

            if(_outputWorldData) {
                for(int i = 0; i < __World[0].maxX; i++) {
                //at y 0
                std::cout << __World[0].data[i][0];
                //at y 1
                std::cout << __World[0].data[i][1];
                //at y 2
                std::cout << __World[0].data[i][2];
                //at y 3
                std::cout << __World[0].data[i][3];
                //at y 4
                std::cout << __World[0].data[i][4] << std::endl;
            }

            }

        }

        void ListFiles() {
            std::cout << "test" << std::endl;
            if(_WSF_Exist) { //looking if folder exists
                    dev.Error("Folder: " + _WSFS +" does not exist");
                    return;
                } for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(WSF)) {
                if (entry.path().extension() == ".txt") {
                    std::cout << entry.path().filename() << '\n';
            }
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