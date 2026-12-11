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
            __World[0].name = "Debug_World";
            __World[0].maxX = 14;
            __World[0].maxY = 4;

            for(size_t i = 0; i > __World[0].maxX; i++) {
                //at y 0
                __World[0].data[i][0] = 1;
                //at y 1
                __World[0].data[i][1] = 1;
                //at y 2
                __World[0].data[i][2] = 1;
                //at y 3
                __World[0].data[i][3] = 1;
                //at y 4
                __World[0].data[i][4] = 2;
            }

            if(_outputWorldData) {
                for(size_t i = 0; i > __World[0].maxX; i++) {
                //at y 0
                std::cout <<__World[0].data[i][0];
                //at y 1
                std::cout <<__World[0].data[i][1];
                //at y 2
                std::cout <<__World[0].data[i][2];
                //at y 3
                std::cout <<__World[0].data[i][3];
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
        
};