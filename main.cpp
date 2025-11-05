#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <sys/utsname.h>
#include <array>
#include <memory>

using namespace std;


int bytes = 1024;

std::string getUsername() {
    const char* user = getenv("USER");
    return user ? user : "unknown";

}
std::string getHostname() {
    char hostname[256];
    gethostname(hostname, sizeof(hostname));
    return hostname;
}
std::string getOSInfo() {
    std::ifstream osRelease("/etc/os-release");
    std::string line , prettyName ="unknown";
    while (std::getline(osRelease, line)) {
        if (line.find("PRETTY_NAME=") == 0) {
            std::string value = line.substr(12);
            if (!value.empty() && value.front() == '"') value.erase(0,1);
            if (!value.empty() && value.back() == '"') value.pop_back();\
            prettyName = value;
            break;
        }

    }
    return prettyName;
}
std::string getKernelVersion() {
    struct utsname buffer;
    if (uname(&buffer) != 0) {
        return "unknown";
    }
    return buffer.release;
}
std::string getCPUInfo() {
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;
    while (std::getline(cpuinfo, line)) {
        if (line.find("model name") != std::string::npos) {
            return line.substr(12);
        }
    }
}
std::string getGPUInfo() {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen("lspci | grep -i 'vga\\|3d\\|2d'" , "r") , pclose);
    if (!pipe) {
        result = "unknown error";
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}
std::pair<long,long> getMemoryInfo() {
    std::ifstream meminfo("/proc/meminfo");
    std::string line;
    long total = 0, available = 0;
    while (std::getline(meminfo, line)) {
        if (line.find("MemTotal:") == 0) {
            total = std::stol(line.substr(9));
        }
        if (line.find("MemAvailable:") == 0) {
            available = std::stol(line.substr(13));
        }
    }
    long used = total - available;
    return {used / bytes, total / bytes};
}

int main() {
    cout << getUsername() << "0" << getHostname() << "\n";
    cout << "OS: " << getOSInfo() << "\n";
    cout << "Kernel: " << getKernelVersion() << "\n";
    cout << "CPU: " << getCPUInfo() << "\n";
    cout << "GPU: " << getGPUInfo() << "\n";
    auto [usedMB, totalMB] = getMemoryInfo();
    std::cout << "Memory: " << usedMB << "MB/" << totalMB << "MB\n";

}
