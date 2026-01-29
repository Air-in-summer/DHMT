#ifndef COTCO_H
#define COTCO_H

#include "../models/Mesh.h"
#include <glm/glm.hpp>

/**
 * Cột cờ (Flag Pole) với lá cờ Việt Nam
 * V2.0-Beta: With animation support
 */
class CotCo
{
public:
    Mesh *pole;     // Cột cờ hình trụ
    Mesh *flag;     // Lá cờ (hình phẳng)
    Mesh *base;     // Bệ cột cờ
    glm::vec3 position;

    CotCo(glm::vec3 pos);
    ~CotCo();

    // V2.0-Beta: Hoạt ảnh
    void update(float deltaTime);
    glm::vec3 getFlagPosition(); // Lấy vị trí lá cờ ở độ cao hiện tại
    glm::mat4 getFlagTransform(); // Ma trận biến đổi (bao gồm hiệu ứng sóng)
    
    void raiseFlag();  // Bắt đầu hiệu ứng kéo cờ lên
    void lowerFlag();  // Bắt đầu hiệu ứng hạ cờ xuống

private:
    // Trạng thái Animation
    float waveTime;        // Dùng cho chuyển động sóng (sin)
    float flagHeight;      // 0.0 (hạ xuống) đến 1.0 (kéo lên)
    bool isRaising;
    bool isLowering;
    float animationSpeed;  // Tốc độ thay đổi độ cao
};

#endif
