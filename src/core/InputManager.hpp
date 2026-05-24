#pragma once

#include <SDL2/SDL.h>
#include <unordered_map>
#include <cstdint>

namespace ES {

class InputManager {
public:
    // Singleton — solo una instancia
    static InputManager& get() {
        static InputManager instance;
        return instance;
    }

    // Llamar UNA vez por frame, antes de processEvents
    void beginFrame();

    // Llamar desde Application::processEvents por cada SDL_Event
    void processEvent(const SDL_Event& event);

    // ── Teclado ──────────────────────────────────────
    bool isKeyDown    (SDL_Keycode key) const; // held este frame
    bool isKeyPressed (SDL_Keycode key) const; // solo el frame que bajó
    bool isKeyReleased(SDL_Keycode key) const; // solo el frame que subió

    // ── Mouse botones ────────────────────────────────
    bool isMouseDown    (uint8_t button) const; // SDL_BUTTON_LEFT/RIGHT/MIDDLE
    bool isMousePressed (uint8_t button) const;
    bool isMouseReleased(uint8_t button) const;

    // ── Mouse movimiento ─────────────────────────────
    float getMouseDeltaX() const { return m_mouseDeltaX; }
    float getMouseDeltaY() const { return m_mouseDeltaY; }
    int   getMouseX()      const { return m_mouseX; }
    int   getMouseY()      const { return m_mouseY; }

    // ── Captura de cursor (FPS mode) ─────────────────
    void setMouseCapture(bool captured);
    bool isMouseCaptured() const { return m_mouseCaptured; }

private:
    InputManager() = default;

    // Teclado: estado actual y anterior
    std::unordered_map<SDL_Keycode, bool> m_keyCurrent;
    std::unordered_map<SDL_Keycode, bool> m_keyPrevious;

    // Mouse botones: estado actual y anterior
    std::unordered_map<uint8_t, bool> m_mouseCurrent;
    std::unordered_map<uint8_t, bool> m_mousePrevious;

    // Mouse posición y delta
    int   m_mouseX      = 0;
    int   m_mouseY      = 0;
    float m_mouseDeltaX = 0.0f;
    float m_mouseDeltaY = 0.0f;

    bool  m_mouseCaptured = false;
};

} // namespace ES