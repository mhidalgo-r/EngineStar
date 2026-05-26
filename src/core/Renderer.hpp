#pragma once

#include <SDL2/SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Shader.hpp"
#include "Camera.hpp"

struct SDL_Window;

namespace ES {

class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    // Inicializar OpenGL context + GLEW
    bool init(SDL_Window* window, int width, int height);
    void shutdown();

    // Frame
    void beginFrame();                        // clear
    void endFrame();                          // swap buffers

    // Dibujar un cubo en position con scale
    void drawCube(const glm::vec3& position,
                  const glm::vec3& scale,
                  const glm::vec3& color,
                  const Camera& camera);

private:
    void setupCubeMesh();

    SDL_GLContext m_glContext = nullptr;
    SDL_Window*   m_window   = nullptr;

    int m_width  = 0;
    int m_height = 0;

    // Shader básico
    Shader m_shader;

    // Cubo VAO/VBO
    GLuint m_cubeVAO = 0;
    GLuint m_cubeVBO = 0;
    GLuint m_cubeEBO = 0;
};

} // namespace ES