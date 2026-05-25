#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace ES {

class Camera {
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f),
           float yaw   = -90.0f,
           float pitch =   0.0f);

    // Llamar desde Application::update
    void update(float deltaTime);

    // Matrices para el renderer
    glm::mat4 getViewMatrix()       const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;

    // Getters
    glm::vec3 getPosition() const { return m_position; }
    glm::vec3 getFront()    const { return m_front; }

    // Config
    float movementSpeed  = 5.0f;   // unidades por segundo
    float mouseSensivity = 0.1f;   // grados por pixel
    float fov            = 45.0f;  // field of view
    float nearPlane      = 0.1f;
    float farPlane       = 1000.0f;

private:
    void updateVectors(); // recalcula front/right/up

    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldUp;

    float m_yaw;    // rotación horizontal
    float m_pitch;  // rotación vertical
};

} // namespace ES