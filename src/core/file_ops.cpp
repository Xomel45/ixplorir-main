#include "file_ops.hpp"

#ifdef _WIN32
#include <windows.h>
#include "../platform/windows/driver_bridge.hpp"
#else
#include <csignal>
#include <cstdio>
#endif

namespace core {

FileResult delete_file(const std::filesystem::path& path)
{
#ifdef _WIN32
    /* Сначала пробуем обычным способом, при ошибке — через драйвер */
    if (DeleteFileW(path.c_str()))
        return {};

    DWORD err = GetLastError();
    if (err == ERROR_ACCESS_DENIED || err == ERROR_SHARING_VIOLATION)
        return platform::driver_delete_file(path);

    return std::unexpected(FileError::Unknown);
#else
    if (std::filesystem::remove(path))
        return {};
    return std::unexpected(FileError::Unknown);
#endif
}

FileResult set_attributes(const std::filesystem::path& path, unsigned int attrs)
{
#ifdef _WIN32
    if (SetFileAttributesW(path.c_str(), attrs))
        return {};
    return platform::driver_set_attributes(path, attrs);
#else
    /* TODO: chmod */
    (void)path; (void)attrs;
    return std::unexpected(FileError::Unknown);
#endif
}

#ifdef _WIN32
FileResult kill_process(unsigned long pid)
{
    return platform::driver_kill_process(pid);
}
#else
FileResult kill_process(int pid)
{
    if (::kill(pid, SIGKILL) == 0)
        return {};
    return std::unexpected(FileError::AccessDenied);
}
#endif

} // namespace core
