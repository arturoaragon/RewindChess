#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <iostream>
#endif

void showStartupError(const char* message) {
#ifdef _WIN32
    MessageBoxA(nullptr, message, "RewindChess", MB_OK | MB_ICONERROR);
#else
    std::cerr << "RewindChess: " << message << '\n';
#endif
}
