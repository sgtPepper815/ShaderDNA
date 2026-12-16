#pragma once
#include <glm/glm.hpp>

struct GeneRange
{
	float min;
	float max;
};

struct LockedGenes
{
    bool frequency = false;
    bool distortion = false;
    bool speed = false;
    bool colorA = false;
    bool colorB = false;
};

inline constexpr GeneRange frequencyRange{ 6.0f, 18.0f };
inline constexpr GeneRange distortionRange{ 0.5f, 3.5f };
inline constexpr GeneRange speedRange{ 0.0f, 7.0f };
inline constexpr GeneRange colorRange{ 0.0f, 1.0f };

struct DNA
{
	bool operator==(const DNA&) const = default;

	float frequency = frequencyRange.min;
	float distortion = distortionRange.min;
	float speed = speedRange.min;
	glm::vec3 colorA{ colorRange.min };
	glm::vec3 colorB{ colorRange.min };
};