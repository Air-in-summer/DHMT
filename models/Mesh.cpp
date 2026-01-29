#include "Mesh.h"

// Constructor: Khởi tạo Mesh với danh sách Vertex và Index
Mesh::Mesh(std::vector<Vertex> verts, std::vector<GLuint> idx)
    : vertices(verts), indices(idx), VAO(0), VBO(0), EBO(0)
{
    setupMesh(); // Thiết lập buffer ngay khi khởi tạo
}

// Destructor: Giải phóng tài nguyên OpenGL
Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

// Thiết lập VAO, VBO, EBO và cấu hình attribute pointer
void Mesh::setupMesh()
{
    // Tạo các buffer
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    glBindVertexArray(VAO);
    
    // Nạp dữ liệu vào VBO (Vertex Buffer)
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);
    
    // Nạp dữ liệu vào EBO (Element Buffer)
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), &indices[0], GL_STATIC_DRAW);
    
    // Cấu hình Vertex Attribute 0: Position (Vị trí)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    
    // Cấu hình Vertex Attribute 1: Normal (Pháp tuyến)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
    
    // Cấu hình Vertex Attribute 2: TexCoords (Tọa độ Texture)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));
    
    glBindVertexArray(0); // Unbind VAO
}

// Vẽ Mesh sử dụng glDrawElements
void Mesh::draw()
{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
