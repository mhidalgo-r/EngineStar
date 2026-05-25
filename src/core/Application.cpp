#include "Application.hpp"
#include "InputManager.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

namespace ES
{

    Application::Application(const std::string &title, int width, int height)
        : m_title(title), m_width(width), m_height(height)
    {
        if (SDL_Init(SDL_INIT_VIDEO) != 0)
        {
            std::cerr << "[ES] Error SDL_Init: " << SDL_GetError() << "\n";
            return;
        }

        m_window = SDL_CreateWindow(
            m_title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            m_width,
            m_height,
            SDL_WINDOW_SHOWN);

        if (!m_window)
        {
            std::cerr << "[ES] Error SDL_CreateWindow: " << SDL_GetError() << "\n";
            return;
        }

        // Activar mouse capture para modo FPS
        InputManager::get().setMouseCapture(true);

        m_running = true;
        std::cout << "[ES] Application iniciada: " << m_title
                  << " (" << m_width << "x" << m_height << ")\n";
        std::cout << "[ES] Mouse capturado — ESC para salir\n";
    }

    Application::~Application()
    {
        if (m_window)
            SDL_DestroyWindow(m_window);
        SDL_Quit();
        std::cout << "[ES] Application cerrada.\n";
    }

    void Application::run()
    {
        const float FIXED_TIMESTEP = 1.0f / 62.5f;
        float accumulator = 0.0f;

        m_lastTime = SDL_GetPerformanceCounter();

        while (m_running)
        {

            // ── 1. Delta time ────────────────────────────────
            uint64_t now = SDL_GetPerformanceCounter();
            uint64_t freq = SDL_GetPerformanceFrequency();
            m_deltaTime = static_cast<float>(now - m_lastTime) / static_cast<float>(freq);
            m_lastTime = now;
            if (m_deltaTime > 0.25f)
                m_deltaTime = 0.25f;

            // ── 2. Input: comenzar frame ANTES de eventos ────
            InputManager::get().beginFrame();

            // ── 3. Eventos ───────────────────────────────────
            processEvents();

            // ── 4. Update fixed timestep ─────────────────────
            accumulator += m_deltaTime;
            while (accumulator >= FIXED_TIMESTEP)
            {
                update(FIXED_TIMESTEP);
                accumulator -= FIXED_TIMESTEP;
            }

            // ── 5. Render ────────────────────────────────────
            render();

            // ── 6. FPS counter ───────────────────────────────
            m_frameCount++;
            m_fpsTimer += m_deltaTime;
            if (m_fpsTimer >= 1.0f)
            {
                m_fps = static_cast<float>(m_frameCount) / m_fpsTimer;
                m_frameCount = 0;
                m_fpsTimer = 0.0f;

                auto pos = m_camera.getPosition();
                std::ostringstream oss;
                oss << m_title
                    << "  |  FPS: " << static_cast<int>(m_fps)
                    << "  |  Pos: ("
                    << std::fixed << std::setprecision(1)
                    << pos.x << ", " << pos.y << ", " << pos.z << ")";
                SDL_SetWindowTitle(m_window, oss.str().c_str());
                
            }
        }
    }

    void Application::processEvents()
    {
        auto &input = InputManager::get();

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {

            // Pasar TODOS los eventos al InputManager
            input.processEvent(event);

            switch (event.type)
            {
            case SDL_QUIT:
                quit();
                break;
            default:
                break;
            }
        }

        // ESC cierra — usando isKeyPressed (solo 1 frame)
        if (input.isKeyPressed(SDLK_ESCAPE))
            quit();

        // DEBUG: F — imprimir mouse delta en consola
        if (input.isKeyPressed(SDLK_f))
        {
            std::cout << "[INPUT] Mouse delta: ("
                      << input.getMouseDeltaX() << ", "
                      << input.getMouseDeltaY() << ")\n";
        }
    }

    void Application::update(float deltaTime)
    {

        m_camera.update(deltaTime);
    }

    void Application::render()
    {
        SDL_Delay(16);
    }

    void Application::quit()
    {
        m_running = false;
    }

} // namespace ES