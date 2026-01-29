#include "Person.h"
#include "../models/Primitives.h"
#include <cstdlib>
#include <cmath>

Person::Person(glm::vec3 startPos, float moveSpeed) {
    position = startPos;
    speed = moveSpeed;
    radius = 0.5f;
    height = 1.8f;
    animationTime = 0.0f;
    
    // Hướng ban đầu ngẫu nhiên
    float angle = (rand() % 360) * 3.14159f / 180.0f;
    velocity = glm::vec3(std::cos(angle), 0.0f, std::sin(angle)) * speed;
    
    createMesh();
}

Person::~Person() {
    delete head;
    delete torso;
    delete leftArm;
    delete rightArm;
    delete leftLeg;
    delete rightLeg;
}

void Person::createMesh() {
    // Đầu: hình cầu (bán kính 0.15m)
    head = Primitives::createSphere(0.15f, 12, 12);
    
    // Thân: hình hộp (rộng 0.4m, cao 0.6m, sâu 0.25m)
    torso = Primitives::createBox(0.4f, 0.6f, 0.25f);
    
    // Tay: hình trụ (bán kính 0.08m, dài 0.5m)
    leftArm = Primitives::createCylinder(0.08f, 0.5f, 8);
    rightArm = Primitives::createCylinder(0.08f, 0.5f, 8);
    
    // Chân: hình trụ (bán kính 0.1m, dài 0.7m)
    leftLeg = Primitives::createCylinder(0.1f, 0.7f, 8);
    rightLeg = Primitives::createCylinder(0.1f, 0.7f, 8);
}

void Person::update(float deltaTime, const std::vector<glm::vec3>& obstacles,
                   const std::vector<glm::vec4>& rectangularObstacles) {
    // Cập nhật thời gian hoạt ảnh
    animationTime += deltaTime * 5.0f;  // Tăng tốc hoạt ảnh
    
    // Tính vị trí mới
    glm::vec3 newPos = position + velocity * deltaTime;
    
    // Kiểm tra va chạm
    if (checkCollision(newPos, obstacles, rectangularObstacles)) {
        changeDirection();
        newPos = position + velocity * deltaTime;
    }
    
    position = newPos;
}

float Person::getWalkingAngle() const {
    // Tính góc xoay dựa trên hướng vận tốc
    // Sử dụng atan2(x, z) để khớp với hệ tọa độ OpenGL và định hướng mô hình
    return std::atan2(velocity.x, velocity.z);
}

bool Person::checkCollision(glm::vec3 newPos, const std::vector<glm::vec3>& obstacles,
                           const std::vector<glm::vec4>& rectangularObstacles) {
    // Kiểm tra biên giới hạn của cảnh
    if (newPos.x < -95.0f || newPos.x > 95.0f || newPos.z < -70.0f || newPos.z > 70.0f) {
        return true;
    }
    
    // Kiểm tra TẤT CẢ CÁC TƯỜNG (Chính + Bên) tại Z=0
    // Tổng chiều dài tường X: -100 (-26 - 74) đến +100 (26 + 74)
    // Độ dày tường xấp xỉ Z: -5 đến +5
    if (newPos.x > -100.0f && newPos.x < 100.0f && newPos.z > -5.0f && newPos.z < 5.0f) {
        // --- Tính toán Cổng Tường Chính (-26 đến 26) ---
        float wallWidth = 52.0f;
        float startX = -wallWidth/2;
        float gateWidth = 3.5f;
        float unitWidth = wallWidth / 11.0f;
        float gate1X = startX + unitWidth * 1;    // Main 1
        float gate2X = startX + unitWidth * 4;    // Main 2
        float gate3X = 0.0f;                      // Main Center
        float gate4X = startX + unitWidth * 7;    // Main 4
        float gate5X = startX + unitWidth * 10;   // Main 5
        
        bool inMain1 = (newPos.x > gate1X - gateWidth/2 && newPos.x < gate1X + gateWidth/2);
        bool inMain2 = (newPos.x > gate2X - gateWidth/2 && newPos.x < gate2X + gateWidth/2);
        bool inMain3 = (newPos.x > gate3X - gateWidth/2 && newPos.x < gate3X + gateWidth/2);
        bool inMain4 = (newPos.x > gate4X - gateWidth/2 && newPos.x < gate4X + gateWidth/2);
        bool inMain5 = (newPos.x > gate5X - gateWidth/2 && newPos.x < gate5X + gateWidth/2);
        
        // --- Tính toán Cổng Tường Bên (GIỜ LÀ MỘT CỔNG GIỮA MỖI BÊN) ---
        float sideWallWidth = 74.0f;
        float sideGateWidth = 7.0f; // Cổng bên rộng hơn
        float lGateX_centered = sideWallWidth / 2.0f; // 37.0 (ở giữa)
        
        // Bên Trái (-100 đến -26): Một cổng tại trung tâm
        float leftBaseX = -100.0f;
        float leftGateX = leftBaseX + lGateX_centered; // -100 + 37 = -63
        
        bool inLeftGate = (newPos.x > leftGateX - sideGateWidth/2 && newPos.x < leftGateX + sideGateWidth/2);
        
        // Bên Phải (26 đến 100): Một cổng tại trung tâm
        float rightBaseX = 26.0f;
        float rightGateX = rightBaseX + lGateX_centered; // 26 + 37 = 63
        
        bool inRightGate = (newPos.x > rightGateX - sideGateWidth/2 && newPos.x < rightGateX + sideGateWidth/2);
        
        // Chặn nếu KHÔNG nằm trong BẤT KỲ cổng nào
        if (!inMain1 && !inMain2 && !inMain3 && !inMain4 && !inMain5 &&
            !inLeftGate && !inRightGate) {
            return true;
        }
    }
    
    // Kiểm tra Cầu thang (Chặn như vật cản)
    // Cầu thang Trái 1: X xấp xỉ -36 (Phạm vi -38 đến -34), Z -14 đến -4
    if (newPos.x > -38.0f && newPos.x < -34.0f && newPos.z > -14.0f && newPos.z < -4.0f) {
        return true;
    }
    // Cầu thang Phải 1: X xấp xỉ 36 (Phạm vi 34 đến 38), Z -14 đến -4
    if (newPos.x > 34.0f && newPos.x < 38.0f && newPos.z > -14.0f && newPos.z < -4.0f) {
        return true;
    }
    for (const auto& obs : obstacles) {
        // obs.x = x position
        // obs.y = z position
        // obs.z = obstacle radius
        float dist = glm::length(glm::vec2(newPos.x - obs.x, newPos.z - obs.y));
        if (dist < radius + obs.z) { 
            return true;
        }
    }
    
    // Kiểm tra vật cản hình chữ nhật (bãi cỏ, v.v.)
    // Định dạng: vec4(tâm X, tâm Z, nửa rộng, nửa sâu)
    for (const auto& rect : rectangularObstacles) {
        float left = rect.x - rect.z;
        float right = rect.x + rect.z;
        float bottom = rect.y - rect.w;
        float top = rect.y + rect.w;
        
        if (newPos.x + radius > left && newPos.x - radius < right &&
            newPos.z + radius > bottom && newPos.z - radius < top) {
            return true;
        }
    }
    
    return false;
}

void Person::changeDirection() {
    // Hướng mới ngẫu nhiên
    float angle = (rand() % 360) * 3.14159f / 180.0f;
    velocity = glm::vec3(std::cos(angle), 0.0f, std::sin(angle)) * speed;
}
