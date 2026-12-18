#pragma once
#include "DNA.h"
#include <fstream>
#include <filesystem>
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

}