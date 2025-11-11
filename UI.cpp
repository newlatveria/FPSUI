#include "UI.h"
#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <cstring>

namespace UI {

bool world_to_screen(const glm::vec3& world_pos, const glm::mat4& view,
                    const glm::mat4& projection, int screen_width,
                    int screen_height, ImVec2& screen_pos) {
    glm::mat4 model = glm::mat4(1.0f);
    glm::vec4 clip_space = projection * view * model * glm::vec4(world_pos, 1.0f);
    
    if (clip_space.w < 0.1f) return false;
    
    glm::vec3 ndc = glm::vec3(clip_space) / clip_space.w;
    
    if (ndc.x < -1.5f || ndc.x > 1.5f || ndc.y < -1.5f || ndc.y > 1.5f) {
        return false;
    }
    
    screen_pos.x = (ndc.x + 1.0f) * 0.5f * screen_width;
    screen_pos.y = screen_height - ((ndc.y + 1.0f) * 0.5f * screen_height);
    
    return true;
}

void Spinner(const char* label, float radius, float thickness, ImU32 color) {
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    
    float time = static_cast<float>(ImGui::GetTime());
    int num_segments = 30;
    float start_angle = time * 8.0f;
    
    ImVec2 centre = ImVec2(pos.x + radius, pos.y + radius);
    
    for (int i = 0; i < num_segments; i++) {
        float a = start_angle + (i * 2.0f * 3.14159f / num_segments);
        float alpha = 1.0f - static_cast<float>(i) / num_segments;
        ImU32 col = ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, alpha));
        
        float x = centre.x + cos(a) * radius;
        float y = centre.y + sin(a) * radius;
        
        draw_list->AddCircleFilled(ImVec2(x, y), thickness, col);
    }
    
    ImGui::Dummy(ImVec2(radius * 2, radius * 2));
}

void render_hardware_panel(const HardwareMonitor& hw, float fps, const AppSettings& settings) {
    const ImVec4 HEADER_COLOR = ImVec4(0.0f, 0.8f, 1.0f, 1.0f);
    
    ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "NORTH WALL DISPLAY: System Metrics");
    ImGui::Separator();
    
    if (settings.show_fps) {
        ImGui::TextColored(HEADER_COLOR, "SYSTEM PERFORMANCE");
        ImGui::Separator();
        ImGui::Text("FPS: "); ImGui::SameLine();
        ImVec4 fps_color = fps >= 60 ? ImVec4(0, 1, 0, 1) : fps >= 30 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
        ImGui::TextColored(fps_color, "%.0f (Avg: %.1f)", fps, hw.get_average_fps());
        
        if (settings.show_graphs) {
            auto fps_hist = hw.get_fps_history();
            if (!fps_hist.empty()) {
                ImGui::PlotLines("##FPSPlot", fps_hist.data(), fps_hist.size(), 0, "FPS History", 0.0f, 120.0f, ImVec2(-1, 40));
            }
        }
        ImGui::Spacing();
    }
    
    if (settings.show_cpu) {
        const auto& cpu = hw.get_cpu();
        ImGui::TextColored(HEADER_COLOR, "CPU (%d Cores @ %d MHz)", cpu.cores, cpu.freq);
        ImGui::Separator();
        
        ImGui::Text("Usage: "); ImGui::SameLine();
        ImVec4 cpu_color = cpu.usage < 70 ? ImVec4(0, 1, 0, 1) : cpu.usage < 90 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
        ImGui::TextColored(cpu_color, "%.1f%%", cpu.usage);
        
        ImGui::Text("Temp: "); ImGui::SameLine();
        ImVec4 temp_color = cpu.temp < 70 ? ImVec4(0.5, 1, 0.5, 1) : cpu.temp < 85 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
        ImGui::TextColored(temp_color, "%.0f°C", cpu.temp);
        
        if (settings.show_graphs) {
            auto cpu_hist = hw.get_cpu_history();
            if (!cpu_hist.empty()) {
                ImGui::PlotLines("##CPUPlot", cpu_hist.data(), cpu_hist.size(), 0, "CPU Usage History", 0.0f, 100.0f, ImVec2(-1, 40));
            }
        }
        ImGui::Spacing();
    }
    
    if (settings.show_memory) {
        const auto& mem = hw.get_memory();
        ImGui::TextColored(HEADER_COLOR, "MEMORY");
        ImGui::Separator();
        ImGui::Text("Usage: "); ImGui::SameLine();
        ImVec4 mem_color = mem.percent < 70 ? ImVec4(0, 1, 0, 1) : mem.percent < 90 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
        ImGui::TextColored(mem_color, "%.1f%%", mem.percent);
        ImGui::Text("Used: %d MB / %d MB (Free: %d MB)", mem.used, mem.total, mem.free);
        
        if (settings.show_graphs) {
            auto mem_hist = hw.get_mem_history();
            if (!mem_hist.empty()) {
                ImGui::PlotLines("##MemPlot", mem_hist.data(), mem_hist.size(), 0, "Memory Usage History", 0.0f, 100.0f, ImVec2(-1, 40));
            }
        }
        ImGui::Spacing();
    }
    
    if (settings.show_gpu) {
        const auto& gpu = hw.get_gpu();
        ImGui::TextColored(HEADER_COLOR, "GPU");
        ImGui::Separator();
        if (gpu.available) {
            ImGui::Text("Usage: "); ImGui::SameLine();
            ImVec4 gpu_color = gpu.usage < 70 ? ImVec4(0, 1, 0, 1) : gpu.usage < 90 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
            ImGui::TextColored(gpu_color, "%d%%", gpu.usage);
            
            ImGui::Text("Temp: "); ImGui::SameLine();
            ImVec4 temp_color = gpu.temp < 75 ? ImVec4(0.5, 1, 0.5, 1) : gpu.temp < 85 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
            ImGui::TextColored(temp_color, "%d°C", gpu.temp);
            ImGui::Text("VRAM: %d MB / %d MB", gpu.mem_used, gpu.mem_total);
            
            if (settings.show_graphs) {
                auto gpu_hist = hw.get_gpu_history();
                if (!gpu_hist.empty()) {
                    ImGui::PlotLines("##GPUPlot", gpu_hist.data(), gpu_hist.size(), 0, "GPU Usage History", 0.0f, 100.0f, ImVec2(-1, 40));
                }
            }
        } else {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1), "N/A (No NVIDIA GPU detected)");
        }
        ImGui::Spacing();
    }
    
    if (settings.show_disk) {
        const auto& disk = hw.get_disk();
        ImGui::TextColored(HEADER_COLOR, "DISK");
        ImGui::Separator();
        ImGui::Text("Storage: "); ImGui::SameLine();
        ImVec4 disk_color = disk.usage < 80 ? ImVec4(0, 1, 0, 1) : disk.usage < 95 ? ImVec4(1, 1, 0, 1) : ImVec4(1, 0, 0, 1);
        ImGui::TextColored(disk_color, "%d%% Full", disk.usage);
        ImGui::Text("I/O Read: %.1f KB/s", disk.read);
        ImGui::Text("I/O Write: %.1f KB/s", disk.write);
        ImGui::Spacing();
    }
    
    if (settings.show_network) {
        const auto& net = hw.get_network();
        ImGui::TextColored(HEADER_COLOR, "NETWORK");
        ImGui::Separator();
        ImGui::Text("Down: %.1f KB/s", net.rx_rate);
        ImGui::Text("Up: %.1f KB/s", net.tx_rate);
        ImGui::Text("Total RX: %.1f MB | Total TX: %.1f MB", net.rx / 1024.0f / 1024.0f, net.tx / 1024.0f / 1024.0f);
    }
}

void render_settings_panel(HardwareMonitor& hw, Camera& camera, AppSettings& settings) {
    ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "EAST WALL DISPLAY: Application Settings");
    ImGui::Separator();
    
    if (ImGui::CollapsingHeader("UI & HUD Settings", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::TextColored(ImVec4(0, 0.8f, 1, 1), "Visible Statistics");
        ImGui::Separator();
        
        ImGui::Checkbox("Show FPS Stat", &settings.show_fps);
        ImGui::Checkbox("Show CPU Stat", &settings.show_cpu);
        ImGui::Checkbox("Show Memory Stat", &settings.show_memory);
        ImGui::Checkbox("Show GPU Stat", &settings.show_gpu);
        ImGui::Checkbox("Show Disk Stat", &settings.show_disk);
        ImGui::Checkbox("Show Network Stat", &settings.show_network);
        
        ImGui::Spacing();
        ImGui::Checkbox("Show Graphs in HUD", &settings.show_graphs);
        
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0, 0.8f, 1, 1), "Visual");
        ImGui::Separator();
        ImGui::SliderFloat("UI Scale", &settings.ui_scale, 0.5f, 2.0f, "%.1f");
        ImGui::GetIO().FontGlobalScale = settings.ui_scale;
    }
    
    if (ImGui::CollapsingHeader("Monitoring Performance", ImGuiTreeNodeFlags_DefaultOpen)) {
        float old_interval = settings.update_interval;
        ImGui::SliderFloat("Update Interval (seconds)", &settings.update_interval, 0.5f, 5.0f, "%.1f");
        if (old_interval != settings.update_interval) {
            hw.set_update_interval(settings.update_interval);
        }
        ImGui::TextDisabled("Lower = More responsive, Higher = Less CPU usage.");
        
        ImGui::Spacing();
        
        int old_history = settings.graph_history_size;
        ImGui::SliderInt("Graph History Size (samples)", &settings.graph_history_size, 10, 120);
        if (old_history != settings.graph_history_size) {
            hw.set_history_size(settings.graph_history_size);
        }
    }
    
    if (ImGui::CollapsingHeader("Camera Settings", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::TextDisabled("Note: Collision detection against the room walls/pedestal is active.");
        
        ImGui::SliderFloat("Movement Speed", &camera.speed, 1.0f, 20.0f, "%.1f");
        ImGui::SliderFloat("Mouse Sensitivity", &camera.sensitivity, 0.01f, 0.5f, "%.2f");
        
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0, 0.8f, 1, 1), "Mouse Axis Inversion");
        ImGui::Separator();
        ImGui::Checkbox("Invert Mouse X Axis (Left/Right)", &settings.invert_mouse_x);
        ImGui::Checkbox("Invert Mouse Y Axis (Up/Down)", &settings.invert_mouse_y);
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    
    if (ImGui::Button("Reset All to Defaults", ImVec2(-1, 0))) {
        settings.reset_to_defaults();
        camera.speed = 5.0f;
        camera.sensitivity = 0.1f;
        ImGui::GetIO().FontGlobalScale = 1.0f;
        hw.set_update_interval(settings.update_interval);
        hw.set_history_size(settings.graph_history_size);
    }
}

void render_browser_panel(BrowserState& browser_state) {
    ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "WEST WALL DISPLAY: Simple Web Browser");
    ImGui::Separator();
    
    ImGui::TextColored(ImVec4(0.2f, 0.9f, 1.0f, 1), "Address Bar");
    ImGui::Separator();
    
    char url_buffer[512];
    strncpy(url_buffer, browser_state.url_buffer.c_str(), sizeof(url_buffer) - 1);
    url_buffer[sizeof(url_buffer) - 1] = '\0';
    
    ImGui::SetNextItemWidth(-120);
    bool enter_pressed = ImGui::InputText
    ("##url", url_buffer, sizeof(url_buffer), 
                                         ImGuiInputTextFlags_EnterReturnsTrue);
    
    browser_state.url_buffer = url_buffer;
    
    ImGui::SameLine();
    bool load_clicked = ImGui::Button("Load", ImVec2(100, 0));
    
    if (enter_pressed || load_clicked) {
        if (!browser_state.url_buffer.empty()) {
            Browser::load_url_async(browser_state, browser_state.url_buffer);
        }
    }
    
    ImGui::Spacing();
    
    ImGui::Text("Quick Links:");
    ImGui::SameLine();
    if (ImGui::SmallButton("Google")) {
        browser_state.url_buffer = "https://www.google.com";
        Browser::load_url_async(browser_state, "https://www.google.com");
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("GitHub")) {
        browser_state.url_buffer = "https://github.com";
        Browser::load_url_async(browser_state, "https://github.com");
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Reddit")) {
        browser_state.url_buffer = "https://old.reddit.com";
        Browser::load_url_async(browser_state, "https://old.reddit.com");
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("HN")) {
        browser_state.url_buffer = "https://news.ycombinator.com";
        Browser::load_url_async(browser_state, "https://news.ycombinator.com");
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    
    if (!browser_state.current_url.empty()) {
        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1), "Current: %s", browser_state.current_url.c_str());
    }
    
    if (browser_state.is_loading) {
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1), "Loading... Please wait.");
        ImGui::SameLine();
        Spinner("##spinner", 10, 3, ImGui::GetColorU32(ImGuiCol_Text));
    }
    
    ImGui::Separator();
    
    ImGui::BeginChild("ContentArea", ImVec2(0, 0), true, ImGuiWindowFlags_HorizontalScrollbar);
    ImGui::TextWrapped("%s", browser_state.page_content.c_str());
    ImGui::EndChild();
}

void render_help_window(AppSettings& settings) {
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f),
                           ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(500, 500), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Help (F1 to close)", &settings.show_help, ImGuiWindowFlags_NoCollapse)) {
        ImGui::TextColored(ImVec4(0.2f, 0.9f, 1.0f, 1), "FPS Hardware Monitor - Controls & Info");
        ImGui::Separator();
        
        ImGui::Text("Movement & Interaction");
        ImGui::Indent();
        ImGui::BulletText("WASD - Move around (Collision Active)");
        ImGui::BulletText("Mouse - Look around");
        ImGui::BulletText("ESC - Toggle mouse capture (REQUIRED for clicking buttons!)");
        ImGui::Unindent();
        
        ImGui::Spacing();
        
        ImGui::Text("Interface & Panels (All Panels are now in World-Space)");
        ImGui::Indent();
        ImGui::BulletText("Use the bottom Screen-Space HUD for all toggles.");
        ImGui::BulletText("F1 - Toggle this help window");
        ImGui::BulletText("H - Toggle Main HUD (North Wall)");
        ImGui::BulletText("F2 - Toggle Settings Panel (East Wall)");
        ImGui::BulletText("F3 - Toggle Web Browser Panel (West Wall)");
        ImGui::BulletText("F11 - Toggle Fullscreen / Windowed Mode");
        ImGui::Unindent();
        
        ImGui::Spacing();
        
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1), "Color Coding (Load Levels):");
        ImGui::Indent();
        ImGui::BulletText("Green - Normal/Low Load");
        ImGui::BulletText("Yellow - Warning/Moderate Load");
        ImGui::BulletText("Red - Critical/High Load");
        ImGui::Unindent();
        
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1), "Web Browser:");
        ImGui::Indent();
        ImGui::BulletText("Text-based browser using curl");
        ImGui::BulletText("Enter URL and press Enter or click Load");
        ImGui::BulletText("Content is extracted from HTML");
        ImGui::BulletText("URLs are sanitized for security");
        ImGui::Unindent();
    }
    ImGui::End();
}

void render_screen_hud(const AppSettings& settings, bool mouse_captured,
                      bool show_hud, bool show_settings, BrowserState& browser_state) {
    const ImGuiWindowFlags HUD_FLAGS = ImGuiWindowFlags_NoDecoration |
                                      ImGuiWindowFlags_NoResize |
                                      ImGuiWindowFlags_NoMove |
                                      ImGuiWindowFlags_NoSavedSettings |
                                      ImGuiWindowFlags_NoBackground;
    
    ImGuiIO& io = ImGui::GetIO();
    float hud_height = 40.0f * settings.ui_scale;
    
    ImGui::SetNextWindowPos(ImVec2(0, io.DisplaySize.y - hud_height), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, hud_height), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.6f);
    
    if (ImGui::Begin("ScreenSpaceHUD", nullptr, HUD_FLAGS | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextColored(mouse_captured ? ImVec4(0, 1, 0, 1) : ImVec4(1, 0, 0, 1),
                          "Cursor: %s (ESC)", mouse_captured ? "Captured" : "Free");
        
        float button_width = 150.0f;
        float spacing = ImGui::GetStyle().ItemSpacing.x;
        float total_button_width = 5 * (button_width + spacing);
        float offset_x = ImGui::GetContentRegionAvail().x - total_button_width + spacing;
        
        ImGui::SameLine(offset_x);
        
        if (ImGui::Button(settings.fullscreen ? "F11: Windowed" : "F11: Fullscreen", ImVec2(button_width, 0))) {
            // This is handled in main.cpp key callback
        }
        ImGui::SameLine();
        
        if (ImGui::Button(settings.show_help ? "F1: Hide Help" : "F1: Show Help", ImVec2(button_width, 0))) {
            // This is handled in main.cpp key callback
        }
        ImGui::SameLine();
        
        if (ImGui::Button(show_hud ? "H: Hide World HUD" : "H: Show World HUD", ImVec2(button_width, 0))) {
            // This is handled in main.cpp key callback
        }
        ImGui::SameLine();
        
        if (ImGui::Button(show_settings ? "F2: Hide Settings" : "F2: Show Settings", ImVec2(button_width, 0))) {
            // This is handled in main.cpp key callback
        }
        ImGui::SameLine();
        
        if (ImGui::Button(browser_state.show_browser ? "F3: Hide Browser" : "F3: Show Browser", ImVec2(button_width, 0))) {
            // This is handled in main.cpp key callback
        }
    }
    ImGui::End();
}

void render_world_space_ui(const HardwareMonitor& hw, float fps,
                           const glm::mat4& view, const glm::mat4& projection,
                           int screen_width, int screen_height,
                           bool show_hud, bool show_settings,
                           BrowserState& browser_state, AppSettings& settings,
                           Camera& camera) {
    const ImGuiWindowFlags PANEL_FLAGS = ImGuiWindowFlags_NoDecoration |
                                        ImGuiWindowFlags_NoSavedSettings |
                                        ImGuiWindowFlags_NoFocusOnAppearing |
                                        ImGuiWindowFlags_NoMove |
                                        ImGuiWindowFlags_NoResize;
    
    if (!show_hud) return;
    
    // Hardware Monitor Panel (North Wall)
    glm::vec3 world_pos_combined = glm::vec3(0.0f, 5.0f, -9.9f);
    ImVec2 screen_pos;
    
    if (world_to_screen(world_pos_combined, view, projection, screen_width, screen_height, screen_pos)) {
        ImGui::SetNextWindowSize(ImVec2(350.0f, 800.0f), ImGuiCond_Always);
        ImGui::SetNextWindowPos(screen_pos, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowBgAlpha(0.9f);
        
        if (ImGui::Begin("HardwareReadout_Combined", nullptr, PANEL_FLAGS | ImGuiWindowFlags_NoScrollbar)) {
            render_hardware_panel(hw, fps, settings);
        }
        ImGui::End();
    }
    
    // Settings Panel (East Wall)
    if (show_settings) {
        glm::vec3 world_pos_settings = glm::vec3(9.9f, 5.0f, 0.0f);
        
        if (world_to_screen(world_pos_settings, view, projection, screen_width, screen_height, screen_pos)) {
            ImGui::SetNextWindowSize(ImVec2(350.0f, 550.0f), ImGuiCond_Always);
            ImGui::SetNextWindowPos(screen_pos, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowBgAlpha(0.9f);
            
            bool temp_show_settings = show_settings;
            if (ImGui::Begin("SettingsPanel_World (F2 to close)", &temp_show_settings,
                           ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize)) {
                render_settings_panel(const_cast<HardwareMonitor&>(hw), camera, settings);
            }
            ImGui::End();
        }
    }
    
    // Browser Panel (West Wall)
    if (browser_state.show_browser) {
        glm::vec3 world_pos_browser = glm::vec3(-9.9f, 5.0f, 0.0f);
        
        if (world_to_screen(world_pos_browser, view, projection, screen_width, screen_height, screen_pos)) {
            ImGui::SetNextWindowSize(ImVec2(700.0f, 800.0f), ImGuiCond_Always);
            ImGui::SetNextWindowPos(screen_pos, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowBgAlpha(0.9f);
            
            if (ImGui::Begin("WebBrowserPanel_World (F3 to close)", &browser_state.show_browser,
                           ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize)) {
                render_browser_panel(browser_state);
            }
            ImGui::End();
        }
    }
}

} // namespace UI