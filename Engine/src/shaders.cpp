#include "shaders.h"
#include <glad/glad.h>
#include <iostream>

namespace Engine {
    void Shader::CheckErrors(unsigned int object, bool isProgram, const char* name) {
        GLint success = 0;
        char log[512];

        if (isProgram) {
            glGetProgramiv(object, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(object, 512, nullptr, log);
                std::cout << name << " error: " << log << std::endl;
            }
        }
        else {
            glGetShaderiv(object, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(object, 512, nullptr, log);
                std::cout << name << " error: " << log << std::endl;
            }
        }
    }

    Shader::Shader(const std::string& vertexSource, const std::string& fragmentSource) {
        const char* vertexCode = vertexSource.c_str();
        const char* fragmentCode = fragmentSource.c_str();

        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertexCode, nullptr);
        glCompileShader(vertexShader);
        CheckErrors(vertexShader, false, "Vertex shader");

        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragmentCode, nullptr);
        glCompileShader(fragmentShader);
        CheckErrors(fragmentShader, false, "Fragment shader");

        ID = glCreateProgram();
        glAttachShader(ID, vertexShader);
        glAttachShader(ID, fragmentShader);
        glLinkProgram(ID);
        CheckErrors(ID, true, "Shader program");

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    Shader::~Shader() {
        if (ID != 0) {
            glDeleteProgram(ID);
        }
    }
}