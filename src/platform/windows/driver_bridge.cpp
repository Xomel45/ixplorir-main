#ifdef _WIN32

#include "driver_bridge.hpp"
#include <windows.h>

/* путь до shared.h из ixplorir-driver — подключается через CMake include_directories */
#include "shared.h"

namespace platform {

static HANDLE open_device()
{
    return CreateFileW(
        IXPLORIR_DEVICE_USER,
        GENERIC_READ | GENERIC_WRITE,
        0, NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );
}

bool driver_available()
{
    HANDLE h = open_device();
    if (h == INVALID_HANDLE_VALUE)
        return false;
    CloseHandle(h);
    return true;
}

core::FileResult driver_delete_file(const std::filesystem::path& path)
{
    HANDLE h = open_device();
    if (h == INVALID_HANDLE_VALUE)
        return std::unexpected(core::FileError::DriverRequired);

    IX_DELETE_REQUEST req{};
    wcsncpy_s(req.path, path.c_str(), _TRUNCATE);

    DWORD bytes = 0;
    BOOL  ok    = DeviceIoControl(h, IOCTL_IX_DELETE_FILE,
                                  &req, sizeof(req),
                                  NULL, 0, &bytes, NULL);
    CloseHandle(h);
    return ok ? core::FileResult{} : std::unexpected(core::FileError::AccessDenied);
}

core::FileResult driver_kill_process(unsigned long pid)
{
    HANDLE h = open_device();
    if (h == INVALID_HANDLE_VALUE)
        return std::unexpected(core::FileError::DriverRequired);

    IX_KILL_REQUEST req{ .pid = static_cast<ULONG>(pid) };

    DWORD bytes = 0;
    BOOL  ok    = DeviceIoControl(h, IOCTL_IX_KILL_PROCESS,
                                  &req, sizeof(req),
                                  NULL, 0, &bytes, NULL);
    CloseHandle(h);
    return ok ? core::FileResult{} : std::unexpected(core::FileError::AccessDenied);
}

core::FileResult driver_set_attributes(const std::filesystem::path& path, unsigned int attrs)
{
    HANDLE h = open_device();
    if (h == INVALID_HANDLE_VALUE)
        return std::unexpected(core::FileError::DriverRequired);

    IX_SET_ATTR_REQUEST req{ .attributes = attrs };
    wcsncpy_s(req.path, path.c_str(), _TRUNCATE);

    DWORD bytes = 0;
    BOOL  ok    = DeviceIoControl(h, IOCTL_IX_SET_ATTRIBUTES,
                                  &req, sizeof(req),
                                  NULL, 0, &bytes, NULL);
    CloseHandle(h);
    return ok ? core::FileResult{} : std::unexpected(core::FileError::AccessDenied);
}

} // namespace platform

#endif /* _WIN32 */
