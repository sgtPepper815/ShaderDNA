#pragma once
#include "Genome.h"

#include <array>
#include <glad/glad.h>

struct Framebuffer
{
    GLuint fbo = 0;
    GLuint texture = 0;

    int width = 800;
    int height = 600;
};

struct Framebuffers
{
    Framebuffer offspring;
    std::array<Framebuffer, POPULATION_SIZE> parents;
};
