#pragma once

#include "Camera.hpp"
#include <SDL2/SDL.h>
#include <string>
#include <cstdint>
#include "Renderer.hpp"

namespace ES {

class Application {
public:
    Application(const std::string& title, int width, int height);
    ~Application();

    // No copies — el engine es único
    Application(const Application&)            = delete;
    Application& operator=(const Application&) = delete;

    void run();   // inicia el game loop
    void quit();  // señala que debe cerrarse

private:
    void processEvents();
    void update(float deltaTime);
    void render();

    // Ventana y estado
    SDL_Window*  m_window   = nullptr;
    bool         m_running  = false;

    // Timing
    uint64_t     m_lastTime = 0;
    float        m_deltaTime = 0.0f;

    // FPS
    uint32_t     m_frameCount = 0;
    float        m_fpsTimer   = 0.0f;
    float        m_fps        = 0.0f;

    // Config
    std::string  m_title;
    int          m_width;
    int          m_height;

    Camera m_camera { glm::vec3(0.0f, 1.7f, 3.0f) };
    Renderer m_renderer;
};

} // namespace ES