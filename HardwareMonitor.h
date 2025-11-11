#pragma once

#include <vector>
#include <deque>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <cstdint>

struct CPUData {
    float usage = 0.0f;
    float temp = 0.0f;
    int freq = 0;
    int cores = 0;
};

struct MemoryData {
    int total = 0;
    int used = 0;
    int free = 0;
    float percent = 0.0f;
};

struct GPUData {
    int usage = 0;
    int temp = 0;
    int mem_used = 0;
    int mem_total = 0;
    bool available = false;
};

struct DiskData {
    int usage = 0;
    float read = 0.0f;
    float write = 0.0f;
};

struct NetworkData {
    uint64_t rx = 0;
    uint64_t tx = 0;
    float rx_rate = 0.0f;
    float tx_rate = 0.0f;
};

struct ProcessInfo {
    int pid;
    std::string name;
    float cpu;
    float mem;
};

class HardwareMonitor {
private:
    CPUData cpu;
    MemoryData memory;
    GPUData gpu;
    DiskData disk;
    NetworkData network;
    std::vector<ProcessInfo> processes;
    
    std::deque<float> fps_history;
    std::deque<float> cpu_history;
    std::deque<float> mem_history;
    std::deque<float> gpu_history;
    
    float update_interval = 1.0f;
    int max_history = 60;
    uint64_t last_rx = 0;
    uint64_t last_tx = 0;
    time_t last_network_update = 0;
    
    mutable std::mutex data_mutex;
    std::atomic<bool> running{true};
    std::thread monitor_thread;
    
    std::string exec_command(const char* cmd);
    void monitor_loop();
    
    void update_cpu(CPUData& new_cpu);
    void update_memory(MemoryData& new_memory);
    void update_gpu(GPUData& new_gpu);
    void update_disk(DiskData& new_disk);
    void update_network(NetworkData& new_network);
    void update_processes(std::vector<ProcessInfo>& new_processes);
    
public:
    HardwareMonitor();
    ~HardwareMonitor();
    
    // Delete copy constructor and assignment operator
    HardwareMonitor(const HardwareMonitor&) = delete;
    HardwareMonitor& operator=(const HardwareMonitor&) = delete;
    
    void update(float delta_time);
    void add_fps_sample(float fps);
    
    float get_average_fps() const;
    std::vector<float> get_fps_history() const;
    std::vector<float> get_cpu_history() const;
    std::vector<float> get_mem_history() const;
    std::vector<float> get_gpu_history() const;
    
    void set_update_interval(float interval);
    void set_history_size(int size);
    
    const CPUData& get_cpu() const;
    const MemoryData& get_memory() const;
    const GPUData& get_gpu() const;
    const DiskData& get_disk() const;
    const NetworkData& get_network() const;
    const std::vector<ProcessInfo>& get_processes() const;
};