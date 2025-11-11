#pragma once

#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

class Camera {
public:
    glm::vec3 position = glm::vec3(0.0f, 2.0f, 5.0f);
    glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    float yaw = -90.0f;
    float pitch = 0.0f;
    float speed = 5.0f;
    float sensitivity = 0.1f;
    
    static constexpr float collision_radius = 0.2f;
    
    bool check_cube_collision(const glm::vec3& next_pos);
    void process_keyboard(GLFWwindow* window, float delta_time);
    void process_mouse(float xoffset, float yoffset, bool invert_x, bool invert_y);
    glm::mat4 get_view_matrix() const;
};