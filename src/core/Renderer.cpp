#include "Renderer.hpp"
#include <SDL2/SDL.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

namespace ES {

// ─────────────────────────────────────────────
// Cubo: 8 vértices, 36 índices
// ─────────────────────────────────────────────
// Vértices con normales — 6 floats por vértice (pos + normal)
static const float CUBE_VERTICES[] = {
    // pos               // normal
    -0.5f,-0.5f,-0.5f,   0.0f, 0.0f,-1.0f,
     0.5f,-0.5f,-0.5f,   0.0f, 0.0f,-1.0f,
     0.5f, 0.5f,-0.5f,   0.0f, 0.0f,-1.0f,
    -0.5f, 0.5f,-0.5f,   0.0f, 0.0f,-1.0f,

    -0.5f,-0.5f, 0.5f,   0.0f, 0.0f, 1.0f,
     0.5f,-0.5f, 0.5f,   0.0f, 0.0f, 1.0f,
     0.5f, 0.5f, 0.5f,   0.0f, 0.0f, 1.0f,
    -0.5f, 0.5f, 0.5f,   0.0f, 0.0f, 1.0f,

    -0.5f, 0.5f, 0.5f,  -1.0f, 0.0f, 0.0f,
    -0.5f, 0.5f,-0.5f,  -1.0f, 0.0f, 0.0f,
    -0.5f,-0.5f,-0.5f,  -1.0f, 0.0f, 0.0f,
    -0.5f,-0.5f, 0.5f,  -1.0f, 0.0f, 0.0f,

     0.5f, 0.5f, 0.5f,   1.0f, 0.0f, 0.0f,
     0.5f, 0.5f,-0.5f,   1.0f, 0.0f, 0.0f,
     0.5f,-0.5f,-0.5f,   1.0f, 0.0f, 0.0f,
     0.5f,-0.5f, 0.5f,   1.0f, 0.0f, 0.0f,

    -0.5f,-0.5f,-0.5f,   0.0f,-1.0f, 0.0f,
     0.5f,-0.5f,-0.5f,   0.0f,-1.0f, 0.0f,
     0.5f,-0.5f, 0.5f,   0.0f,-1.0f, 0.0f,
    -0.5f,-0.5f, 0.5f,   0.0f,-1.0f, 0.0f,

    -0.5f, 0.5f,-0.5f,   0.0f, 1.0f, 0.0f,
     0.5f, 0.5f,-0.5f,   0.0f, 1.0f, 0.0f,
     0.5f, 0.5f, 0.5f,   0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f,   0.0f, 1.0f, 0.0f,
};

static const uint32_t CUBE_INDICES[] = {
     0, 1, 2,  2, 3, 0,
     4, 5, 6,  6, 7, 4,
     8, 9,10, 10,11, 8,
    12,13,14, 14,15,12,
    16,17,18, 18,19,16,
    20,21,22, 22,23,20,
};

// ─────────────────────────────────────────────
// Destructor
// ─────────────────────────────────────────────
Renderer::~Renderer()
{
    shutdown();
}

// ─────────────────────────────────────────────
// init
// ─────────────────────────────────────────────
bool Renderer::init(SDL_Window* window, int width, int height)
{
    m_window = window;
    m_width  = width;
    m_height = height;

    // OpenGL 3.3 Core
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    m_glContext = SDL_GL_CreateContext(window);
    if (!m_glContext) {
        std::cerr << "[Renderer] Error creando GL context: " << SDL_GetError() << "\n";
        return false;
    }

    // GLEW
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "[Renderer] Error GLEW: " << glewGetErrorString(err) << "\n";
        return false;
    }

    // VSync
    SDL_GL_SetSwapInterval(1);

    // Estado OpenGL
    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, width, height);

    std::cout << "[Renderer] OpenGL " << glGetString(GL_VERSION) << "\n";
    std::cout << "[Renderer] GPU: "   << glGetString(GL_RENDERER) << "\n";

    // Cargar shader y mesh
    m_shader.load(
        "../assets/shaders/basic.vert",
        "../assets/shaders/basic.frag"
    );

    setupCubeMesh();

    return true;
}

// ─────────────────────────────────────────────
// shutdown
// ─────────────────────────────────────────────
void Renderer::shutdown()
{
    if (m_cubeVAO) { glDeleteVertexArrays(1, &m_cubeVAO); m_cubeVAO = 0; }
    if (m_cubeVBO) { glDeleteBuffers(1, &m_cubeVBO);      m_cubeVBO = 0; }
    if (m_cubeEBO) { glDeleteBuffers(1, &m_cubeEBO);      m_cubeEBO = 0; }
    if (m_glContext) { SDL_GL_DeleteContext(m_glContext);  m_glContext = nullptr; }
}

// ─────────────────────────────────────────────
// beginFrame — limpiar pantalla
// ─────────────────────────────────────────────
void Renderer::beginFrame()
{
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f); // azul oscuro
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// ─────────────────────────────────────────────
// endFrame — swap buffers
// ─────────────────────────────────────────────
void Renderer::endFrame()
{
    SDL_GL_SwapWindow(m_window);
}

// ─────────────────────────────────────────────
// drawCube
// ─────────────────────────────────────────────
void Renderer::drawCube(const glm::vec3& position,
                         const glm::vec3& scale,
                         const glm::vec3& color,
                         const Camera& camera)
{
    m_shader.bind();

    // Matrices MVP
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, scale);

    float aspect = static_cast<float>(m_width) / static_cast<float>(m_height);

    m_shader.setMat4("uModel",      model);
    m_shader.setMat4("uView",       camera.getViewMatrix());
    m_shader.setMat4("uProjection", camera.getProjectionMatrix(aspect));
    m_shader.setVec3("uLightPos", glm::vec3(2.0f, 4.0f, 2.0f));
    m_shader.setVec3("uViewPos",  camera.getPosition());
    m_shader.setVec3("uColor",      color);

    glBindVertexArray(m_cubeVAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    m_shader.unbind();
}

// ─────────────────────────────────────────────
// setupCubeMesh — VAO/VBO/EBO
// ─────────────────────────────────────────────
void Renderer::setupCubeMesh()
{
    glGenVertexArrays(1, &m_cubeVAO);
    glGenBuffers(1, &m_cubeVBO);
    glGenBuffers(1, &m_cubeEBO);

    glBindVertexArray(m_cubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(CUBE_VERTICES), CUBE_VERTICES, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(CUBE_INDICES), CUBE_INDICES, GL_STATIC_DRAW);

    // Atributo 0: posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo 1: normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    std::cout << "[Renderer] Cubo mesh con normales listo\n";
}

} // namespace ES