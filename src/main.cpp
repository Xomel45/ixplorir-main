#include <cstdlib>
#include <print>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "ui/ui.hpp"

static bool has_privileges()
{
#ifdef _WIN32
    return IsUserAnAdmin() != 0;
#else
    return geteuid() == 0;
#endif
}

int main()
{
    if (!has_privileges()) {
#ifdef _WIN32
        MessageBoxW(NULL,
            L"Ixplorir requires Administrator privileges.",
            L"Ixplorir",
            MB_ICONERROR | MB_OK);
#else
        std::println(stderr, "[!] Ixplorir must be run as root (sudo).");
#endif
        return EXIT_FAILURE;
    }

    return ui::run();
}
