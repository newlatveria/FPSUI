#include "Settings.h"

void AppSettings::reset_to_defaults() {
    show_fps = true;
    show_cpu = true;
    show_memory = true;
    show_gpu = true;
    show_disk = true;
    show_network = true;
    show_graphs = true;
    show_help = false;
    fullscreen = false;
    ui_scale = 1.0f;
    update_interval = 1.0f;
    graph_history_size = 60;
    invert_mouse_x = false;
    invert_mouse_y = false;
}