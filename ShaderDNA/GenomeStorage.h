#pragma once
#include "DNA.h"

#include <filesystem>
#include <fstream>
#include <vector>
#include <algorithm>
#include <functional>
#include <nlohmann/json.hpp>

namespace GenomeStorage
{
inline bool save(const DNA& dnaToStore, const std::filesystem::path& path)
{
    nlohmann::json data = {
        {"frequency", dnaToStore.frequency},
        {"distortion", dnaToStore.distortion},
        {"speed", dnaToStore.speed},
        {"colorA", {dnaToStore.colorA.r, dnaToStore.colorA.g, dnaToStore.colorA.b}},
        {"colorB", {dnaToStore.colorB.r, dnaToStore.colorB.g, dnaToStore.colorB.b}},
    };

    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    if (error)
    {
        return false;
    }
    std::ofstream file(path);
    if (!file)
    {
        return false;
    }

    file << data.dump(4); // 4 for a nice formatting

    return true;
}

inline std::vector<std::filesystem::path> listGenomeFiles(const std::filesystem::path& path)
{
    std::vector<std::filesystem::path> results;

    std::error_code error;
    auto it = std::filesystem::directory_iterator(path, error);
    if (error)
    {
        return std::vector<std::filesystem::path>{};
    }

    for (const auto& file : it)
    {
        if (file.is_regular_file() && file.path().extension() == ".json")
        {
            results.push_back(file.path());
        }
    }

    std::ranges::sort(results, std::greater{}); // newest first

    return results;
}

namespace detail
{
inline bool inRange(float value, GeneRange range)
{
    return value >= range.min && value <= range.max;
}

inline bool inRange(const glm::vec3& color, GeneRange range)
{
    return inRange(color.r, range) && inRange(color.g, range) && inRange(color.b, range);
}

// reads a color stored as [r, g, b], a missing field keeps the fallback
inline glm::vec3 readColor(const nlohmann::json& data, const char* key, const glm::vec3& fallback)
{
    if (!data.contains(key))
        return fallback;

    const nlohmann::json& color = data.at(key);
    if (!color.is_array() || color.size() != 3)
        throw std::invalid_argument("a color needs exactly 3 values");

    return {color[0].get<float>(), color[1].get<float>(), color[2].get<float>()};
}
} // namespace detail

inline std::optional<DNA> load(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file)
        return std::nullopt;

    // no exceptions here: broken JSON gets discarded
    const nlohmann::json data = nlohmann::json::parse(file, nullptr, false);
    if (data.is_discarded() || !data.is_object())
        return std::nullopt;

    // start with the defaults, missing fields simply keep them
    DNA dna{};

    try
    {
        dna.frequency = data.value("frequency", dna.frequency);
        dna.distortion = data.value("distortion", dna.distortion);
        dna.speed = data.value("speed", dna.speed);
        dna.colorA = detail::readColor(data, "colorA", dna.colorA);
        dna.colorB = detail::readColor(data, "colorB", dna.colorB);
    }
    catch (const std::exception&)
    {
        // wrong type (e.g. "frequency": "hello") or a color without 3 values
        return std::nullopt;                                                                                                                                                
    }

    // out-of-range values are rejected instead of clamped:
    // they only appear if someone edited the file, and the user should notice that
    if (!detail::inRange(dna.frequency, frequencyRange) || !detail::inRange(dna.distortion, distortionRange) ||
        !detail::inRange(dna.speed, speedRange) || !detail::inRange(dna.colorA, colorRange) ||
        !detail::inRange(dna.colorB, colorRange))
    {
        return std::nullopt;
    }

    return dna;
}
} // namespace GenomeStorage