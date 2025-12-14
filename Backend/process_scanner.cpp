// process_scanner.cpp
// Compile: g++ process_scanner.cpp -o process_scanner.exe -lpsapi

#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <iostream>
#include <fstream>
#include <string>

std::string getProcessPath(DWORD pid) {
    char buffer[MAX_PATH] = "<access denied>";
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);

    if (hProcess) {
        GetModuleFileNameExA(hProcess, NULL, buffer, MAX_PATH);
        CloseHandle(hProcess);
    }

    return std::string(buffer);
}

int main() {
    CreateDirectoryA("outputs", NULL);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);

    std::ofstream file("outputs/processes.json");
    file << "[\n";

    bool first = true;

    if (Process32First(snapshot, &pe)) {
        do {
            if (!first) file << ",\n";
            first = false;

            std::string path = getProcessPath(pe.th32ProcessID);

            file << "  {\n";
            file << "    \"pid\": " << pe.th32ProcessID << ",\n";
            file << "    \"name\": \"" << pe.szExeFile << "\",\n";
            file << "    \"path\": \"" << path << "\"\n";
            file << "  }";
        } while (Process32Next(snapshot, &pe));
    }

    file << "\n]";
    file.close();
    CloseHandle(snapshot);

    std::cout << "Processes saved to outputs/processes.json\n";
    return 0;
}
