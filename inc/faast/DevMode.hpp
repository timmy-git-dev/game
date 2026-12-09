#pragma once

#include <iostream>
#include <string>

class Dev {
private:
    bool DevModeEnabled = false;
    bool UltraDevModeEnabled = false;
    bool TerminalActivatet = false;
    double Version = 0.5;

public:
    template <typename T>
    void onlyInfo(const T& value) {
        if (TerminalActivatet && !DevModeEnabled && !UltraDevModeEnabled) {
            std::clog << "\033[36m[Info] " << value << "\033[0m\n";
        }
    }

    template <typename T>
    void info(const T& value) {
        if (TerminalActivatet) {
            std::clog << "\033[36m[Info] " << value << "\033[32m\n";
        }
    }

    //activate the devmodes
    template <typename T>
    void activateDevMode(const T& boolValue) {
        if (boolValue) {
            DevModeEnabled = true;
            // std::clog << "\033[36m[Info] activated Dev Mode\n";
        }
    }

    template <typename T>
    void activateTerminal(const T& boolValue) {
        if (boolValue) {
            TerminalActivatet = true;
            // std::clog << "\033[36m[Info] activated Terminal Mode\n";
        }
    }

    template <typename T>
    void activateUltraDebugMode(const T& boolValue) {
        if (boolValue) {
            UltraDevModeEnabled = true;
            // std::clog << "\033[36m[Info] activated Terminal Mode\n";
        }
    }

    void DevModeTest() {
        if (DevModeEnabled)
            std::cout << "[Debug] Dev Mode active!\nVersion: " << Version << "\n";
        else
            std::cout << "[Debug] Dev Mode inactive!\n";
    }

    template<typename T>
    void Debug(const T& value) {
        if (DevModeEnabled)
            std::clog << "\033[32m[Debug] " << value << "\033[0m\n";
    }

    template<typename T>
    void Warning(const T& value) {
        if (DevModeEnabled)
            std::clog << "\033[33m[Warning] " << value << "\033[0m\n";
    }

    template<typename T>
    void Error(const T& value) {
        std::cerr << "\033[31m[Error] " << value << "\033[0m\n";
    }

    template<typename T>
    void UltraDebug(const T& value) {
        if (UltraDevModeEnabled)
            std::clog << "\033[36m[UltraDebug] " << value << "\033[0m\n";
    }
};
