#include "Application.hpp"
#include <iostream>
#include <string>

namespace ES {

// ─────────────────────────────────────────────
// Constructor / Destructor
// ─────────────────────────────────────────────

Application::Application(const std::string& title, int width, int height)
    : m_title(title), m_width(width), m_height(height)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "[ES] Error SDL_Init: " << SDL_GetError() << "\n";
        return;
    }

    m_window = SDL_CreateWindow(
        m_title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        m_width,
        m_height,
        SDL_WINDOW_SHOWN
    );

    if (!m_window) {
        std::cerr << "[ES] Error SDL_CreateWindow: " << SDL_GetError() << "\n";
        return;
    }

    m_running = true;
    std::cout << "[ES] Application iniciada: " << m_title
              << " (" << m_width << "x" << m_height << ")\n";
}

Application::~Application()
{
    if (m_window) SDL_DestroyWindow(m_window);
    SDL_Quit();
    std::cout << "[ES] Application cerrada.\n";
}

// ─────────────────────────────────────────────
// Run — game loop profesional
//
// Patrón: fixed timestep update + free render
//   - Update corre a pasos fijos (16ms → 62.5 Hz)
//   - Render corre tan rápido como el hardware permita
//   - deltaTime real se usa para FPS counter
// ─────────────────────────────────────────────

void Application::run()
{
    // Constantes del loop
    const float FIXED_TIMESTEP = 1.0f / 62.5f; // ~16ms por update
    float       accumulator    = 0.0f;

    // Arrancamos el timer
    m_lastTime = SDL_GetPerformanceCounter();

    while (m_running) {

        // ── 1. Calcular delta time real ──────────────────
        uint64_t now     = SDL_GetPerformanceCounter();
        uint64_t freq    = SDL_GetPerformanceFrequency();
        m_deltaTime      = static_cast<float>(now - m_lastTime) / static_cast<float>(freq);
        m_lastTime       = now;

        // Clamp: si el frame tardó >250ms (debugger, lag) no espiralar
        if (m_deltaTime > 0.25f) m_deltaTime = 0.25f;

        // ── 2. Eventos ───────────────────────────────────
        processEvents();

        // ── 3. Update a timestep fijo ────────────────────
        accumulator += m_deltaTime;
        while (accumulator >= FIXED_TIMESTEP) {
            update(FIXED_TIMESTEP);
            accumulator -= FIXED_TIMESTEP;
        }

        // ── 4. Render ────────────────────────────────────
        render();

        // ── 5. FPS counter ───────────────────────────────
        m_frameCount++;
        m_fpsTimer += m_deltaTime;
        if (m_fpsTimer >= 1.0f) {
            m_fps        = static_cast<float>(m_frameCount) / m_fpsTimer;
            m_frameCount = 0;
            m_fpsTimer   = 0.0f;

            // Mostrar FPS en título de ventana
            std::string title = m_title + "  |  FPS: " + std::to_string(static_cast<int>(m_fps));
            SDL_SetWindowTitle(m_window, title.c_str());
        }
    }
}

// ─────────────────────────────────────────────
// processEvents
// ─────────────────────────────────────────────

void Application::processEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                quit();
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    quit();
                break;
            default:
                break;
        }
    }
}

// ─────────────────────────────────────────────
// update — lógica del juego (timestep fijo)
// ─────────────────────────────────────────────

void Application::update(float deltaTime)
{
    // Por ahora vacío — aquí vivirán física, ECS, etc.
    (void)deltaTime;
}

// ─────────────────────────────────────────────
// render — dibujado (tan rápido como sea posible)
// ─────────────────────────────────────────────

void Application::render()
{
    // Por ahora vacío — aquí vendrá OpenGL / Metal
    // SDL_RenderPresent() cuando tengamos renderer
    SDL_Delay(16);
}

// ─────────────────────────────────────────────
// quit
// ─────────────────────────────────────────────

void Application::quit()
{
    m_running = false;
}

} // namespace ES