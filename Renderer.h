#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Renderer {
private:
    GLuint shader_program;
    GLuint cube_vao;
    GLuint cube_vbo;
    
    GLuint compile_shader(GLenum type, const char* source);
    void create_cube_vao();
    
public:
    Renderer();
    ~Renderer();
    
    // Delete copy constructor and assignment operator
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    
    void render_cube(const glm::mat4& model, const glm::vec3& color, 
                    const glm::mat4& view, const glm::mat4& projection,
                    const glm::vec3& light_pos, const glm::vec3& view_pos);
    
    void render_scene(const glm::mat4& view, const glm::mat4& projection,
                     const glm::vec3& camera_pos);
};