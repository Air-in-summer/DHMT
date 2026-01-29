#ifndef SCENE_RENDERER_H
#define SCENE_RENDERER_H

#include <vector>
#include <glm/glm.hpp>
#include "../models/Mesh.h"
#include "../models/Texture.h"
#include "../objects/HoangThanh.h"
#include "../objects/CotCo.h"
#include "../objects/Tree.h"
#include "../objects/Person.h"
#include "../objects/Lantern.h"
#include "../rendering/Shader.h"

// Struct chứa toàn bộ Texture của cảnh để quản lý tập trung
struct SceneTextures {
    Texture* stone;
    Texture* concrete;
    Texture* grass;
    Texture* roof;
    Texture* yellowWall;
    Texture* flagVN;
    Texture* flagDV;
    Texture* wood;
    Texture* bark;
    Texture* leaf;
    Texture* flower;
    Texture* redFlower;
    Texture* lanternRed;
    Texture* lanternGreen;
    Texture* lanternPink;
};

// Struct chứa toàn bộ Con trỏ Đối tượng trong cảnh để truyền vào hàm render
struct SceneObjects {
    Mesh* ground;
    Mesh* grassPatch;
    Mesh* flowerPond;
    HoangThanh* hoangThanh;
    CotCo* cotCo;
    CotCo* cotCo2;
    std::vector<Tree*>* trees;
    std::vector<Person*>* people; // Danh sách người dân
    Person* player;               // Người chơi chính
    std::vector<Lantern>* lanterns; // Danh sách đèn lồng
    Mesh* lanternPole;
    Mesh* lanternBody;
    Mesh* lanternCap;
    // Cung điện (Các bộ phận được render riêng lẻ)
    Mesh* palaceLeftWall;
    Mesh* palaceRightWall;
    Mesh* palaceBackWall;
    Mesh* palaceLintel;
    Mesh* palaceRoof;
    glm::vec3 palaceCenter;
    // Palace 2
    Mesh* palace2LeftWall;
    Mesh* palace2RightWall;
    Mesh* palace2BackWall;
    Mesh* palace2Lintel;
    Mesh* palace2Roof;
    glm::vec3 palace2Center;
};

/**
 * Hàm render thống nhất cho cả Shadow Pass và Lighting Pass.
 * Giúp tránh lặp lại code logic render.
 * @param currentShader Shader đang được sử dụng (DepthShader hoặc MainShader)
 * @param objects Con trỏ đến struct chứa các đối tượng trong cảnh
 * @param textures Con trỏ đến struct chứa các texture
 * @param useMaterial Nếu true: bind texture và cài đặt vật liệu (Lighting Pass). Nếu false: chỉ vẽ hình học (Shadow Pass).
 */
void renderAllGeometry(Shader& currentShader, const SceneObjects& objects, const SceneTextures& textures, bool useMaterial);

#endif
