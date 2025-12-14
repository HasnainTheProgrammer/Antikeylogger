// protection_module.cpp
// Compile: g++ protection_module.cpp -o protection_module.exe -luser32

#include <windows.h>
#include <iostream>
#include <string>

void clearClipboard() {
    if (!OpenClipboard(NULL)) {
        std::cout << "Clipboard access failed\n";
        return;
    }
    EmptyClipboard();
    CloseClipboard();
    std::cout << "Clipboard cleared successfully\n";
}

void killProcess(int pid) {
    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
    if (!hProcess) {
        std::cout << "Failed to open process. Run as Admin.\n";
        return;
    }

    if (TerminateProcess(hProcess, 0)) {
        std::cout << "Process " << pid << " terminated successfully\n";
    } else {
        std::cout << "Failed to terminate process\n";
    }
    CloseHandle(hProcess);
}

/* Secure typing window */
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static HWND hEdit;

    switch (msg) {
    case WM_CREATE:
        hEdit = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | ES_PASSWORD | WS_BORDER,
            20, 20, 240, 25,
            hwnd, NULL, NULL, NULL);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

void secureTypingWindow() {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = WindowProc;
    wc.lpszClassName = "SecureTyping";
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "SecureTyping",
        "Secure Typing Mode",
        WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME,
        500, 300, 300, 120,
        NULL, NULL, NULL, NULL);

    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cout << "Usage:\n";
        std::cout << "  protection_module.exe clear\n";
        std::cout << "  protection_module.exe kill <pid>\n";
        std::cout << "  protection_module.exe secure\n";
        return 0;
    }

    std::string command = argv[1];

    if (command == "clear") {
        clearClipboard();
    }
    else if (command == "kill" && argc == 3) {
        int pid = atoi(argv[2]);
        killProcess(pid);
    }
    else if (command == "secure") {
        secureTypingWindow();
    }
    else {
        std::cout << "Invalid command\n";
    }

    return 0;
}
