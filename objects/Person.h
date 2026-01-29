#ifndef PERSON_H
#define PERSON_H

#include <glm/glm.hpp>
#include <vector>
#include "../models/Mesh.h"

class Person {
public:
    glm::vec3 position;     // Vị trí hiện tại
    glm::vec3 velocity;     // Vận tốc di chuyển (vector)
    float radius;           // Bán kính va chạm
    float speed;            // Tốc độ di chuyển nền
    float height;           // Chiều cao
    float animationTime;    // Thời gian để tính toán animation đi bộ
    
    // Các bộ phận cơ thể (Mesh riêng biệt để animate)
    Mesh* head;
    Mesh* torso;
    Mesh* leftArm;
    Mesh* rightArm;
    Mesh* leftLeg;
    Mesh* rightLeg;
    
    Person(glm::vec3 startPos, float moveSpeed = 2.0f);
    ~Person();
    
    // Cập nhật vị trí và animation
    void update(float deltaTime, const std::vector<glm::vec3>& obstacles, 
                const std::vector<glm::vec4>& rectangularObstacles);
    
    // Kiểm tra va chạm với môi trường
    bool checkCollision(glm::vec3 newPos, const std::vector<glm::vec3>& obstacles,
                       const std::vector<glm::vec4>& rectangularObstacles);
    void changeDirection();
    float getWalkingAngle() const;  // Get current rotation based on velocity
    
private:
    void createMesh();
};

#endif
