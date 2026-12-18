#pragma once

#include <faast/DevMode.hpp>
#include <initializer_list>
#include <stdexcept>

enum class DebugOptions {
    renderGrid
};

class GameDebug {
    private:
        struct DebugP {
            bool _renderGrid = false;
        };

        DebugP Dsettings;

    public:

        void Enable(std::initializer_list<DebugOptions> options) {
            for (DebugOptions option : options) {
                switch (option) {
                    case DebugOptions::renderGrid:
                        Dsettings._renderGrid = true;
                        break;
            }
        }

        bool IsEnabled(DebugOptions option) {
            switch (option) {
                case DebugOptions::RenderGrid:
                    return Dsettings._renderGrid;

                case DebugOptions::ShowFPS:
                    return Dsettings._showFPS;

                case DebugOptions::Hitboxes:
                    return Dsettings._hitboxes;
            }

            return false;
        }
    }
};