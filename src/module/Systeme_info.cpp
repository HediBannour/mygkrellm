/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Day 08
*/

#include "Systeme_info.hpp"

Systeme_info::Systeme_info()
{

}

Systeme_info::~Systeme_info()
{

}


std::string Systeme_info::getHostname()
{
    char name[256] = {0};

    if (gethostname(name, sizeof(name) - 1) != 0)
        return "Unknown host";
    return name;
}

std::string Systeme_info::getUsername()
{
    const char *name = std::getenv("USER");
    struct passwd *user = getpwuid(getuid());

    if (name != nullptr)
        return name;
    return user != nullptr ? user->pw_name : "Unknown user";
}

std::string Systeme_info::getOSInfo()
{
    struct utsname buffer;

	if (uname(&buffer) != 0)
        return "Unknown OS";
    return std::string(buffer.sysname);
}

std::string Systeme_info::getKernelVersion()
{
    struct utsname buffer;

    uname(&buffer);
    return std::string(buffer.release);
}

std::string Systeme_info::getDateTime()
{
    time_t now = time(0);

    return std::string(ctime(&now));
}

std::string Systeme_info::getCPUModel()
{
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;

    while (std::getline(cpuinfo, line))
        if (line.find("model name") != std::string::npos)
            return line.substr(line.find(":") + 2);
    return "Unknown CPU";
}

std::string Systeme_info::getCPUFrequency() 
{
    std::ifstream freqFile("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq");
    std::string frequency;

    if (freqFile.is_open()) {
        std::getline(freqFile, frequency);
        freqFile.close();
    }
    return frequency.empty() ? "Unknown Frequency" : frequency + " kHz";
}


std::string Systeme_info::getCPUActivity() 
{
    std::ifstream statFile("/proc/stat");
    std::string line;
    long user;
    long nice;
    long system;
    long idle;
    std::string cpu;
    long total;
    long active;
    int cpuUsage;

    if (std::getline(statFile, line)) {
        std::istringstream stream(line);
        stream >> cpu >> user >> nice >> system >> idle;
        total = user + nice + system + idle;
        active = user + nice + system;
        cpuUsage = (active * 100) / total; 
        return std::to_string(cpuUsage) + "%";
    }
    return "Unknown Activity";
}


//=======
std::string Systeme_info::getRAMUsagePercent()
{
    std::ifstream file("/proc/meminfo");
    std::string key;
    long total, available;
    long used;
    int percent;

    while (file >> key) {
        if (key == "MemTotal:") 
            file >> total;
        if (key == "MemAvailable:") {
            file >> available;
            break;
        }
    }
    used = total - available;
    percent = (used * 100) / total;
    return std::to_string(percent) + "%";
}

int Systeme_info::getRAMUsagePercent2() 
{
    std::ifstream file("/proc/meminfo");
    std::string key;
    long total;
    long available;
    long used;
    int percent;

    while (file >> key) {
        if (key == "MemTotal:")
            file >> total;
        if (key == "MemAvailable:") { 
            file >> available; 
            break; 
        }
    }

    used = total - available;
    percent = (used * 100) / total;
    return (percent);
}

std::string Systeme_info::getRAMTotal()
{
    std::ifstream file("/proc/meminfo");
    std::string key;
    long total;

    while (file >> key)
        if (key == "MemTotal:") 
            file >> total;
    return std::to_string(total / 1024) + "MB";
}

std::string Systeme_info::getRAMFree()
{
    std::ifstream file("/proc/meminfo");
    std::string key;
    long free;

    while (file >> key)
        if (key == "MemFree:") file >> free;

    return std::to_string(free / 1024) + "MB";
}

//=============================
int Systeme_info::getCoreCount()
{
    return std::thread::hardware_concurrency();
}

std::string Systeme_info::getRAMUsage_used()
{
    std::ifstream file("/proc/meminfo");
    std::string key;
    long total; 
	long available;

    while (file >> key) {
        if (key == "MemTotal:") 
            file >> total;
        if (key == "MemAvailable:"){
            file >> available;
            break;
        }
    }
    return std::to_string((total - available) / 1024) + "MB";
}

std::string Systeme_info::getRAMUsage_avail()
{
    std::ifstream file("/proc/meminfo");
    std::string key;
	long available;

    while (file >> key) {
        if (key == "MemAvailable:") {
            file >> available; 
            break; 
        }
    }
    return std::to_string(available / 1024) + "MB";
}

//===============================

static std::ifstream openBattery(const std::string &name)
{
    std::ifstream file("/sys/class/power_supply/BAT0/" + name);

    if (!file.is_open())
        file.open("/sys/class/power_supply/BAT1/" + name);
    return file;
}

std::string Systeme_info::getBatteryPercentage()
{
    std::ifstream file = openBattery("capacity");
    std::string percentage;
    
    if (!file.is_open())
        return "No battery";
    std::getline(file, percentage);
    return percentage + "%";
}

std::string Systeme_info::getBatteryStatus()
{
    std::ifstream file = openBattery("status");
    std::string status;
    
    if (!file.is_open())
        return "No battery";
    std::getline(file, status);
    return status;
}

std::string Systeme_info::getIPAddress()
{
    char buffer[128];
    std::string result = "";
    FILE* pipe = popen("hostname -I | awk '{print $1}'", "r");

    if (!pipe)
        return "Unknown IP";

    while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
        result += buffer;

    pclose(pipe);
    result.erase(result.find_last_not_of(" \n\r\t") + 1); 
    return result.empty() ? "Unknown IP" : result;
}

std::string Systeme_info::getNetworkLine()
{
    std::ifstream file("/proc/net/dev");
    std::string line;
    std::string busiest = "none: 0 0 0 0 0 0 0 0 0 0 0 0";
    long most = 0;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string iface;
        long bytes = 0;

        if (iss >> iface >> bytes && iface != "lo:" && bytes > most) {
            most = bytes;
            busiest = line;
        }
    }
    return busiest;
}

std::string Systeme_info::getInterfaceName(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;

    iss >> iface;
    iface.pop_back();
    return iface;
}

std::string Systeme_info::getReceiveBytes(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;

    iss >> iface >> recvBytes;

    return std::to_string(recvBytes) + "B";
}

std::string Systeme_info::getReceivePackets(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;
    long recvPackets;
    long recvBytes;

    iss >> iface >> recvBytes >> recvPackets;

    return std::to_string(recvPackets) + " packet(s)";
}

std::string Systeme_info::getReceiveErrors(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;
    long recvPackets;
    long recvErrs;
   
    iss >> iface >> recvBytes >> recvPackets >> recvErrs;

    return std::to_string(recvErrs) + " error(s)";
}

std::string Systeme_info::getReceiveDrops(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;
    long recvPackets;
    long recvErrs;
    long recvDrops;

    iss >> iface >> recvBytes >> recvPackets >> recvErrs >> recvDrops;

    return std::to_string(recvDrops) + " drop(s)";
}

std::string Systeme_info::getTransmitBytes(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;
    long recvPackets;
    long recvErrs;
    long recvDrops;
    long skip;
    long transBytes;

    iss >> iface >> recvBytes >> recvPackets >> recvErrs >> recvDrops >> skip >> skip >> skip >> skip >> transBytes;

    return std::to_string(transBytes) + "B";
}

std::string Systeme_info::getTransmitPackets(const std::string& line)
{
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;
    long recvPackets;
    long recvErrs;
    long recvDrops;
    long skip;
    long transBytes;
    long transPackets;

    iss >> iface >> recvBytes >> recvPackets >> recvErrs >> recvDrops >> skip >> skip >> skip >> skip >> transBytes >> transPackets;

    return std::to_string(transPackets) + " packet(s)";
}

std::string Systeme_info::getTransmitErrors(const std::string& line) {
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;
    long recvPackets;
    long recvErrs;
    long recvDrops;
    long skip;
    long transBytes;
    long transPackets;
    long transErrs;
    
    iss >> iface >> recvBytes >> recvPackets >> recvErrs >> recvDrops >> skip >> skip >> skip >> skip >> transBytes >> transPackets >> transErrs;
    
    return std::to_string(transErrs) + " error(s)";
}

std::string Systeme_info::getTransmitDrops(const std::string& line) {
    std::istringstream iss(line);
    std::string iface;
    long recvBytes;
    long recvPackets;
    long recvErrs;
    long recvDrops;
    long skip;
    long transBytes;
    long transPackets;
    long transErrs;
    long transDrops;

    iss >> iface >> recvBytes >> recvPackets >> recvErrs >> recvDrops >> skip >> skip >> skip >> skip >> transBytes >> transPackets >> transErrs >> transDrops;

    return std::to_string(transDrops) + " drop(s)";
}
