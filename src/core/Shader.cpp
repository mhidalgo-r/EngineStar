#include "Shader.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

namespace ES {

Shader::~Shader()
{
    if (m_programID) glDeleteProgram(m_programID);
}

// ─────────────────────────────────────────────
// load — compila y linkea vertex + fragment
// ─────────────────────────────────────────────
bool Shader::load(const std::string& vertPath, const std::string& fragPath)
{
    std::string vertSrc = readFile(vertPath);
    std::string fragSrc = readFile(fragPath);

    if (vertSrc.empty() || fragSrc.empty()) {
        std::cerr << "[Shader] Error leyendo archivos\n";
        return false;
    }

    GLuint vert = compileShader(vertSrc, GL_VERTEX_SHADER);
    GLuint frag = compileShader(fragSrc, GL_FRAGMENT_SHADER);

    if (!vert || !frag) return false;

    m_programID = glCreateProgram();
    glAttachShader(m_programID, vert);
    glAttachShader(m_programID, frag);
    glLinkProgram(m_programID);

    // Verificar linking
    GLint success;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &success);
    if (!success) {
        char log[512];
        glGetProgramInfoLog(m_programID, 512, nullptr, log);
        std::cerr << "[Shader] Link error: " << log << "\n";
        return false;
    }

    // Ya linkeados, los shaders individuales no se necesitan
    glDeleteShader(vert);
    glDeleteShader(frag);

    std::cout << "[Shader] Cargado OK (ID=" << m_programID << ")\n";
    return true;
}

// ─────────────────────────────────────────────
// bind / unbind
// ─────────────────────────────────────────────
void Shader::bind()   const { glUseProgram(m_programID); }
void Shader::unbind() const { glUseProgram(0); }

// ─────────────────────────────────────────────
// Uniforms
// ─────────────────────────────────────────────
void Shader::setMat4(const std::string& name, const glm::mat4& mat) const
{
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) const
{
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    glUniform3f(loc, vec.x, vec.y, vec.z);
}

void Shader::setFloat(const std::string& name, float value) const
{
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    glUniform1f(loc, value);
}

void Shader::setInt(const std::string& name, int value) const
{
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    glUniform1i(loc, value);
}

// ─────────────────────────────────────────────
// compileShader
// ─────────────────────────────────────────────
GLuint Shader::compileShader(const std::string& source, GLenum type)
{
    GLuint id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    GLint success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512];
        glGetShaderInfoLog(id, 512, nullptr, log);
        std::cerr << "[Shader] Compile error ("
                  << (type == GL_VERTEX_SHADER ? "VERT" : "FRAG")
                  << "): " << log << "\n";
        glDeleteShader(id);
        return 0;
    }
    return id;
}

// ─────────────────────────────────────────────
// readFile
// ─────────────────────────────────────────────
std::string Shader::readFile(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[Shader] No se puede abrir: " << path << "\n";
        return "";
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

} // namespace ES