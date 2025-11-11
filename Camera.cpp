#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

bool Camera::check_cube_collision(const glm::vec3& next_pos) {
    // Room boundaries: X, Z in [-10, 10], Y in [0, 10]
    constexpr float room_x_min = -10.0f;
    constexpr float room_x_max = 10.0f;
    constexpr float room_z_min = -10.0f;
    constexpr float room_z_max = 10.0f;
    constexpr float room_y_max = 10.0f;
    
    // Floor collision
    if (next_pos.y - collision_radius < 0.0f) {
        return true;
    }
    
    // Ceiling collision
    if (next_pos.y + collision_radius > room_y_max) {
        return true;
    }
    
    // Wall collisions (X-axis)
    if (next_pos.x - collision_radius < room_x_min || 
        next_pos.x + collision_radius > room_x_max) {
        return true;
    }
    
    // Wall collisions (Z-axis)
    if (next_pos.z - collision_radius < room_z_min || 
        next_pos.z + collision_radius > room_z_max) {
        return true;
    }
    
    // Center pedestal collision (1x1x1 cube)
    glm::vec3 pedestal_center = glm::vec3(0.0f, 0.5f, 0.0f);
    constexpr float pedestal_half_side = 0.5f;
    
    bool collision_x = next_pos.x + collision_radius > pedestal_center.x - pedestal_half_side &&
                       next_pos.x - collision_radius < pedestal_center.x + pedestal_half_side;
    
    bool collision_y = next_pos.y + collision_radius > pedestal_center.y - pedestal_half_side &&
                       next_pos.y - collision_radius < pedestal_center.y + pedestal_half_side;
    
    bool collision_z = next_pos.z + collision_radius > pedestal_center.z - pedestal_half_side &&
                       next_pos.z - collision_radius < pedestal_center.z + pedestal_half_side;
    
    if (collision_x && collision_y && collision_z) {
        return true;
    }
    
    return false;
}

void Camera::process_keyboard(GLFWwindow* window, float delta_time) {
    float velocity = speed * delta_time;
    glm::vec3 next_pos = position;
    glm::vec3 right = glm::normalize(glm::cross(front, up));
    glm::vec3 flat_front = glm::normalize(glm::vec3(front.x, 0.0f, front.z));
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        next_pos += flat_front * velocity;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        next_pos -= flat_front * velocity;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        next_pos -= right * velocity;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        next_pos += right * velocity;
    
    glm::vec3 delta = next_pos - position;
    glm::vec3 move_x = position + glm::vec3(delta.x, 0.0f, 0.0f);
    glm::vec3 move_z = position + glm::vec3(0.0f, 0.0f, delta.z);
    
    if (!check_cube_collision(move_x)) {
        position.x = move_x.x;
    }
    
    if (!check_cube_collision(move_z)) {
        position.z = move_z.z;
    }
    
    position.y = std::max(position.y, 0.0f + collision_radius);
}

void Camera::process_mouse(float xoffset, float yoffset, bool invert_x, bool invert_y) {
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    
    if (invert_x) xoffset *= -1.0f;
    if (invert_y) yoffset *= -1.0f;
    
    yaw += xoffset;
    pitch += yoffset;
    
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(direction);
}

glm::mat4 Camera::get_view_matrix() const {
    return glm::lookAt(position, position + front, up);
}