#include "HardwareMonitor.h"
#include <array>
#include <memory>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>

std::string HardwareMonitor::exec_command(const char* cmd) {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe) return "";
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

void HardwareMonitor::update_cpu(CPUData& new_cpu) {
    // Get CPU usage
    std::string output = exec_command("top -bn1 | grep 'Cpu(s)' | awk '{print $2}'");
    if (!output.empty()) {
        try {
            new_cpu.usage = std::stof(output);
        } catch (const std::exception& e) {
            // Keep previous value on error
        }
    }
    
    // Get CPU temperature
    output = exec_command("sensors 2>/dev/null | grep -i 'Package id 0:' | awk '{print $4}' | sed 's/+//g' | sed 's/°C//g'");
    if (output.empty() || output.find_first_not_of("0123456789.\n") != std::string::npos) {
        output = exec_command("sensors 2>/dev/null | grep -i 'Core 0:' | head -1 | awk '{print $3}' | sed 's/+//g' | sed 's/°C//g'");
    }
    if (!output.empty()) {
        try {
            new_cpu.temp = std::stof(output);
        } catch (const std::exception& e) {
            // Keep previous value
        }
    }
    
    // Get CPU frequency
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;
    while (std::getline(cpuinfo, line)) {
        if (line.find("cpu MHz") != std::string::npos) {
            size_t pos = line.find(":");
            if (pos != std::string::npos) {
                try {
                    new_cpu.freq = static_cast<int>(std::stof(line.substr(pos + 1)));
                } catch (const std::exception& e) {
                    // Keep previous value
                }
                break;
            }
        }
    }
    
    // Get core count
    output = exec_command("nproc");
    if (!output.empty()) {
        try {
            new_cpu.cores = std::stoi(output);
        } catch (const std::exception& e) {
            // Keep previous value
        }
    }
}

void HardwareMonitor::update_memory(MemoryData& new_memory) {
    std::ifstream meminfo("/proc/meminfo");
    std::string line;
    int mem_total_kb = 0, mem_available_kb = 0;
    
    while (std::getline(meminfo, line)) {
        if (line.find("MemTotal:") != std::string::npos) {
            sscanf(line.c_str(), "MemTotal: %d kB", &mem_total_kb);
        } else if (line.find("MemAvailable:") != std::string::npos) {
            sscanf(line.c_str(), "MemAvailable: %d kB", &mem_available_kb);
        }
    }
    
    new_memory.total = mem_total_kb / 1024;
    new_memory.free = mem_available_kb / 1024;
    new_memory.used = new_memory.total - new_memory.free;
    if (new_memory.total > 0) {
        new_memory.percent = static_cast<float>(new_memory.used) / new_memory.total * 100.0f;
    }
}

void HardwareMonitor::update_gpu(GPUData& new_gpu) {
    std::string output = exec_command("nvidia-smi --query-gpu=utilization.gpu --format=csv,noheader,nounits 2>/dev/null");
    if (!output.empty() && output.find("not found") == std::string::npos) {
        try {
            new_gpu.available = true;
            new_gpu.usage = std::stoi(output);
            
            output = exec_command("nvidia-smi --query-gpu=temperature.gpu --format=csv,noheader,nounits 2>/dev/null");
            new_gpu.temp = std::stoi(output);
            
            output = exec_command("nvidia-smi --query-gpu=memory.used --format=csv,noheader,nounits 2>/dev/null");
            new_gpu.mem_used = std::stoi(output);
            
            output = exec_command("nvidia-smi --query-gpu=memory.total --format=csv,noheader,nounits 2>/dev/null");
            new_gpu.mem_total = std::stoi(output);
        } catch (const std::exception& e) {
            new_gpu.available = false;
        }
    } else {
        new_gpu.available = false;
    }
}

void HardwareMonitor::update_disk(DiskData& new_disk) {
    std::string output = exec_command("df -h / | awk 'NR==2{print $5}' | sed 's/%//g'");
    if (!output.empty()) {
        try {
            new_disk.usage = std::stoi(output);
        } catch (const std::exception& e) {
            // Keep previous value
        }
    }
    
    output = exec_command("iostat -d 2>/dev/null | awk 'NR==4{print $3\" \"$4}'");
    if (!output.empty()) {
        std::istringstream iss(output);
        iss >> new_disk.read >> new_disk.write;
    }
}

void HardwareMonitor::update_network(NetworkData& new_network) {
    std::string output = exec_command("ip route | grep default | awk '{print $5}' | head -1");
    if (!output.empty()) {
        std::string iface = output;
        iface.erase(iface.find_last_not_of(" \n\r\t") + 1);
        
        std::string rx_path = "/sys/class/net/" + iface + "/statistics/rx_bytes";
        std::string tx_path = "/sys/class/net/" + iface + "/statistics/tx_bytes";
        
        std::ifstream rx_file(rx_path);
        std::ifstream tx_file(tx_path);
        
        if (rx_file.is_open() && tx_file.is_open()) {
            uint64_t rx, tx;
            rx_file >> rx;
            tx_file >> tx;
            
            time_t now = time(nullptr);
            if (last_network_update > 0) {
                float elapsed = static_cast<float>(now - last_network_update);
                if (elapsed > 0) {
                    new_network.rx_rate = (rx - last_rx) / elapsed / 1024.0f;
                    new_network.tx_rate = (tx - last_tx) / elapsed / 1024.0f;
                }
            }
            
            new_network.rx = rx;
            new_network.tx = tx;
            last_rx = rx;
            last_tx = tx;
            last_network_update = now;
        }
    }
}

void HardwareMonitor::update_processes(std::vector<ProcessInfo>& new_processes) {
    std::string output = exec_command("ps aux --sort=-%cpu | head -6 | tail -5 | awk '{print $2\" \"$3\" \"$4\" \"$11}'");
    std::istringstream iss(output);
    std::string line;
    
    while (std::getline(iss, line)) {
        ProcessInfo proc;
        std::istringstream line_stream(line);
        if (line_stream >> proc.pid >> proc.cpu >> proc.mem) {
            std::getline(line_stream, proc.name);
            if (!proc.name.empty()) {
                proc.name.erase(0, proc.name.find_first_not_of(" \t"));
                new_processes.push_back(proc);
            }
        }
    }
}

void HardwareMonitor::monitor_loop() {
    while (running) {
        CPUData new_cpu;
        MemoryData new_memory;
        GPUData new_gpu;
        DiskData new_disk;
        NetworkData new_network;
        std::vector<ProcessInfo> new_processes;
        
        update_cpu(new_cpu);
        update_memory(new_memory);
        update_gpu(new_gpu);
        update_disk(new_disk);
        update_network(new_network);
        update_processes(new_processes);
        
        // Lock and update all data
        {
            std::lock_guard<std::mutex> lock(data_mutex);
            cpu = new_cpu;
            memory = new_memory;
            gpu = new_gpu;
            disk = new_disk;
            network = new_network;
            processes = new_processes;
            
            cpu_history.push_back(new_cpu.usage);
            if (cpu_history.size() > static_cast<size_t>(max_history)) {
                cpu_history.pop_front();
            }
            
            mem_history.push_back(new_memory.percent);
            if (mem_history.size() > static_cast<size_t>(max_history)) {
                mem_history.pop_front();
            }
            
            if (new_gpu.available) {
                gpu_history.push_back(static_cast<float>(new_gpu.usage));
                if (gpu_history.size() > static_cast<size_t>(max_history)) {
                    gpu_history.pop_front();
                }
            }
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(update_interval * 1000)));
    }
}

HardwareMonitor::HardwareMonitor() {
    monitor_thread = std::thread(&HardwareMonitor::monitor_loop, this);
}

HardwareMonitor::~HardwareMonitor() {
    running = false;
    if (monitor_thread.joinable()) {
        monitor_thread.join();
    }
}

void HardwareMonitor::update(float delta_time) {
    // Nothing needed here anymore
}

void HardwareMonitor::add_fps_sample(float fps) {
    std::lock_guard<std::mutex> lock(data_mutex);
    fps_history.push_back(fps);
    if (fps_history.size() > static_cast<size_t>(max_history)) {
        fps_history.pop_front();
    }
}

float HardwareMonitor::get_average_fps() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    if (fps_history.empty()) return 0.0f;
    float sum = 0.0f;
    for (float fps : fps_history) sum += fps;
    return sum / fps_history.size();
}

std::vector<float> HardwareMonitor::get_fps_history() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return std::vector<float>(fps_history.begin(), fps_history.end());
}

std::vector<float> HardwareMonitor::get_cpu_history() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return std::vector<float>(cpu_history.begin(), cpu_history.end());
}

std::vector<float> HardwareMonitor::get_mem_history() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return std::vector<float>(mem_history.begin(), mem_history.end());
}

std::vector<float> HardwareMonitor::get_gpu_history() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return std::vector<float>(gpu_history.begin(), gpu_history.end());
}

void HardwareMonitor::set_update_interval(float interval) {
    update_interval = interval;
}

void HardwareMonitor::set_history_size(int size) {
    std::lock_guard<std::mutex> lock(data_mutex);
    max_history = size;
}

const CPUData& HardwareMonitor::get_cpu() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return cpu;
}

const MemoryData& HardwareMonitor::get_memory() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return memory;
}

const GPUData& HardwareMonitor::get_gpu() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return gpu;
}

const DiskData& HardwareMonitor::get_disk() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return disk;
}

const NetworkData& HardwareMonitor::get_network() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return network;
}

const std::vector<ProcessInfo>& HardwareMonitor::get_processes() const {
    std::lock_guard<std::mutex> lock(data_mutex);
    return processes;
}