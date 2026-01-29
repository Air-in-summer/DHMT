#ifndef LANTERN_H
#define LANTERN_H

#include <glm/glm.hpp>
#include "../models/Mesh.h"
#include "../rendering/Shader.h"

class Lantern {
public:
    glm::vec3 position; // Vị trí (gốc tọa độ của đèn)
    glm::vec3 color;    // Màu sắc ánh sáng
    
    // Constructor
    Lantern(glm::vec3 pos, glm::vec3 col);
    
    // Hàm vẽ đèn lồng sử dụng các mesh body/pole/cap chia sẻ
    void render(Shader& shader, Mesh* pole, Mesh* body, Mesh* cap);
};

#endif
