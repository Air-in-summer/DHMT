#include "Tree.h"
#include "../models/Primitives.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/vector_angle.hpp>

// Ensure M_PI is defined
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Tree::Tree(glm::vec3 pos, float treeScale, int randomSeed, TreeType treeType)
    : position(pos), scale(treeScale), seed(randomSeed), type(treeType)
{
    // Khởi tạo hạt giống ngẫu nhiên nếu được cung cấp
    if (seed != 0) std::srand(seed);
    else std::srand(1);

    // Chung: Tạo thân cây
    float randomH = 1.0f + ((std::rand() % 100) / 100.0f - 0.5f) * 0.4f;
    trunkHeight = 3.0f * scale * randomH;
    float trunkRadius = 0.25f * scale;
    trunk = Primitives::createCylinder(trunkRadius, trunkHeight, 12);
    
    if (type == CONICAL)
    {
        // Cây hình nón (kiểu Bonsai): Các hình cầu xếp chồng tạo thành nón tròn
        glm::vec3 trunkTop = glm::vec3(0.0f, trunkHeight, 0.0f);
        
        // Tham số hình nón (điều chỉnh cho tỷ lệ cân đối)
        float coneHeight = 2.5f * scale;
        float baseRadius = 1.0f * scale;
        int layers = 6;
        
        // Theo dõi hình cầu trước đó để tính toán lớp trên cùng
        float prevY = 0.0f;
        float prevRadius = 0.0f;
        
        // Tạo các hình cầu xếp chồng với bán kính giảm dần
        for(int i = 0; i < layers; i++)
        {
            float t = (float)i / (float)(layers - 1);
            float radius = baseRadius * (1.0f - t * 0.9f);
            float y;
            
            // Trường hợp đặc biệt cho hình cầu trên cùng: đặt tiếp tuyến với hình cầu trước
            if (i == layers - 1) {
                y = prevY + prevRadius + radius; // Nằm trên đỉnh hình cầu trước
            } else {
                y = coneHeight * t; // Chia đều khoảng cách cho các hình cầu khác
            }
            
            Mesh* sphere = Primitives::createSphere(radius, 12, 12);
            foliageParts.push_back(sphere);
            
            glm::mat4 sphereTransform = glm::mat4(1.0f);
            sphereTransform = glm::translate(sphereTransform, trunkTop + glm::vec3(0.0f, y, 0.0f));
            foliageTransforms.push_back(sphereTransform);
            
            prevY = y;
            prevRadius = radius;
        }
    }
    else // DECIDUOUS (cây phân nhánh gốc)
    {
        glm::vec3 trunkTop = glm::vec3(0.0f, trunkHeight, 0.0f);
        
        // Tạo các cành chính ngẫu nhiên (3 đến 5 cành)
        int numBranches = 3 + (std::rand() % 3);
        
        for(int i=0; i<numBranches; i++)
        {
            // Hướng ngẫu nhiên hơi hướng lên trên
            float x = ((std::rand() % 100) / 50.0f - 1.0f);
            float z = ((std::rand() % 100) / 50.0f - 1.0f);
            float y = 0.5f + ((std::rand() % 100) / 100.0f);
            
            glm::vec3 dir = glm::normalize(glm::vec3(x, y, z));
            float len = (2.0f + ((std::rand() % 100) / 100.0f)) * scale;
            
            createBranch(trunkTop, dir, len, trunkRadius * 0.8f, 2);
        }
        
        // Phần mở rộng trung tâm
        createBranch(trunkTop, glm::vec3(0.0f, 1.0f, 0.0f), 2.0f * scale, trunkRadius * 0.9f, 2);
    }
}

Tree::~Tree()
{
    delete trunk;
    for (auto branch : branches) delete branch;
    branches.clear();
    for (auto part : foliageParts) delete part;
    foliageParts.clear();
}

void Tree::createBranch(glm::vec3 startPos, glm::vec3 direction, float length, float radius, int depth)
{
    // Tạo mesh cành cây (hình trụ)
    Mesh *branchMesh = Primitives::createCylinder(radius, length, 8);
    branches.push_back(branchMesh);
    
    // Tính toán transform
    // Hình trụ có tâm tại gốc tọa độ.
    // Chúng ta muốn tâm của nó tại Start + Direction * Length/2.
    glm::vec3 centerPos = startPos + direction * (length * 0.5f);
    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::translate(transform, centerPos);
    
    // Xoay
    // createCylinder căn chỉnh theo trục Y (0,1,0).
    // Chúng ta muốn xoay Y thành 'direction'.
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    if (glm::abs(glm::dot(up, direction)) < 0.99f)
    {
        glm::vec3 axis = glm::cross(up, direction);
        float angle = glm::acos(glm::dot(up, direction));
        transform = glm::rotate(transform, angle, axis);
    }
    
    branchTransforms.push_back(transform);
    
    // Đệ quy hoặc Tán lá
    glm::vec3 endPos = startPos + direction * length;
    
    if (depth > 0)
    {
        // Phân nhánh ngẫu nhiên
        // Cành phụ 1
        float rx1 = ((std::rand() % 100) / 100.0f - 0.5f);
        float rz1 = ((std::rand() % 100) / 100.0f - 0.5f);
        glm::vec3 dir1 = glm::normalize(direction + glm::vec3(0.5f + rx1, 0.2f, 0.5f + rz1));
        
        createBranch(endPos, dir1, length * 0.7f, radius * 0.7f, depth - 1);
        
        // Cành phụ 2
        float rx2 = ((std::rand() % 100) / 100.0f - 0.5f);
        float rz2 = ((std::rand() % 100) / 100.0f - 0.5f);
        glm::vec3 dir2 = glm::normalize(direction + glm::vec3(-0.5f + rx2, 0.2f, -0.5f + rz2));
        
        createBranch(endPos, dir2, length * 0.7f, radius * 0.7f, depth - 1);
    }
    else
    {
        // Thêm cụm tán lá ở cuối
        for (int i = 0; i < 3; i++)
        {
            Mesh *leaf = Primitives::createSphere(0.8f * scale, 8, 8);
            foliageParts.push_back(leaf);
            
            glm::mat4 leafTransform = glm::mat4(1.0f);
            float ox = (i == 0) ? 0.0f : (i == 1 ? 0.5f : -0.5f);
            float oz = (i == 0) ? 0.0f : (i == 1 ? 0.5f : -0.5f);
            float oy = (i == 0) ? 0.5f : 0.0f;
            
            leafTransform = glm::translate(leafTransform, endPos + glm::vec3(ox, oy, oz) * scale);
            foliageTransforms.push_back(leafTransform);
        }
    }
}

void Tree::draw(Shader &shader, Texture *barkTex, Texture *leafTex)
{
    // Vẽ thân cây
    if (barkTex) barkTex->bind(0);
    shader.setBool("useTexture", true);
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::translate(model, glm::vec3(0.0f, trunkHeight * 0.5f, 0.0f)); // Tâm của thân (chiều cao phụ thuộc ngẫu nhiên)
    shader.setMat4("model", model);
    trunk->draw();
    
    // Vẽ cành cây
    for (size_t i = 0; i < branches.size(); i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        model = model * branchTransforms[i];
        shader.setMat4("model", model);
        branches[i]->draw();
    }
    
    // Vẽ tán lá
    if (leafTex) leafTex->bind(0);
    // useTexture is already true
    for (size_t i = 0; i < foliageParts.size(); i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        model = model * foliageTransforms[i];
        shader.setMat4("model", model);
        foliageParts[i]->draw();
    }
}

glm::mat4 Tree::getTrunkTransform() const
{
    return glm::mat4(1.0f); // Deprecated
}
