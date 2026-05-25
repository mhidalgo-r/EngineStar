#include "Camera.hpp"
#include "InputManager.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

namespace ES {

Camera::Camera(glm::vec3 position, float yaw, float pitch)
    : m_position(position)
    , m_worldUp(0.0f, 1.0f, 0.0f)
    , m_yaw(yaw)
    , m_pitch(pitch)
{
    updateVectors();
}

// ─────────────────────────────────────────────
// update — WASD + mouse look
// ─────────────────────────────────────────────
void Camera::update(float deltaTime)
{
    auto& input = InputManager::get();

    // ── Movimiento WASD ──────────────────────────────
    float velocity = movementSpeed * deltaTime;

    if (input.isKeyDown(SDLK_w)) m_position += m_front   * velocity;
    if (input.isKeyDown(SDLK_s)) m_position -= m_front   * velocity;
    if (input.isKeyDown(SDLK_a)) m_position -= m_right   * velocity;
    if (input.isKeyDown(SDLK_d)) m_position += m_right   * velocity;

    // Subir / bajar (Space / Ctrl)
    if (input.isKeyDown(SDLK_SPACE))      m_position += m_worldUp * velocity;
    if (input.isKeyDown(SDLK_LCTRL))     m_position -= m_worldUp * velocity;

    // ── Mouse look ───────────────────────────────────
    float dx = input.getMouseDeltaX() * mouseSensivity;
    float dy = input.getMouseDeltaY() * mouseSensivity;

    m_yaw   += dx;
    m_pitch -= dy; // invertir Y: mover mouse arriba = mirar arriba

    // Clamp pitch — no voltear la cámara
    if (m_pitch >  89.0f) m_pitch =  89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;

    updateVectors();
}

// ─────────────────────────────────────────────
// getViewMatrix — enviada al shader
// ─────────────────────────────────────────────
glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

// ─────────────────────────────────────────────
// getProjectionMatrix
// ─────────────────────────────────────────────
glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(
        glm::radians(fov),
        aspectRatio,
        nearPlane,
        farPlane
    );
}

// ─────────────────────────────────────────────
// updateVectors — recalcula front/right/up
// desde yaw y pitch actuales
// ─────────────────────────────────────────────
void Camera::updateVectors()
{
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));

    m_front = glm::normalize(front);
    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up    = glm::normalize(glm::cross(m_right, m_front));
}

} // namespace ES