#pragma comment(linker, "/SUBSYSTEM:CONSOLE")

#include <windows.h>
#include <iostream>
#include <string>

#define PIPE_NAME L"\\\\.\\pipe\\Lab3Pipe"
#define BUFFER_SIZE 1024

int main() {
    std::cout << "===========================================" << std::endl;
    std::cout << "          SERVER APPLICATION       " << std::endl;
    std::cout << "===========================================" << std::endl;

    // Create the Named Pipe
    HANDLE hPipe = CreateNamedPipe(
        PIPE_NAME,
        PIPE_ACCESS_DUPLEX,                                    // Full duplex
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, // Message-type blocking pipe
        PIPE_UNLIMITED_INSTANCES,
        BUFFER_SIZE,
        BUFFER_SIZE,
        0,
        NULL
    );

    if (hPipe == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to create named pipe. Error: " << GetLastError() << std::endl;
        system("pause");
        return 1;
    }

    std::cout << "Pipe created successfully: \\\\.\\pipe\\Lab3Pipe\n" << std::endl;

    int clientCount = 0;
    const int maxClients = 2; // Server expects 2 clients

    while (clientCount < maxClients) {
        std::cout << "Waiting for connection from Client #" << (clientCount + 1) << "..." << std::endl;

        BOOL isConnected = ConnectNamedPipe(hPipe, NULL) ? TRUE : (GetLastError() == ERROR_PIPE_CONNECTED);

        if (isConnected) {
            std::cout << ">>> Client connected successfully!" << std::endl;

            char buffer[BUFFER_SIZE] = { 0 };
            DWORD bytesRead = 0;

            // Read incoming data from client
            if (ReadFile(hPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL)) {
                std::cout << "\n---------------- RECEIVED DATA ----------------\n";
                std::cout << buffer << std::endl;
                std::cout << "-----------------------------------------------\n";

                // Send response back to client
                const char* ack = "Status: OK. Data received successfully by server.";
                DWORD bytesWritten = 0;
                WriteFile(hPipe, ack, (DWORD)strlen(ack) + 1, &bytesWritten, NULL);
            }
            else {
                std::cerr << "Failed to read data from pipe. Error: " << GetLastError() << std::endl;
            }

            // Disconnect current client instance to allow the next connection
            DisconnectNamedPipe(hPipe);
            clientCount++;
            std::cout << "Client processed and disconnected.\n" << std::endl;
        }
        else {
            std::cerr << "Connection error: " << GetLastError() << std::endl;
        }
    }

    std::cout << "All clients have been processed. Closing pipe..." << std::endl;
    CloseHandle(hPipe);

    std::cout << "Server shutdown complete." << std::endl;
    system("pause");
    return 0;
}