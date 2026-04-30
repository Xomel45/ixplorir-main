#pragma once

#include <filesystem>
#include <expected>
#include <string>

namespace core {

enum class FileError {
    AccessDenied,
    NotFound,
    Locked,
    DriverRequired,
    Unknown,
};

using FileResult = std::expected<void, FileError>;

FileResult delete_file(const std::filesystem::path& path);
FileResult set_attributes(const std::filesystem::path& path, unsigned int attrs);

#ifdef _WIN32
FileResult kill_process(unsigned long pid);
#else
FileResult kill_process(int pid);
#endif

} // namespace core
