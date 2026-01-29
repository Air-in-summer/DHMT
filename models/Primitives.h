#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include "Mesh.h"

class Primitives {
public:
    // Tạo hình hộp chữ nhật
    static Mesh* createBox(float width, float height, float depth);
    
    // Tạo mặt phẳng
    static Mesh* createPlane(float width, float depth, float tilingX = 1.0f, float tilingZ = 1.0f);
    static Mesh* createTruncatedPyramid(float bottomWidth, float bottomDepth, float topWidth, float topDepth, float height);
    static Mesh* createCylinder(float radius, float height, int segments);
    static Mesh* createSphere(float radius, int sectorCount, int stackCount);
};

#endif
