#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "HardwareMonitor.h"
#include "Camera.h"
#include "Browser.h"
#include "Settings.h"
#include "Renderer.h"
#include "UI.h"

// Application state
struct AppState {
    Camera camera;
    HardwareMonitor hw_monitor;
    AppSettings settings;
    BrowserState browser_state;
    Renderer renderer;
    
    bool show_hud = true;
    bool show_settings = false;
    bool mouse_captured = true;
    double last_x = 960;
    double last_y = 540;
    bool first_mouse = true;
    
    AppState() = default;
    
    // Delete copy constructor and assignment
    AppState(const AppState&) = delete;
    AppState& operator=(const AppState&) = delete;
};

// Global app state pointer for callbacks
AppState* g_app_state = nullptr;

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (!g_app_state || !g_app_state->mouse_captured) return;
    
    if (g_app_state->first_mouse) {
        g_app_state->last_x = xpos;
        g_app_state->last_y = ypos;
        g_app_state->first_mouse = false;
    }
    
    float xoffset = xpos - g_app_state->last_x;
    float yoffset = g_app_state->last_y - ypos;
    g_app_state->last_x = xpos;
    g_app_state->last_y = ypos;
    
    g_app_state->camera.process_mouse(xoffset, yoffset, 
                                     g_app_state->settings.invert_mouse_x,
                                     g_app_state->settings.invert_mouse_y);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (!g_app_state) return;
    
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        g_app_state->mouse_captured = !g_app_state->mouse_captured;
        glfwSetInputMode(window, GLFW_CURSOR,
                        g_app_state->mouse_captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
    
    if (key == GLFW_KEY_H && action == GLFW_PRESS) {
        g_app_state->show_hud = !g_app_state->show_hud;
    }
    
    if (key == GLFW_KEY_F1 && action == GLFW_PRESS) {
        g_app_state->settings.show_help = !g_app_state->settings.show_help;
    }
    
    if (key == GLFW_KEY_F2 && action == GLFW_PRESS) {
        g_app_state->show_settings = !g_app_state->show_settings;
    }
    
    if (key == GLFW_KEY_F3 && action == GLFW_PRESS) {
        g_app_state->browser_state.show_browser = !g_app_state->browser_state.show_browser;
    }
    
    if (key == GLFW_KEY_F11 && action == GLFW_PRESS) {
        g_app_state->settings.fullscreen = !g_app_state->settings.fullscreen;
        if (g_app_state->settings.fullscreen) {
            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);
            glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        } else {
            glfwSetWindowMonitor(window, nullptr, 100, 100, 1920, 1080, 0);
        }
    }
}

void print_startup_info() {
    std::cout << "FPS Hardware Monitor Started!" << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD        - Move around (with collision detection)" << std::endl;
    std::cout << "  Mouse       - Look around" << std::endl;
    std::cout << "  ESC         - Toggle mouse capture (Frees cursor for UI interaction)" << std::endl;
    std::cout << "  F1, H, F2, F3 - Toggle panels (buttons at screen bottom also work)" << std::endl;
    std::cout << "  F11         - Toggle fullscreen" << std::endl;
    std::cout << "=====================================" << std::endl;
}

int main() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(1920, 1080, 
                                         "FPS Hardware Monitor - Refactored", 
                                         nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSwapInterval(1);
    
    // Initialize GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return -1;
    }
    
    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    glEnable(GL_DEPTH_TEST);
    
    // Create application state
    AppState app_state;
    g_app_state = &app_state;
    
    float last_frame = 0.0f;
    
    print_startup_info();
    
    // Main loop
    while (!glfwWindowShouldClose(window)) {
        float current_frame = glfwGetTime();
        float delta_time = current_frame - last_frame;
        last_frame = current_frame;
        
        glfwPollEvents();
        
        // Update systems
        app_state.hw_monitor.update(delta_time);
        app_state.hw_monitor.add_fps_sample(io.Framerate);
        app_state.camera.process_keyboard(window, delta_time);
        
        // Get window dimensions
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        
        // Clear screen
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Setup matrices
        glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                                               static_cast<float>(display_w) / display_h,
                                               0.1f, 100.0f);
        glm::mat4 view = app_state.camera.get_view_matrix();
        
        // Render 3D scene
        app_state.renderer.render_scene(view, projection, app_state.camera.position);
        
        // Render ImGui UI
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Render world-space UIs
        UI::render_world_space_ui(app_state.hw_monitor, io.Framerate,
                                 view, projection, display_w, display_h,
                                 app_state.show_hud, app_state.show_settings,
                                 app_state.browser_state, app_state.settings,
                                 app_state.camera);
        
        // Render floating help window
        if (app_state.settings.show_help) {
            UI::render_help_window(app_state.settings);
        }
        
        // Render screen-space HUD
        UI::render_screen_hud(app_state.settings, app_state.mouse_captured,
                             app_state.show_hud, app_state.show_settings,
                             app_state.browser_state);
        
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(window);
    }
    
    // Cleanup
    g_app_state = nullptr;
    
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}