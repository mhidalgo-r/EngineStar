#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

namespace ES {

class Shader {
public:
    Shader() = default;
    ~Shader();

    // Cargar desde archivos .vert y .frag
    bool load(const std::string& vertPath, const std::string& fragPath);

    void bind()   const;
    void unbind() const;

    // Uniforms
    void setMat4 (const std::string& name, const glm::mat4& mat)   const;
    void setVec3 (const std::string& name, const glm::vec3& vec)   const;
    void setFloat(const std::string& name, float value)             const;
    void setInt  (const std::string& name, int value)               const;

    GLuint getID() const { return m_programID; }

private:
    GLuint compileShader(const std::string& source, GLenum type);
    std::string readFile(const std::string& path);

    GLuint m_programID = 0;
};

} // namespace ES