

#include "Renderer.h"

#include "Genome.h"

#include <glad/glad.h>
#include <iostream>

#ifdef _WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#include <dwmapi.h>
#include <GLFW/glfw3native.h>
#endif

#include <stdexcept>

constexpr int WINDOW_WIDTH = 1200;
constexpr int WINDOW_HEIGHT = 800;

void Renderer::init()
{
    if (!glfwInit())
    {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    mWindow = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "ShaderDNA", NULL, NULL);
    if (mWindow == NULL)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

#ifdef _WIN32
    BOOL darkMode = TRUE;

    HRESULT result =
        DwmSetWindowAttribute(glfwGetWin32Window(mWindow), DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof(darkMode));

    if (FAILED(result))
        std::cerr << "Could not load dark mode.\n";
#endif
    glfwMakeContextCurrent(mWindow);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        glfwDestroyWindow(mWindow);
        mWindow = nullptr;
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }

    // must be set before the GUI is created: ImGui installs its own key callback
    // and chains to this one, setting it afterwards would disable ImGui's keyboard input
    glfwSetKeyCallback(mWindow, processInput);

    gui = std::make_unique<GUI>(mWindow);

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    glfwSetFramebufferSizeCallback(mWindow,
                                   [](GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); });

    setupShaderAndGeometry();

    createFramebuffer(framebuffers.offspring);
    for (Framebuffer& target : framebuffers.parents)
        createFramebuffer(target);
}

// INIT SHADER AND GEOMETRY
void Renderer::setupShaderAndGeometry()
{
    QuadVertices verticesToDraw = createScreenQuad(10);
    unsigned int indices[] = {0, 1, 2, 0, 3, 1};

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesToDraw), verticesToDraw.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // loads shader.vert and shader.frag
    // throws on failure, handled in main()
    shader.id = ShaderLoader::load("shader");
    shader.resolution = glGetUniformLocation(shader.id, "uResolution");
    shader.time = glGetUniformLocation(shader.id, "uTime");
    shader.frequency = glGetUniformLocation(shader.id, "uFrequency");
    shader.distortion = glGetUniformLocation(shader.id, "uDistortion");
    shader.speed = glGetUniformLocation(shader.id, "uSpeed");
    shader.colorA = glGetUniformLocation(shader.id, "uColorA");
    shader.colorB = glGetUniformLocation(shader.id, "uColorB");

    Genome::startEvolution(evolution, std::random_device{}());
}

void Renderer::run()
{
    while (!glfwWindowShouldClose(mWindow))
    {
        glfwPollEvents();

        // BEGIN IMGUI
        gui->beginFrame();
        if (gui->Draw(background, evolution, shader, framebuffers, VAO))
            Genome::advanceGeneration(evolution); // visible from the next frame on
        // END IMGUI

        // get the current window size (important for resizing)
        int width, height;
        glfwGetFramebufferSize(mWindow, &width, &height);
        glViewport(0, 0, width, height);

        glClearColor(background[0], background[1], background[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // draw imgui
        gui->Render();

        glfwSwapBuffers(mWindow);
    }
}

void Renderer::cleanup()
{
    if (!mWindow)
        return;

    gui.reset();

    glDeleteProgram(shader.id);
    shader = {};

    deleteFramebuffer(framebuffers.offspring);
    for (Framebuffer& target : framebuffers.parents)
        deleteFramebuffer(target);

    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    glfwDestroyWindow(mWindow);
    mWindow = nullptr;
    glfwTerminate();
}

void Renderer::processInput(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    // while a text field is active, ESC only cancels the input
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS && !ImGui::GetIO().WantTextInput)
    {
        glfwSetWindowShouldClose(window, true);
    }
}

QuadVertices Renderer::createScreenQuad(int size)
{
    float _s = float(size) / 10;

    // Create a quad
    QuadVertices vertices = {-_s, -_s, 0.0f, _s, _s, 0.0f, -_s, _s, 0.0f, _s, -_s, 0.0f};

    return vertices;
}

void Renderer::createFramebuffer(Framebuffer& target)
{
    glGenFramebuffers(1, &target.fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);

    glGenTextures(1, &target.texture);
    glBindTexture(GL_TEXTURE_2D, target.texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, target.width, target.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, target.texture, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        throw std::runtime_error("Framebuffer incomplete");

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer::deleteFramebuffer(Framebuffer& target)
{
    glDeleteTextures(1, &target.texture);
    glDeleteFramebuffers(1, &target.fbo);
    target = {};
}
