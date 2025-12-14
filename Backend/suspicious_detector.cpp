// suspicious_detector.cpp
// Compile: g++ suspicious_detector.cpp -o suspicious_detector.exe

#include <iostream>
#include <fstream>
#include <string>

bool isSuspiciousPath(const std::string& path) {
    std::string p = path;
    for (auto& c : p) c = tolower(c);

    if (p.find("\\temp\\") != std::string::npos) return true;
    if (p.find("\\appdata\\") != std::string::npos) return true;

    return false;
}

bool suspiciousName(const std::string& name) {
    int digits = 0;
    for (char c : name)
        if (isdigit(c)) digits++;

    if (digits >= name.length() / 2) return true;
    if (name.length() <= 4) return true;

    return false;
}

int main() {
    std::ifstream input("outputs/processes.json");
    if (!input) {
        std::cout << "processes.json not found. Run Module 1 first.\n";
        return 0;
    }

    std::ofstream alertFile("outputs/alerts.json");
    alertFile << "[\n";

    std::string line;
    bool firstAlert = true;

    while (getline(input, line)) {
        if (line.find("\"pid\"") != std::string::npos) {
            std::string pidLine = line;
            std::string nameLine, pathLine;

            getline(input, nameLine);
            getline(input, pathLine);

            int pid = stoi(pidLine.substr(pidLine.find(":") + 1));
            std::string name = nameLine.substr(nameLine.find(":") + 3);
            name.pop_back(); name.pop_back();

            std::string path = pathLine.substr(pathLine.find(":") + 3);
            path.pop_back(); path.pop_back();

            if (isSuspiciousPath(path) || suspiciousName(name)) {
                if (!firstAlert) alertFile << ",\n";
                firstAlert = false;

                alertFile << "  {\n";
                alertFile << "    \"pid\": " << pid << ",\n";
                alertFile << "    \"name\": \"" << name << "\",\n";
                alertFile << "    \"path\": \"" << path << "\",\n";
                alertFile << "    \"reason\": \"Suspicious process behavior\"\n";
                alertFile << "  }";
            }
        }
    }

    alertFile << "\n]";
    alertFile.close();
    input.close();

    std::cout << "Suspicious scan complete. Check outputs/alerts.json\n";
    return 0;
}
