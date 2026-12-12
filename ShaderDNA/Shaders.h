#pragma once
#include <glad/glad.h>

// One program is shared by all views, the DNA is uploaded before each draw.
// The uniform locations are queried once after linking.
struct ShaderProgram
{
    GLuint id = 0;

    GLint resolution = -1;
    GLint time = -1;
    GLint frequency = -1;
    GLint distortion = -1;
    GLint speed = -1;
    GLint colorA = -1;
    GLint colorB = -1;
};
