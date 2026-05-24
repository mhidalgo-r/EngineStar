#include "InputManager.hpp"

namespace ES {

// ─────────────────────────────────────────────
// beginFrame — llamar ANTES de SDL_PollEvent
// Copia estado actual → anterior, limpia deltas
// ─────────────────────────────────────────────
void InputManager::beginFrame()
{
    // Estado anterior = estado actual del frame pasado
    m_keyPrevious   = m_keyCurrent;
    m_mousePrevious = m_mouseCurrent;

    // Delta se acumula en processEvent, resetear aquí
    m_mouseDeltaX = 0.0f;
    m_mouseDeltaY = 0.0f;
}

// ─────────────────────────────────────────────
// processEvent — llamar por cada SDL_Event
// ─────────────────────────────────────────────
void InputManager::processEvent(const SDL_Event& event)
{
    switch (event.type) {

        case SDL_KEYDOWN:
            m_keyCurrent[event.key.keysym.sym] = true;
            break;

        case SDL_KEYUP:
            m_keyCurrent[event.key.keysym.sym] = false;
            break;

        case SDL_MOUSEBUTTONDOWN:
            m_mouseCurrent[event.button.button] = true;
            break;

        case SDL_MOUSEBUTTONUP:
            m_mouseCurrent[event.button.button] = false;
            break;

        case SDL_MOUSEMOTION:
            m_mouseX       = event.motion.x;
            m_mouseY       = event.motion.y;
            // xrel/yrel es el delta real desde SDL — perfecto para FPS
            m_mouseDeltaX += static_cast<float>(event.motion.xrel);
            m_mouseDeltaY += static_cast<float>(event.motion.yrel);
            break;

        default:
            break;
    }
}

// ─────────────────────────────────────────────
// Teclado queries
// ─────────────────────────────────────────────
bool InputManager::isKeyDown(SDL_Keycode key) const
{
    auto it = m_keyCurrent.find(key);
    return it != m_keyCurrent.end() && it->second;
}

bool InputManager::isKeyPressed(SDL_Keycode key) const
{
    // Bajó este frame (current=true, previous=false)
    auto cur  = m_keyCurrent.find(key);
    auto prev = m_keyPrevious.find(key);
    bool curDown  = cur  != m_keyCurrent.end()  && cur->second;
    bool prevDown = prev != m_keyPrevious.end() && prev->second;
    return curDown && !prevDown;
}

bool InputManager::isKeyReleased(SDL_Keycode key) const
{
    // Subió este frame (current=false, previous=true)
    auto cur  = m_keyCurrent.find(key);
    auto prev = m_keyPrevious.find(key);
    bool curDown  = cur  != m_keyCurrent.end()  && cur->second;
    bool prevDown = prev != m_keyPrevious.end() && prev->second;
    return !curDown && prevDown;
}

// ─────────────────────────────────────────────
// Mouse button queries
// ─────────────────────────────────────────────
bool InputManager::isMouseDown(uint8_t button) const
{
    auto it = m_mouseCurrent.find(button);
    return it != m_mouseCurrent.end() && it->second;
}

bool InputManager::isMousePressed(uint8_t button) const
{
    auto cur  = m_mouseCurrent.find(button);
    auto prev = m_mousePrevious.find(button);
    bool curDown  = cur  != m_mouseCurrent.end()  && cur->second;
    bool prevDown = prev != m_mousePrevious.end() && prev->second;
    return curDown && !prevDown;
}

bool InputManager::isMouseReleased(uint8_t button) const
{
    auto cur  = m_mouseCurrent.find(button);
    auto prev = m_mousePrevious.find(button);
    bool curDown  = cur  != m_mouseCurrent.end()  && cur->second;
    bool prevDown = prev != m_mousePrevious.end() && prev->second;
    return !curDown && prevDown;
}

// ─────────────────────────────────────────────
// Mouse capture — modo FPS
// ─────────────────────────────────────────────
void InputManager::setMouseCapture(bool captured)
{
    m_mouseCaptured = captured;
    SDL_SetRelativeMouseMode(captured ? SDL_TRUE : SDL_FALSE);
}

} // namespace ES