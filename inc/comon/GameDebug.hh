#pragma once

#include <faast/DevMode.hpp>
#include <stdexcept>

class GameDebug {
    private:
        struct DebugP {
            bool _renderGrid = false;
        };

        DebugP Dsettings;

    public:

        void Enable(const std::string DOption) { //RG = RenderGrid, 
                if(DOption == "RG") {
                Dsettings._renderGrid = true;
        }
        }

        bool IsEnabled(const std::string DOption) { //RG = RenderGrid,
            if(DOption == "RG") {
                return Dsettings._renderGrid;
            }
            return false;
        }
};