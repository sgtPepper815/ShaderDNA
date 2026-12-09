#pragma once
#include <glm/glm.hpp>

struct DNA
{
	float frequency = 6.0f;
	float distortion = 0.5f;
	float speed = 0.0f;
	glm::vec3 colorA{ 0.0f };
	glm::vec3 colorB{ 0.0f };
};