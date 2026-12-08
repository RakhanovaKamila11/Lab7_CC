#pragma comment(linker, "/SUBSYSTEM:CONSOLE")

#include <windows.h>
#include <iostream>
#include <string>
#include <sstream>

#define PIPE_NAME L"\\\\.\\pipe\\Lab3Pipe"
#define BUFFER_SIZE 1024

// Fallback definition for SM_CPRINT if missing in current Windows SDK
#ifndef SM_CPRINT
#define SM_CPRINT 87
#endif

int main() {
    std::cout << "===========================================" << std::endl;
    std::cout << "          CLIENT 1            " << std::endl;
    std::cout << "===========================================" << std::endl;

    // 1. Gather system metrics
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int printerStatus = GetSystemMetrics(SM_CPRINT);

    // Get color depth via DC
    HDC hdc = GetDC(NULL);
    int colorDepth = GetDeviceCaps(hdc, BITSPIXEL);
    ReleaseDC(NULL, hdc);

    // Format data packet
    std::stringstream ss;
    ss << "[Client 1 - System Information]:\n"
        << " - Screen Resolution: " << screenWidth << " x " << screenHeight << " px\n"
        << " - Printer Presence (metric code): " << printerStatus << "\n"
        << " - Color Depth: " << colorDepth << " bits per pixel";

    std::string message = ss.str();
    std::cout << "Data collected:\n" << message << "\n\n";

    // 2. Connect to the pipe server
    std::cout << "Connecting to server..." << std::endl;
    HANDLE hPipe = CreateFile(
        PIPE_NAME,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (hPipe == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to connect to pipe. Make sure the server is running!\nError code: "
            << GetLastError() << std::endl;
        system("pause");
        return 1;
    }

    // 3. Send data
    DWORD bytesWritten = 0;
    if (!WriteFile(hPipe, message.c_str(), (DWORD)message.length() + 1, &bytesWritten, NULL)) {
        std::cerr << "Failed to send data. Error code: " << GetLastError() << std::endl;
    }
    else {
        std::cout << "Data sent successfully (" << bytesWritten << " bytes)." << std::endl;

        // 4. Read response from server
        char buffer[BUFFER_SIZE] = { 0 };
        DWORD bytesRead = 0;
        if (ReadFile(hPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL)) {
            std::cout << "Server response: \"" << buffer << "\"" << std::endl;
        }
    }

    CloseHandle(hPipe);
    std::cout << "\nClient 1 finished execution." << std::endl;
    system("pause");
    return 0;
}