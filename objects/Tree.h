#ifndef TREE_H
#define TREE_H

#include "../models/Mesh.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include "../rendering/Shader.h"
#include "../models/Texture.h"

enum TreeType
{
    DECIDUOUS,  // Cây rụng lá (kiểu phân nhánh đệ quy hiện tại)
    CONICAL     // Cây hình nón (kiểu bonsai)
};

/**
 * Mô hình cây thực tế với thân và tán lá
 */
class Tree
{
public:
    Mesh *trunk;
    std::vector<Mesh *> branches;
    std::vector<glm::mat4> branchTransforms;
    
    std::vector<Mesh *> foliageParts;
    std::vector<glm::mat4> foliageTransforms;
    
    glm::vec3 position;
    float scale;
    int seed;
    float trunkHeight; // Chiều cao thực tế sau khi ngẫu nhiên hóa
    TreeType type;     // Loại cây
    
    Tree(glm::vec3 pos, float treeScale = 1.0f, int randomSeed = 0, TreeType treeType = DECIDUOUS);
    ~Tree();
    
    void createBranch(glm::vec3 startPos, glm::vec3 direction, float length, float radius, int depth);
    void draw(Shader &shader, Texture *barkTex, Texture *leafTex);
    
    glm::mat4 getTrunkTransform() const;
};

#endif
