#include "Paths.h"

#include <stdexcept>
#include <string>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

static std::filesystem::path findExecutableDirectory()
{
	std::wstring buffer(MAX_PATH, L'\0');

	while (true)
	{
		const DWORD length = GetModuleFileNameW(
			nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));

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
}

const std::filesystem::path& Paths::executableDirectory()
{
	static const std::filesystem::path directory = findExecutableDirectory();
	return directory;
}
