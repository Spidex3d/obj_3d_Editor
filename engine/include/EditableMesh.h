#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

struct SimpleVertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

class EditableMesh {
public:
    EditableMesh();
    ~EditableMesh();

    // CPU-side access
    std::vector<SimpleVertex>& Vertices() { return m_vertices; }
    std::vector<unsigned int>& Indices() { return m_indices; }

    // Modify CPU data
    int AddVertex(const glm::vec3& p, const glm::vec3& n = glm::vec3(0.0f), const glm::vec2& uv = glm::vec2(0.0f));
    void AddTriangle(unsigned int a, unsigned int b, unsigned int c);
    void Clear();

    // Recompute per-vertex normals (smooth)
    void RecomputeNormals();

    // GPU: upload or update buffers (call after changing CPU data)
    void UploadToGPU();      // creates or updates VAO/VBO/EBO
    void UpdateGPUData();    // calls glBufferSubData for faster updates when counts unchanged

    // Rendering
    void Draw(); // binds VAO and issues draw call

    // Export
    bool ExportOBJ(const std::string& path) const;

    // Helpers
    bool HasGPU() const { return m_vao != 0; }

private:
    std::vector<SimpleVertex> m_vertices;
    std::vector<unsigned int> m_indices;

    // GL resources
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
};
