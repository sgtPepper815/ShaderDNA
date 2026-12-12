#pragma once
#include "Genome.h"
#include "GUI.h"
#include "ShaderLoader.h"
#include "Shaders.h"

#include <array>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>

using QuadVertices = std::array<float, 12>;

class Renderer
{
public:
    void init();
    void run();
    void cleanup();

    static void processInput(GLFWwindow* window, int key, int scancode, int action, int mods);

    QuadVertices createScreenQuad(int size);

    unsigned int VBO = 0, VAO = 0, EBO = 0;

private:
    GLFWwindow* mWindow = nullptr;
    std::unique_ptr<GUI> gui = nullptr;

    ShaderProgram shader;
    Evolution evolution;
    Framebuffers framebuffers;

    std::array<float, 3> background = {0.12f, 0.18f, 0.25f};

    void setupShaderAndGeometry();
    static void createFramebuffer(Framebuffer& target);
    static void deleteFramebuffer(Framebuffer& target);
};
