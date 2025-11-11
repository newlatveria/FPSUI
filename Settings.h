#pragma once

struct AppSettings {
    bool show_fps = true;
    bool show_cpu = true;
    bool show_memory = true;
    bool show_gpu = true;
    bool show_disk = true;
    bool show_network = true;
    bool show_graphs = true;
    bool show_help = false;
    bool fullscreen = false;
    float ui_scale = 1.0f;
    float update_interval = 1.0f;
    int graph_history_size = 60;
    bool invert_mouse_x = false;
    bool invert_mouse_y = false;
    
    void reset_to_defaults();
};