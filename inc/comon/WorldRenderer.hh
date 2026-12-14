#pragma once

#include <comon/GameLogic.hh>

class WorldRenderer {
public:
    void Initialize(unsigned int shaderProgram);
    float Render(const WorldData& world);
    void Shutdown();

private:
    unsigned int shaderProgram_ = 0;
    unsigned int vertexArray_ = 0;
    unsigned int vertexBuffer_ = 0;
    int colorLocation_ = -1;
    int positionLocation_ = -1;
    int scaleLocation_ = -1;
    int viewScaleLocation_ = -1;
    int viewOffsetLocation_ = -1;
};
