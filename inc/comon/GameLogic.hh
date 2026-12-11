#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>

class blocks { //for the world saving
    public:
        #define AIR 1
        #define _PLAYER 0
        #define GRASS 2
}; class World { //to read the world save file
    private:
    struct WorldsData {
        std::string name;
        std::string data;
    };
        std::filesystem::path WSF = "World/"; //World save folder
        std::vector<WorldsData> World;

        public:

        void ListFiles() {
            for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(WSF)) {
                if (entry.path().extension() == ".txt") {
                    std::cout << entry.path().filename() << '\n';
            }
            }
        }
        
};