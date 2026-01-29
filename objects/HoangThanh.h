#ifndef HOANG_THANH_H
#define HOANG_THANH_H

#include "../models/Mesh.h"
#include "../rendering/Shader.h"
#include <glm/glm.hpp>
#include <vector>

class HoangThanh {
public:
    std::vector<Mesh*> meshes;
    glm::vec3 position;
    
    HoangThanh(glm::vec3 pos = glm::vec3(0.0f));
    ~HoangThanh();
    
    void draw(Shader& shader);
    
    // Các hằng số kích thước
    // Tầng 1
    static constexpr float FLOOR1_WIDTH = 52.0f;
    static constexpr float FLOOR1_HEIGHT = 14.0f;
    static constexpr float FLOOR1_DEPTH = 24.0f;
    static constexpr float GATE1_WIDTH = 3.5f;
    static constexpr float GATE1_HEIGHT = FLOOR1_HEIGHT * 0.5f;
    
    // Tầng 2
    static constexpr float FLOOR2_WIDTH = 17.33f; // 52.0 / 3.0
    static constexpr float FLOOR2_HEIGHT = 8.0f;
    static constexpr float FLOOR2_DEPTH = 18.0f;  // 24.0 * 0.75
    static constexpr float GATE2_HEIGHT = FLOOR2_HEIGHT * 0.5f;
    static constexpr float GATE2_WIDTH = (FLOOR2_WIDTH * 0.3f) * 2.0f/3.0f;
    
    // Tầng 3
    static constexpr float FLOOR3_WIDTH = 7.0f;
    static constexpr float FLOOR3_HEIGHT = 6.0f;
    static constexpr float FLOOR3_DEPTH = 10.0f;
    static constexpr float GATE3_HEIGHT = 3.0f;   // 50% of FLOOR3_HEIGHT
    static constexpr float GATE3_WIDTH = 2.8f;    // 0.4 * FLOOR3_WIDTH

    // Mái
    static constexpr float ROOF1_HEIGHT = 2.0f;
    static constexpr float ROOF2_HEIGHT = 1.5f;

    // Tường Hậu (Tường sau)
    static constexpr float SIDE_WALL_LENGTH = 44.0f;
    static constexpr float BACK_WALL_WIDTH = 68.0f;
    static constexpr float BACK_GATE_WIDTH = 3.5f;
    static constexpr float BACK_GATE_HEIGHT = 7.0f;

    // Tường Hào Hai Bên
    static constexpr float SIDE_MOAT_WALL_WIDTH = (200.0f - FLOOR1_WIDTH) / 2.0f;
    static constexpr float LOW_WALL_HEIGHT = FLOOR1_HEIGHT * 0.65f;
    static constexpr float TOWER_HEIGHT = FLOOR1_HEIGHT;
    static constexpr float SIDE_WALL_DEPTH = 8.0f;
    static constexpr float SIDE_GATE_WIDTH = 7.0f;
    static constexpr float TOWER_WIDTH = 3.0f;
    static constexpr float LINTEL_HEIGHT = 7.0f;

    // Mái Cổng Hào
    static constexpr float MOAT_ROOF1_HEIGHT = 3.0f;
    static constexpr float MOAT_ROOF2_HEIGHT = 2.2f;
    
private:
    void createMainWall(); // Tầng 1 (đã gộp vào createFloors nhưng giữ prototype nếu cần)
    void createFloors();   // Tạo 3 tầng
    void createBackWalls(); // Tạo tường sau và tường bên cho kín tầng 1
    void createRoof();     // Tạo mái
    void createMoatGateRoofs(); // Tạo mái cổng hào
};

#endif
