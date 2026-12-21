#pragma once
#include <filesystem>

namespace Paths
{
// directory of the running executable, independent of the working directory
// shader/ and assets/ are copied there by the build
const std::filesystem::path& executableDirectory();
std::filesystem::path genomesDirectory();
std::filesystem::path newGenomeFilePath();
} // namespace Paths
