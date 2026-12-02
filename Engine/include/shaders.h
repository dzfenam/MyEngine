#pragma once
#include <string>

namespace Engine {

    class Shader {
    public:
        Shader(const std::string& vertexSource, const std::string& fragmentSource);
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        unsigned int GetID() const { return ID; }

    private:
        void CheckErrors(unsigned int object, bool isProgram, const char* name);
        unsigned int ID = 0;
    };
}