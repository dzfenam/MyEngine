#include "renderer.h"
#include "shaders.h"
#include "resourceManager.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace Engine {

    Renderer2D::Renderer2D(const Window& window) {
        const char* vertexShaderSource = R"(
            #version 330 core
            layout (location = 0) in vec2 aPos;
            layout (location = 1) in vec2 aTexCoord;

            out vec2 TexCoord;

            uniform mat4 model;
            uniform mat4 projection;
            uniform vec2 uvOffset;
            uniform vec2 uvScale;

            void main() {
                gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
                TexCoord = aTexCoord * uvScale + uvOffset;
            }
        )";

        const char* fragmentShaderSource = R"(
            #version 330 core
            in vec2 TexCoord;
            out vec4 FragColor;

            uniform sampler2D textureSampler;
            uniform bool useColorKey;
            uniform vec3 colorKey;
            uniform vec4 tint;

            void main() {
                vec4 texColor = texture(textureSampler, TexCoord);

                if (useColorKey && distance(texColor.rgb, colorKey) < 0.05) {
                    discard;
                }

                FragColor = vec4(mix(texColor.rgb, tint.rgb, tint.a), texColor.a); 
            }
        )";

        ShaderProgram = ResourceManager::LoadShader("sprite", vertexShaderSource, fragmentShaderSource)->GetID();

        modelLocation = glGetUniformLocation(ShaderProgram, "model");
        projectionLocation = glGetUniformLocation(ShaderProgram, "projection");
        uvOffsetLocation = glGetUniformLocation(ShaderProgram, "uvOffset");
        uvScaleLocation = glGetUniformLocation(ShaderProgram, "uvScale");
        useColorKeyLocation = glGetUniformLocation(ShaderProgram, "useColorKey");
        colorKeyLocation = glGetUniformLocation(ShaderProgram, "colorKey");
        tintLocation = glGetUniformLocation(ShaderProgram, "tint");

        glUseProgram(ShaderProgram);
        glUniform1i(glGetUniformLocation(ShaderProgram, "textureSampler"), 0);

        glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(window.width), static_cast<float>(window.height), 0.0f, -1.0f, 1.0f);
        glUniformMatrix4fv(projectionLocation, 1, GL_FALSE, glm::value_ptr(projection));

        const float vertices[] = {
            -0.5f, -0.5f,   0.0f, 0.0f,
             0.5f, -0.5f,   1.0f, 0.0f,
             0.5f,  0.5f,   1.0f, 1.0f,

             0.5f,  0.5f,   1.0f, 1.0f,
            -0.5f,  0.5f,   0.0f, 1.0f,
            -0.5f, -0.5f,   0.0f, 0.0f
        };

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


        const char* debugVertexSource = R"(
            #version 330 core
            layout (location = 0) in vec2 aPos;
            uniform mat4 projection;
            void main() { gl_Position = projection * vec4(aPos, 0.0, 1.0); }
         )";
           
        const char* debugFragmentSource = R"(
            #version 330 core
            out vec4 FragColor;
            uniform vec4 color;
            void main() { FragColor = color; }
        )";

        debugProgram = ResourceManager::LoadShader("debug", debugVertexSource, debugFragmentSource)->GetID();
        debugColorLocation = glGetUniformLocation(debugProgram, "color");

        glUseProgram(debugProgram);
        glUniformMatrix4fv(glGetUniformLocation(debugProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        glGenVertexArrays(1, &debugVAO);
        glGenBuffers(1, &debugVBO);
        glBindVertexArray(debugVAO);
        glBindBuffer(GL_ARRAY_BUFFER, debugVBO);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);
    }

    Renderer2D::~Renderer2D() {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteVertexArrays(1, &debugVAO);
        glDeleteBuffers(1, &debugVBO);

    }

    void Renderer2D::BeginRender() {
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer2D::DrawTexture(Texture* texture, float x, float y, float width, float height, float rotation, float offsetX, float offsetY, Color transparentColor, float uvScaleX, float uvScaleY, Color tintColor, float tintAmount) {
        if (texture == nullptr) return;

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, y, 0.0f));
        model = glm::rotate(model, glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(width, height, 1.0f));

        glUseProgram(ShaderProgram);
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
        glUniform2f(uvOffsetLocation, offsetX, offsetY);
        glUniform2f(uvScaleLocation, uvScaleX, uvScaleY);

        glUniform1i(useColorKeyLocation, transparentColor.active);
        if (transparentColor.active) {
            glUniform3f(colorKeyLocation, transparentColor.r / 255.0f, transparentColor.g / 255.0f, transparentColor.b / 255.0f);
        }

        glUniform4f(tintLocation, tintColor.r / 255.0f, tintColor.g / 255.0f, tintColor.b / 255.0f, tintAmount);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture->GetID());

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

    void Renderer2D::DrawDebugPolygon(const Vec2* points, int count, Color color) {
        if (points == nullptr || count < 2) return;

        std::vector<float> data;
        for (int i = 0; i < count; ++i) {
            data.push_back(points[i].x);
            data.push_back(points[i].y);
        }

        glUseProgram(debugProgram);
        glUniform4f(debugColorLocation, color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 1.0f);

        glBindVertexArray(debugVAO);
        glBindBuffer(GL_ARRAY_BUFFER, debugVBO);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(float)), data.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_LINE_LOOP, 0, count);
        glBindVertexArray(0);
    }

}