#include "Primitives.h"
#include <glm/glm.hpp>

Mesh* Primitives::createBox(float width, float height, float depth)
{
    float w = width / 2.0f;
    float h = height / 2.0f;
    float d = depth / 2.0f;
    
    std::vector<Vertex> vertices = {
        // Mặt trước (Z+)
        Vertex(glm::vec3(-w, -h,  d), glm::vec3(0, 0, 1), glm::vec2(0, 0)),
        Vertex(glm::vec3( w, -h,  d), glm::vec3(0, 0, 1), glm::vec2(1, 0)),
        Vertex(glm::vec3( w,  h,  d), glm::vec3(0, 0, 1), glm::vec2(1, 1)),
        Vertex(glm::vec3(-w,  h,  d), glm::vec3(0, 0, 1), glm::vec2(0, 1)),
        
        // Mặt sau (Z-)
        Vertex(glm::vec3( w, -h, -d), glm::vec3(0, 0, -1), glm::vec2(0, 0)),
        Vertex(glm::vec3(-w, -h, -d), glm::vec3(0, 0, -1), glm::vec2(1, 0)),
        Vertex(glm::vec3(-w,  h, -d), glm::vec3(0, 0, -1), glm::vec2(1, 1)),
        Vertex(glm::vec3( w,  h, -d), glm::vec3(0, 0, -1), glm::vec2(0, 1)),
        
        // Mặt trái (X-)
        Vertex(glm::vec3(-w, -h, -d), glm::vec3(-1, 0, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3(-w, -h,  d), glm::vec3(-1, 0, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3(-w,  h,  d), glm::vec3(-1, 0, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3(-w,  h, -d), glm::vec3(-1, 0, 0), glm::vec2(0, 1)),
        
        // Mặt phải (X+)
        Vertex(glm::vec3( w, -h,  d), glm::vec3(1, 0, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( w, -h, -d), glm::vec3(1, 0, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3( w,  h, -d), glm::vec3(1, 0, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3( w,  h,  d), glm::vec3(1, 0, 0), glm::vec2(0, 1)),
        
        // Mặt trên (Y+)
        Vertex(glm::vec3(-w,  h,  d), glm::vec3(0, 1, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( w,  h,  d), glm::vec3(0, 1, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3( w,  h, -d), glm::vec3(0, 1, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3(-w,  h, -d), glm::vec3(0, 1, 0), glm::vec2(0, 1)),
        
        // Mặt dưới (Y-)
        Vertex(glm::vec3(-w, -h, -d), glm::vec3(0, -1, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( w, -h, -d), glm::vec3(0, -1, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3( w, -h,  d), glm::vec3(0, -1, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3(-w, -h,  d), glm::vec3(0, -1, 0), glm::vec2(0, 1))
    };
    
    std::vector<GLuint> indices = {
        0, 1, 2,  2, 3, 0,    // Mặt trước
        4, 5, 6,  6, 7, 4,    // Mặt sau
        8, 9, 10, 10, 11, 8,  // Mặt trái
        12, 13, 14, 14, 15, 12, // Mặt phải
        16, 17, 18, 18, 19, 16, // Mặt trên
        20, 21, 22, 22, 23, 20  // Mặt dưới
    };
    
    return new Mesh(vertices, indices);
}

Mesh* Primitives::createPlane(float width, float depth, float tilingX, float tilingZ)
{
    float w = width / 2.0f;
    float d = depth / 2.0f;
    
    std::vector<Vertex> vertices = {
        Vertex(glm::vec3(-w, 0, -d), glm::vec3(0, 1, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( w, 0, -d), glm::vec3(0, 1, 0), glm::vec2(tilingX, 0)),
        Vertex(glm::vec3( w, 0,  d), glm::vec3(0, 1, 0), glm::vec2(tilingX, tilingZ)),
        Vertex(glm::vec3(-w, 0,  d), glm::vec3(0, 1, 0), glm::vec2(0, tilingZ))
    };
    
    std::vector<GLuint> indices = {
        0, 1, 2,
        2, 3, 0
    };
    
    return new Mesh(vertices, indices);
}

Mesh* Primitives::createTruncatedPyramid(float bottomWidth, float bottomDepth, float topWidth, float topDepth, float height)
{
    float bw = bottomWidth / 2.0f;
    float bd = bottomDepth / 2.0f;
    float tw = topWidth / 2.0f;
    float td = topDepth / 2.0f;
    float h = height;
    
    std::vector<Vertex> vertices = {
        // Mặt dưới (Y=0)
        Vertex(glm::vec3(-bw, 0, -bd), glm::vec3(0, -1, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( bw, 0, -bd), glm::vec3(0, -1, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3( bw, 0,  bd), glm::vec3(0, -1, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3(-bw, 0,  bd), glm::vec3(0, -1, 0), glm::vec2(0, 1)),
        
        // Mặt trên (Y=h)
        Vertex(glm::vec3(-tw, h, -td), glm::vec3(0, 1, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( tw, h, -td), glm::vec3(0, 1, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3( tw, h,  td), glm::vec3(0, 1, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3(-tw, h,  td), glm::vec3(0, 1, 0), glm::vec2(0, 1)),
        
        // Mặt trước (Z+)
        Vertex(glm::vec3(-bw, 0,  bd), glm::vec3(0, 0, 1), glm::vec2(0, 0)),
        Vertex(glm::vec3( bw, 0,  bd), glm::vec3(0, 0, 1), glm::vec2(1, 0)),
        Vertex(glm::vec3( tw, h,  td), glm::vec3(0, 0, 1), glm::vec2(1, 1)),
        Vertex(glm::vec3(-tw, h,  td), glm::vec3(0, 0, 1), glm::vec2(0, 1)),
        
        // Mặt sau (Z-)
        Vertex(glm::vec3( bw, 0, -bd), glm::vec3(0, 0, -1), glm::vec2(0, 0)),
        Vertex(glm::vec3(-bw, 0, -bd), glm::vec3(0, 0, -1), glm::vec2(1, 0)),
        Vertex(glm::vec3(-tw, h, -td), glm::vec3(0, 0, -1), glm::vec2(1, 1)),
        Vertex(glm::vec3( tw, h, -td), glm::vec3(0, 0, -1), glm::vec2(0, 1)),
        
        // Mặt trái (X-)
        Vertex(glm::vec3(-bw, 0, -bd), glm::vec3(-1, 0, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3(-bw, 0,  bd), glm::vec3(-1, 0, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3(-tw, h,  td), glm::vec3(-1, 0, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3(-tw, h, -td), glm::vec3(-1, 0, 0), glm::vec2(0, 1)),
        
        // Mặt phải (X+)
        Vertex(glm::vec3( bw, 0,  bd), glm::vec3(1, 0, 0), glm::vec2(0, 0)),
        Vertex(glm::vec3( bw, 0, -bd), glm::vec3(1, 0, 0), glm::vec2(1, 0)),
        Vertex(glm::vec3( tw, h, -td), glm::vec3(1, 0, 0), glm::vec2(1, 1)),
        Vertex(glm::vec3( tw, h,  td), glm::vec3(1, 0, 0), glm::vec2(0, 1))
    };
    
    std::vector<GLuint> indices = {
        0, 1, 2,  2, 3, 0,    // Mặt dưới
        4, 5, 6,  6, 7, 4,    // Mặt trên
        8, 9, 10, 10, 11, 8,  // Mặt trước
        12, 13, 14, 14, 15, 12, // Mặt sau
        16, 17, 18, 18, 19, 16, // Mặt trái
        20, 21, 22, 22, 23, 20  // Mặt phải
    };
    
    return new Mesh(vertices, indices);
}

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Mesh* Primitives::createCylinder(float radius, float height, int segments)
{
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;

    float halfHeight = height / 2.0f;
    float angleStep = 2.0f * M_PI / segments;

    // Tâm trên và dưới
    int topCenterIdx = 0; 
    vertices.push_back(Vertex(glm::vec3(0, halfHeight, 0), glm::vec3(0, 1, 0), glm::vec2(0.5f, 0.5f)));

    int bottomCenterIdx = 1;
    vertices.push_back(Vertex(glm::vec3(0, -halfHeight, 0), glm::vec3(0, -1, 0), glm::vec2(0.5f, 0.5f)));

    // Tạo các đỉnh của mặt bên
    for (int i = 0; i <= segments; i++)
    {
        float angle = i * angleStep;
        float x = radius * cosf(angle);
        float z = radius * sinf(angle);
        float u = (float)i / segments;

        // Top ring
        vertices.push_back(Vertex(
            glm::vec3(x, halfHeight, z),
            glm::vec3(x / radius, 0, z / radius),
            glm::vec2(u, 1)));

        // Bottom ring
        vertices.push_back(Vertex(
            glm::vec3(x, -halfHeight, z),
            glm::vec3(x / radius, 0, z / radius),
            glm::vec2(u, 0)));
    }

    // Tạo các đỉnh của mặt bên
    int baseIdx = 2;
    for (int i = 0; i < segments; i++)
    {
        // đỉnh 2+2*i là Top, 2+2*i+1 là Bottom.
        
        int top1 = baseIdx + 2 * i;
        int bottom1 = baseIdx + 2 * i + 1;
        int top2 = baseIdx + 2 * (i + 1);
        int bottom2 = baseIdx + 2 * (i + 1);
        
        // Side quad
        indices.push_back(top1);
        indices.push_back(bottom1);
        indices.push_back(top2);
        
        indices.push_back(bottom1);
        indices.push_back(bottom2);
        indices.push_back(top2);
        
        // Top cap
        indices.push_back(topCenterIdx);
        indices.push_back(top2); 
        indices.push_back(top1);

        // Bottom cap
        indices.push_back(bottomCenterIdx);
        indices.push_back(bottom1);
        indices.push_back(bottom2);
    }

    return new Mesh(vertices, indices);
}

Mesh* Primitives::createSphere(float radius, int sectorCount, int stackCount)
{
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;

    float x, y, z, xy;
    float nx, ny, nz, lengthInv = 1.0f / radius;
    float s, t;

    float sectorStep = 2 * M_PI / sectorCount;
    float stackStep = M_PI / stackCount;
    float sectorAngle, stackAngle;

    // Tạo các đỉnh
    for (int i = 0; i <= stackCount; ++i)
    {
        stackAngle = M_PI / 2 - i * stackStep;
        xy = radius * cosf(stackAngle);
        z = radius * sinf(stackAngle);

        for (int j = 0; j <= sectorCount; ++j)
        {
            sectorAngle = j * sectorStep;

            x = xy * cosf(sectorAngle);
            y = xy * sinf(sectorAngle);

            nx = x * lengthInv;
            ny = y * lengthInv;
            nz = z * lengthInv;

            s = (float)j / sectorCount;
            t = (float)i / stackCount;

            vertices.push_back(Vertex(
                glm::vec3(x, y, z),
                glm::vec3(nx, ny, nz),
                glm::vec2(s, t)));
        }
    }

    // Tạo các đỉnh
    int k1, k2;
    for (int i = 0; i < stackCount; ++i)
    {
        k1 = i * (sectorCount + 1);
        k2 = k1 + sectorCount + 1;

        for (int j = 0; j < sectorCount; ++j, ++k1, ++k2)
        {
            if (i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if (i != (stackCount - 1))
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    return new Mesh(vertices, indices);
}
