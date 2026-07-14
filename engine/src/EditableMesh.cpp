#include "EditableMesh.h"
#include <fstream>
#include <iostream>

EditableMesh::EditableMesh() = default;

EditableMesh::~EditableMesh()
{
    if (m_ebo) glDeleteBuffers(1, &m_ebo);
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
}

int EditableMesh::AddVertex(const glm::vec3& p, const glm::vec3& n, const glm::vec2& uv)
{
    SimpleVertex v;
    v.pos = p;
    v.normal = n;
    v.uv = uv;
    m_vertices.push_back(v);
    return static_cast<int>(m_vertices.size() - 1);
}

void EditableMesh::AddTriangle(unsigned int a, unsigned int b, unsigned int c)
{
    m_indices.push_back(a);
    m_indices.push_back(b);
    m_indices.push_back(c);
}

void EditableMesh::Clear()
{
    m_vertices.clear();
    m_indices.clear();
}

void EditableMesh::RecomputeNormals()
{
    // zero normals
    for (auto& v : m_vertices) v.normal = glm::vec3(0.0f);

    // accumulate face normals
    for (size_t i = 0; i + 2 < m_indices.size(); i += 3) {
        unsigned int ia = m_indices[i + 0];
        unsigned int ib = m_indices[i + 1];
        unsigned int ic = m_indices[i + 2];
        if (ia >= m_vertices.size() || ib >= m_vertices.size() || ic >= m_vertices.size()) continue;
        glm::vec3 a = m_vertices[ia].pos;
        glm::vec3 b = m_vertices[ib].pos;
        glm::vec3 c = m_vertices[ic].pos;
        glm::vec3 n = glm::normalize(glm::cross(b - a, c - a));
        if (!glm::isnan(n.x)) {
            m_vertices[ia].normal += n;
            m_vertices[ib].normal += n;
            m_vertices[ic].normal += n;
        }
    }

    // normalize
    for (auto& v : m_vertices) {
        if (glm::length(v.normal) > 0.0f) v.normal = glm::normalize(v.normal);
        else v.normal = glm::vec3(0.0f, 1.0f, 0.0f);
    }
}

void EditableMesh::UploadToGPU()
{
    // Interleaved layout: pos(3f) normal(3f) uv(2f) = 8 floats per vertex
    const GLsizei stride = sizeof(SimpleVertex);

    if (m_vao == 0) {
        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);
    }

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(SimpleVertex),
        m_vertices.empty() ? nullptr : m_vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(unsigned int),
        m_indices.empty() ? nullptr : m_indices.data(), GL_STATIC_DRAW);

    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(SimpleVertex, pos));
    // normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(SimpleVertex, normal));
    // uv
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(SimpleVertex, uv));

    glBindVertexArray(0);
    // leave buffers bound/unbound clean
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EditableMesh::UpdateGPUData()
{
    if (!m_vao || !m_vbo || !m_ebo) {
        UploadToGPU();
        return;
    }

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, m_vertices.size() * sizeof(SimpleVertex),
        m_vertices.empty() ? nullptr : m_vertices.data());

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, m_indices.size() * sizeof(unsigned int),
        m_indices.empty() ? nullptr : m_indices.data());

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EditableMesh::Draw()
{
    if (!m_vao) return;
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, (GLsizei)m_indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

bool EditableMesh::ExportOBJ(const std::string& path) const
{
    std::ofstream f(path);
    if (!f.is_open()) return false;

    // write vertices
    for (const auto& v : m_vertices) {
        f << "v " << v.pos.x << " " << v.pos.y << " " << v.pos.z << "\n";
    }
    // write uvs
    for (const auto& v : m_vertices) {
        f << "vt " << v.uv.x << " " << v.uv.y << "\n";
    }
    // write normals
    for (const auto& v : m_vertices) {
        f << "vn " << v.normal.x << " " << v.normal.y << " " << v.normal.z << "\n";
    }
    // faces (1-based indices)
    for (size_t i = 0; i + 2 < m_indices.size(); i += 3) {
        unsigned int a = m_indices[i + 0] + 1;
        unsigned int b = m_indices[i + 1] + 1;
        unsigned int c = m_indices[i + 2] + 1;
        // write v/vt/vn triplets
        f << "f " << a << "/" << a << "/" << a << " "
            << b << "/" << b << "/" << b << " "
            << c << "/" << c << "/" << c << "\n";
    }
    f.close();
    return true;
}