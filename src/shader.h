#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <string>

class Shader
{
public:
    GLuint ID;

    Shader(const char* vertexPath, const char* fragmentPath);
    void use();
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setFloat3(const std::string& name, float v1, float v2, float v3) const;
    void setMatrix4f(const std::string& name, const glm::mat4& matrix) const;
};
