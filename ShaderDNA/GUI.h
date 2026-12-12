#pragma once
#include "Framebuffer.h"
#include "Genome.h"
#include "Shaders.h"

#include <array>
#include <filesystem>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui_internal.h>
#include <iostream>

class GUI
{
public:
    GUI(GLFWwindow* window);
    ~GUI();

    void beginFrame();

    // returns true if the user requested a new generation
    static bool Draw(std::array<float, 3>& bg, Evolution& evolution, const ShaderProgram& shader,
                     Framebuffers& framebuffers, GLuint VAO);
    void Render();

private:
    static bool DrawAttributeWindow(std::array<float, 3>& bg, Evolution& evolution);
    static void DrawMainViewport(const std::array<float, 3>& bg, Evolution& evolution, const ShaderProgram& shader,
                                 Framebuffer& target, GLuint VAO);
    static void DrawSecondViewport(const std::array<float, 3>& bg, Evolution& evolution, const ShaderProgram& shader,
                                   std::array<Framebuffer, POPULATION_SIZE>& targets, GLuint VAO);

    // renders the DNA into the target and shows it in the remaining space of the current window
    // a click on the image toggles the selection
    static void DrawShaderImage(const std::array<float, 3>& bg, const DNA& dna, bool& selected,
                                const ShaderProgram& shader, Framebuffer& target, GLuint VAO);

    void setupTheme();
    void loadFont();

    static void DrawOffspringAttributes(Evolution& evolution);
};
