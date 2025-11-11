#pragma once

#include "HardwareMonitor.h"
#include "Browser.h"
#include "Settings.h"
#include <glm/glm.hpp>
#include <imgui.h>

// Forward declaration
class Camera;

namespace UI {
    // Helper function to convert 3D world position to 2D screen position
    bool world_to_screen(const glm::vec3& world_pos, const glm::mat4& view, 
                        const glm::mat4& projection, int screen_width, 
                        int screen_height, ImVec2& screen_pos);
    
    // Custom spinner widget
    void Spinner(const char* label, float radius, float thickness, ImU32 color);
    
    // Panel rendering functions
    void render_hardware_panel(const HardwareMonitor& hw, float fps, const AppSettings& settings);
    void render_settings_panel(HardwareMonitor& hw, Camera& camera, AppSettings& settings);
    void render_browser_panel(BrowserState& browser_state);
    void render_help_window(AppSettings& settings);
    void render_screen_hud(const AppSettings& settings, bool mouse_captured, 
                           bool show_hud, bool show_settings, BrowserState& browser_state);
    
    // Main world-space UI rendering
    void render_world_space_ui(const HardwareMonitor& hw, float fps,
                              const glm::mat4& view, const glm::mat4& projection,
                              int screen_width, int screen_height,
                              bool show_hud, bool show_settings,
                              BrowserState& browser_state, AppSettings& settings,
                              Camera& camera);
}
