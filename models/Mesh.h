#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

// Cấu trúc Vertex đại diện cho một đỉnh trong không gian 3D
struct Vertex {
    glm::vec3 Position;   // Vị trí (x, y, z)
    glm::vec3 Normal;     // Pháp tuyến (để tính ánh sáng)
    glm::vec2 TexCoords;  // Tọa độ Texture (u, v)
    
    // Constructor
    Vertex(glm::vec3 pos, glm::vec3 norm = glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2 tex = glm::vec2(0.0f))
        : Position(pos), Normal(norm), TexCoords(tex) {}
};

class Mesh {
public:
    // Dữ liệu lưới
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    
    // Các buffer OpenGL
    GLuint VAO; // Vertex Array Object
    GLuint VBO; // Vertex Buffer Object
    GLuint EBO; // Element Buffer Object
    
    // Constructor nhận danh sách đỉnh và chỉ số
    Mesh(std::vector<Vertex> verts, std::vector<GLuint> idx);
    ~Mesh();
    
    // Hàm vẽ lưới ra màn hình
    void draw();
    
private:
    // Thiết lập các buffer (VAO, VBO, EBO)
    void setupMesh();
};

#endif
