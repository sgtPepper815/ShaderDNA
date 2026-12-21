#include "Paths.h"

#include <stdexcept>
#include <string>
#include <chrono>
#include <format>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

static std::filesystem::path findExecutableDirectory()
{

#ifdef _WIN32
    std::wstring buffer(MAX_PATH, L'\0');

    while (true)
    {
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));

        if (length == 0)
            throw std::runtime_error("Could not determine the executable path");

        if (length < buffer.size())
        {
            buffer.resize(length);
            return std::filesystem::path(buffer).parent_path();
        }

        // path was truncated, retry with a larger buffer
        buffer.resize(buffer.size() * 2);
    }
#else
    return std::filesystem::read_symlink("/proc/self/exe").parent_path();
#endif
}

const std::filesystem::path& Paths::executableDirectory()
{
    static const std::filesystem::path directory = findExecutableDirectory();
    return directory;
}

std::filesystem::path Paths::genomesDirectory()
{
    return Paths::executableDirectory() / "genomes";
}

std::filesystem::path Paths::newGenomeFilePath()
{
    //  Timestamp has one - second resolution.Two saves in the same second can only be the same offspring,
    //  so overwriting is harmless
    const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    return Paths::genomesDirectory() / std::format("genome_{:%Y-%m-%d_%H-%M-%S}.json", now);
}
