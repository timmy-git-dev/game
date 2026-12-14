#include <comon/WorldRenderer.hh>

#include <glad/gl.h>

#include <algorithm>
#include <stdexcept>

void WorldRenderer::Initialize(unsigned int shaderProgram) {
    shaderProgram_ = shaderProgram;
    colorLocation_ = glGetUniformLocation(shaderProgram_, "uColor");
    positionLocation_ = glGetUniformLocation(shaderProgram_, "uPosition");
    scaleLocation_ = glGetUniformLocation(shaderProgram_, "uScale");
    viewScaleLocation_ = glGetUniformLocation(shaderProgram_, "uViewScale");
    viewOffsetLocation_ = glGetUniformLocation(shaderProgram_, "uViewOffset");
    if (colorLocation_ < 0 || positionLocation_ < 0 || scaleLocation_ < 0 ||
        viewScaleLocation_ < 0 || viewOffsetLocation_ < 0) {
        throw std::runtime_error("World shader is missing a required uniform");
    }

    constexpr float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.5f,  0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f,
    };

    glGenVertexArrays(1, &vertexArray_);
    glBindVertexArray(vertexArray_);

    glGenBuffers(1, &vertexBuffer_);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

float WorldRenderer::Render(const WorldData& world) {
    if (shaderProgram_ == 0 || vertexArray_ == 0 || world.maxX <= 0 || world.maxY <= 0) {
        return 1.0f;
    }

    constexpr float tileSize = 0.4f;
    const float worldWidth = world.maxX * tileSize;
    const float worldHeight = world.maxY * tileSize;
    const float viewScale = 2.0f / std::max(worldWidth, worldHeight);

    glUseProgram(shaderProgram_);
    glUniform1f(viewScaleLocation_, viewScale);
    glUniform2f(viewOffsetLocation_, 0.0f, -1.0f + worldHeight * viewScale * 0.5f);
    glBindVertexArray(vertexArray_);
    glUniform1f(scaleLocation_, tileSize);

    const int rowCount = std::min(world.maxY, static_cast<int>(world.data.size()));
    for (int y = 0; y < rowCount; ++y) {
        const auto& row = world.data[static_cast<std::size_t>(y)];
        const int columnCount = std::min(world.maxX, static_cast<int>(row.size()));
        for (int x = 0; x < columnCount; ++x) {
            if (row[static_cast<std::size_t>(x)] != GRASS) {
                continue;
            }

            const float posX = (x - (world.maxX - 1) / 2.0f) * tileSize;
            const float posY = (y - (world.maxY - 1) / 2.0f) * tileSize;
            glUniform3f(colorLocation_, 0.0f, 1.0f, 0.0f);
            glUniform2f(positionLocation_, posX, posY);
            glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        }
    }

    glBindVertexArray(0);
    return viewScale;
}

void WorldRenderer::Shutdown() {
    if (vertexBuffer_ != 0) {
        glDeleteBuffers(1, &vertexBuffer_);
        vertexBuffer_ = 0;
    }
    if (vertexArray_ != 0) {
        glDeleteVertexArrays(1, &vertexArray_);
        vertexArray_ = 0;
    }
    shaderProgram_ = 0;
    viewScaleLocation_ = -1;
    viewOffsetLocation_ = -1;
}
