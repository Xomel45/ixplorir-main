#pragma once

#ifdef _WIN32

#include <filesystem>
#include "../../core/file_ops.hpp"

namespace platform {

core::FileResult driver_delete_file(const std::filesystem::path& path);
core::FileResult driver_kill_process(unsigned long pid);
core::FileResult driver_set_attributes(const std::filesystem::path& path, unsigned int attrs);

bool driver_available();

} // namespace platform

#endif /* _WIN32 */
