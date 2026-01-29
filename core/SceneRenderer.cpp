#include "SceneRenderer.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

// Hằng số (Từ HoangThanh.h - giả sử chúng là static const public hoặc đã include đúng header)
// Thực tế các hằng số HoangThanh là static const float trong lớp. HoangThanh.h đã được include.

static void drawSegmentedBorder(Shader& shader, Mesh* grassPatch, float centerX, float width, float depth, float z) {
     float borderHeight = 10.0f;
     float segmentSize = 1.0f;
     float borderY = 0.1f;
     glm::mat4 model;

    // Bước 1: Vẽ biên trái và phải (dọc)
    int verticalSegments = (int)(depth / segmentSize);
    float verticalRemainder = depth - (verticalSegments * segmentSize);
    
    // Left border
    for(int i = 0; i < verticalSegments; i++) {
        float zPos = (z - depth/2) + i * segmentSize + segmentSize/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(centerX - width/2 + segmentSize/2, borderY, zPos));
        model = glm::scale(model, glm::vec3(segmentSize, borderHeight, segmentSize));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    if(verticalRemainder > 0.1f) {
        float zPos = (z - depth/2) + verticalSegments * segmentSize + verticalRemainder/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(centerX - width/2 + segmentSize/2, borderY, zPos));
        model = glm::scale(model, glm::vec3(segmentSize, borderHeight, verticalRemainder));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    
    // Right border
    for(int i = 0; i < verticalSegments; i++) {
        float zPos = (z - depth/2) + i * segmentSize + segmentSize/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(centerX + width/2 - segmentSize/2, borderY, zPos));
        model = glm::scale(model, glm::vec3(segmentSize, borderHeight, segmentSize));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    if(verticalRemainder > 0.1f) {
        float zPos = (z - depth/2) + verticalSegments * segmentSize + verticalRemainder/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(centerX + width/2 - segmentSize/2, borderY, zPos));
        model = glm::scale(model, glm::vec3(segmentSize, borderHeight, verticalRemainder));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    
    // Bước 2: Vẽ biên trên và dưới (ngang)
    float horizontalSpan = width - 2 * segmentSize;
    int horizontalSegments = (int)(horizontalSpan / segmentSize);
    float horizontalRemainder = horizontalSpan - (horizontalSegments * segmentSize);
    
    // Top border
    for(int i = 0; i < horizontalSegments; i++) {
        float x = (centerX - width/2 + segmentSize) + i * segmentSize + segmentSize/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, borderY, z + depth/2 - segmentSize/2));
        model = glm::scale(model, glm::vec3(segmentSize, borderHeight, segmentSize));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    if(horizontalRemainder > 0.1f) {
        float x = (centerX - width/2 + segmentSize) + horizontalSegments * segmentSize + horizontalRemainder/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, borderY, z + depth/2 - segmentSize/2));
        model = glm::scale(model, glm::vec3(horizontalRemainder, borderHeight, segmentSize));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    
    // Bottom border
    for(int i = 0; i < horizontalSegments; i++) {
        float x = (centerX - width/2 + segmentSize) + i * segmentSize + segmentSize/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, borderY, z - depth/2 + segmentSize/2));
        model = glm::scale(model, glm::vec3(segmentSize, borderHeight, segmentSize));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
    if(horizontalRemainder > 0.1f) {
        float x = (centerX - width/2 + segmentSize) + horizontalSegments * segmentSize + horizontalRemainder/2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, borderY, z - depth/2 + segmentSize/2));
        model = glm::scale(model, glm::vec3(horizontalRemainder, borderHeight, segmentSize));
        shader.setMat4("model", model);
        grassPatch->draw();
    }
}

void renderAllGeometry(Shader& currentShader, const SceneObjects& objects, const SceneTextures& textures, bool useMaterial)
{
    Mesh* ground = objects.ground;
    HoangThanh* hoangThanh = objects.hoangThanh;
    
    glm::mat4 model = glm::mat4(1.0f);
    
    // === 1. MẶT ĐẤT (GROUND) ===
    if(useMaterial) {
        textures.concrete->bind(0);
        currentShader.setBool("useTexture", true);
        currentShader.setInt("texture1", 0);
    }
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, -0.01f, 0.0f));
    currentShader.setMat4("model", model);
    ground->draw();
    
    // === 2. HOÀNG THÀNH - TƯỜNG CHÍNH (MAIN WALLS) ===
    float gateHeight = HoangThanh::FLOOR1_HEIGHT * 0.5f;
    float baseZ = -8.0f;
    float unitWidth = HoangThanh::FLOOR1_WIDTH / 11.0f;
    float startX = -HoangThanh::FLOOR1_WIDTH/2;
    float gateWidth = 3.5f;
    float gateWidthCenter = 3.5f * 1.2f;
    
    float gate1X = startX + unitWidth * 1;
    float gate2X = startX + unitWidth * 4;
    float gate3X = startX + unitWidth * 5.5f;
    float gate4X = startX + unitWidth * 7;
    float gate5X = startX + unitWidth * 10;
    
    float pillarY = HoangThanh::FLOOR1_HEIGHT/2;
    
    // Cài đặt Texture cho Tường chính (Đá)
    if(useMaterial) {
        textures.stone->bind(0);
        currentShader.setBool("useTexture", true);
    }
    
    // Tường trước - Các cột trụ (0-5)
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((startX + gate1X - gateWidth/2)/2, pillarY, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[0]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate1X + gateWidth/2 + gate2X - gateWidth/2)/2, pillarY, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[1]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate2X + gateWidth/2 + gate3X - gateWidthCenter/2)/2, pillarY, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[2]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate3X + gateWidthCenter/2 + gate4X - gateWidth/2)/2, pillarY, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[3]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate4X + gateWidth/2 + gate5X - gateWidth/2)/2, pillarY, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[4]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate5X + gateWidth/2 + startX + HoangThanh::FLOOR1_WIDTH)/2, pillarY, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[5]->draw();
    
    // Tường trên tầng 1 (6-10)
    float topWall1Y = pillarY + gateHeight/2;
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate1X, topWall1Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[6]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate2X, topWall1Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[7]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate3X, topWall1Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[8]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate4X, topWall1Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[9]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate5X, topWall1Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[10]->draw();
    
    // === 3. TƯỜNG BAO BẢO VỆ HAI BÊN (SIDE DEFENSIVE WALLS) ===
    if(useMaterial) {
        textures.yellowWall->bind(0);
        currentShader.setBool("useTexture", true);
    }
    
    float sideWallWidth = (200.0f - HoangThanh::FLOOR1_WIDTH) / 2.0f;
    float lowWallHeight = HoangThanh::FLOOR1_HEIGHT * 0.65f;
    float towerHeight = HoangThanh::FLOOR1_HEIGHT;
    float sideGateWidth = 7.0f;
    float towerWidth = 3.0f;
    float topWallHeight = 7.0f;
    
    float lGateX = sideWallWidth / 2.0f;
    float w1_end = lGateX - sideGateWidth/2 - towerWidth;
    float w2_start = lGateX + sideGateWidth/2 + towerWidth;
    
    float lowWallY = lowWallHeight / 2;
    float towerY = towerHeight / 2;
    float topWallY = HoangThanh::FLOOR1_HEIGHT - topWallHeight/2;
    
    // TƯỜNG TRÁI (Indices 11-15)
    float lBaseX = -HoangThanh::FLOOR1_WIDTH/2 - sideWallWidth;
    float sideZ = 0.0f;

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(lBaseX + w1_end/2, lowWallY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[11]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(lBaseX + w1_end + towerWidth/2, towerY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[12]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(lBaseX + lGateX, topWallY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[13]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(lBaseX + w2_start - towerWidth/2, towerY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[14]->draw();
    
    float w2_len = sideWallWidth - w2_start;
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(lBaseX + w2_start + w2_len/2, lowWallY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[15]->draw();
    
    // TƯỜNG PHẢI (Indices 16-20)
    float rBaseX = HoangThanh::FLOOR1_WIDTH/2;
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(rBaseX + w1_end/2, lowWallY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[16]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(rBaseX + w1_end + towerWidth/2, towerY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[17]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(rBaseX + lGateX, topWallY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[18]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(rBaseX + w2_start - towerWidth/2, towerY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[19]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(rBaseX + w2_start + w2_len/2, lowWallY, sideZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[20]->draw();
    
    // === 4. TƯỜNG HẬU (BACK WALLS) ===
    if(useMaterial) {
        textures.stone->bind(0);
        currentShader.setBool("useTexture", true);
    }
    float wallMidZ = -26.0f;
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-30.0f, 7.0f, wallMidZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[47]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(30.0f, 7.0f, wallMidZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[48]->draw();
    
    // === 5. CẦU THANG (STAIRS) ===
    // Sử dụng texture đá (đã bind nếu useMaterial=true)
    float stair1StepDepth = 2.0f;
    float stairWidth = 4.0f;
    float wallThickness = 8.0f;
    float s1_backZ = -wallThickness/2; 
    float stairOffset = 8.0f;
    float stair2StepWidth = 2.0f;
    
    // Left Stair 1
    float ls1_X = lBaseX + sideWallWidth - stairWidth/2 - stairOffset;
    for(int i=0; i<5; i++) {
        float z = s1_backZ - (5 - i) * stair1StepDepth + stair1StepDepth/2;
        float y = (lowWallHeight / 5.0f * (i+1)) / 2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(ls1_X, y, z));
        currentShader.setMat4("model", model);
        hoangThanh->meshes[21+i]->draw();
    }
    
    // Right Stair 1
    float rs1_X = rBaseX + stairWidth/2 + stairOffset;
    for(int i=0; i<5; i++) {
        float z = s1_backZ - (5 - i) * stair1StepDepth + stair1StepDepth/2;
        float y = (lowWallHeight / 5.0f * (i+1)) / 2;
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(rs1_X, y, z));
        currentShader.setMat4("model", model);
        hoangThanh->meshes[26+i]->draw();
    }
    
    // Left Stair 2
    float ls2_endX = -HoangThanh::FLOOR1_WIDTH/2;
    for(int i=0; i<3; i++) {
        float x = ls2_endX - (3 - i) * stair2StepWidth + stair2StepWidth/2;
        float h = (HoangThanh::FLOOR1_HEIGHT - lowWallHeight) / 3.0f * (i+1); 
        float y = lowWallHeight + h/2;
        float z = -wallThickness/4; 
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, y, z));
        currentShader.setMat4("model", model);
        hoangThanh->meshes[31+i]->draw();
    }
    
    // Right Stair 2
    float rs2_endX = HoangThanh::FLOOR1_WIDTH/2;
    for(int i=0; i<3; i++) {
        float x = rs2_endX + (3 - i) * stair2StepWidth - stair2StepWidth/2;
        float h = (HoangThanh::FLOOR1_HEIGHT - lowWallHeight) / 3.0f * (i+1); 
        float y = lowWallHeight + h/2;
        float z = -wallThickness/4; 
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, y, z));
        currentShader.setMat4("model", model);
        hoangThanh->meshes[34+i]->draw();
    }
    
    // === 6. CÁC BÃI CỎ (GRASS PATCHES) ===
    if(useMaterial) {
        textures.grass->bind(0);
        currentShader.setBool("useTexture", true);
    }
    
    float grassZ = 45.0f;
    float grassDepth = 60.0f;
    
    // Tính toán lại tâm bãi cỏ (logic tương tự main.cpp)
    
    // Hằng số từ main.cpp?
    // Sử dụng logic đơn giản hóa: vị trí cố định tương đối với cổng.
    // Copy chính xác logic từ main.cpp (Dòng 197-219 trong Bước 2175)
    float swWidth = 74.0f; // SIDE_MOAT_WALL_WIDTH
    float lGateX_center = -26.0f - swWidth + swWidth/2; // -63
    float rGateX_center = 26.0f + swWidth/2; // +63
    float gateW = 3.5f;
    float sideGW = 7.0f;
    
    float g1L = startX - swWidth;
    float g1R = lGateX_center - sideGW/2;
    float g1C = (g1L + g1R)/2;
    float g1W = g1R - g1L;
    
    float g2L = lGateX_center + sideGW/2;
    float g2R = gate1X - gateW/2;
    float g2C = (g2L + g2R)/2;
    float g2W = g2R - g2L;
    
    float g3L = gate1X + gateW/2;
    float g3R = gate2X - gateW/2;
    float g3C = (g3L + g3R)/2;
    float g3W = g3R - g3L;
    
    float g4L = gate4X + gateW/2;
    float g4R = gate5X - gateW/2;
    float g4C = (g4L + g4R)/2;
    float g4W = g4R - g4L;
    
    float g5L = gate5X + gateW/2;
    float g5R = rGateX_center - sideGW/2;
    float g5C = (g5L + g5R)/2;
    float g5W = g5R - g5L;
    
    float g6L = rGateX_center + sideGW/2;
    float g6R = startX + HoangThanh::FLOOR1_WIDTH + swWidth;
    float g6C = (g6L + g6R)/2;
    float g6W = g6R - g6L;
    
    Mesh* patch = objects.grassPatch;
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(g1C, 0.05f, grassZ));
    model = glm::scale(model, glm::vec3(g1W, 1.0f, grassDepth));
    currentShader.setMat4("model", model);
    patch->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(g2C, 0.05f, grassZ));
    model = glm::scale(model, glm::vec3(g2W, 1.0f, grassDepth));
    currentShader.setMat4("model", model);
    patch->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(g3C, 0.05f, grassZ));
    model = glm::scale(model, glm::vec3(g3W, 1.0f, grassDepth));
    currentShader.setMat4("model", model);
    patch->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(g4C, 0.05f, grassZ));
    model = glm::scale(model, glm::vec3(g4W, 1.0f, grassDepth));
    currentShader.setMat4("model", model);
    patch->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(g5C, 0.05f, grassZ));
    model = glm::scale(model, glm::vec3(g5W, 1.0f, grassDepth));
    currentShader.setMat4("model", model);
    patch->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(g6C, 0.05f, grassZ));
    model = glm::scale(model, glm::vec3(g6W, 1.0f, grassDepth));
    currentShader.setMat4("model", model);
    patch->draw();
    
    // === 7. HỒ SEN/HỒ NƯỚC (PONDS) ===
    if(useMaterial) { textures.redFlower->bind(0); }
    float pondW = 10.0f;
    float pondD = 14.0f;
    float pondY = 0.15f;
    Mesh* pond = objects.flowerPond;
    
    auto drawPond = [&](float x) {
        glm::mat4 m = glm::mat4(1.0f);
        m = glm::translate(m, glm::vec3(x, pondY, grassZ));
        m = glm::scale(m, glm::vec3(pondW, 1.0f, pondD));
        currentShader.setMat4("model", m);
        pond->draw();
    };
    
    drawPond(g1C);
    drawPond(g2C);
    drawPond(g5C);
    drawPond(g6C);
    
    // === 8. VIỀN CỎ (BORDERS) ===
    if(useMaterial) { textures.flower->bind(0); }
    
    drawSegmentedBorder(currentShader, patch, g1C, g1W, grassDepth, grassZ);
    drawSegmentedBorder(currentShader, patch, g2C, g2W, grassDepth, grassZ);
    drawSegmentedBorder(currentShader, patch, g3C, g3W, grassDepth, grassZ);
    drawSegmentedBorder(currentShader, patch, g4C, g4W, grassDepth, grassZ);
    drawSegmentedBorder(currentShader, patch, g5C, g5W, grassDepth, grassZ);
    drawSegmentedBorder(currentShader, patch, g6C, g6W, grassDepth, grassZ);
    
    // === 9. CÁC TẦNG TRÊN (UPPER FLOORS) ===
    if(useMaterial) { textures.yellowWall->bind(0); }
    float floor2Y = HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT/2;
    float unit2 = HoangThanh::FLOOR2_WIDTH / 7.0f;
    float start2X = -HoangThanh::FLOOR2_WIDTH/2;
    float gate2_left = start2X + unit2 * 1.5f;
    float gate2_center = 0.0f;
    float gate2_right = start2X + unit2 * 5.5f;
    
    // Floor 2 Pillars
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((start2X + gate2_left - HoangThanh::GATE2_WIDTH/2)/2, floor2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[37]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate2_left + HoangThanh::GATE2_WIDTH/2 + gate2_center - HoangThanh::GATE2_WIDTH/2)/2, floor2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[38]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate2_center + HoangThanh::GATE2_WIDTH/2 + gate2_right - HoangThanh::GATE2_WIDTH/2)/2, floor2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[39]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((gate2_right + HoangThanh::GATE2_WIDTH/2 + start2X + HoangThanh::FLOOR2_WIDTH)/2, floor2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[40]->draw();
    
    // Floor 2 Top Walls
    float topWall2Y = floor2Y + HoangThanh::GATE2_HEIGHT/2;
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate2_left, topWall2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[41]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate2_center, topWall2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[42]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(gate2_right, topWall2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[43]->draw();
    
    // Floor 3
    float floor3Y = floor2Y + HoangThanh::FLOOR2_HEIGHT/2 + HoangThanh::FLOOR3_HEIGHT/2;
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-HoangThanh::GATE3_WIDTH/2 - (HoangThanh::FLOOR3_WIDTH - HoangThanh::GATE3_WIDTH)/4, floor3Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[44]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(HoangThanh::GATE3_WIDTH/2 + (HoangThanh::FLOOR3_WIDTH - HoangThanh::GATE3_WIDTH)/4, floor3Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[45]->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, floor3Y + HoangThanh::GATE3_HEIGHT/2, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[46]->draw();
    
    // === 10. MÁI NHÀ (ROOFS) ===
    if(useMaterial) { textures.roof->bind(0); }
    float roof1Y = floor3Y + HoangThanh::FLOOR3_HEIGHT/2 - 0.5f;
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, roof1Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[52]->draw();
    
    float roof2Y = roof1Y + HoangThanh::ROOF1_HEIGHT;
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, roof2Y, baseZ));
    currentShader.setMat4("model", model);
    hoangThanh->meshes[53]->draw();
    
    // Mái tường bao
    float mrBaseY = 12.5f;
    float moatGateX[2] = { lBaseX + lGateX, rBaseX + lGateX };
    
    for(int i=0; i<2; i++) {
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(moatGateX[i], mrBaseY + HoangThanh::MOAT_ROOF1_HEIGHT/2, sideZ));
        currentShader.setMat4("model", model);
        hoangThanh->meshes[54 + i*2]->draw();
        
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(moatGateX[i], mrBaseY + HoangThanh::MOAT_ROOF1_HEIGHT + HoangThanh::MOAT_ROOF2_HEIGHT/2, sideZ));
        currentShader.setMat4("model", model);
        hoangThanh->meshes[54 + i*2 + 1]->draw();
    }
    
    // === 11. CUNG ĐIỆN (PALACES) ===
    float palaceWidth = 12.0f;
    float palaceHeight = 8.0f;
    float palaceDepth = 10.0f;
    float doorWidth = 2.5f;
    float wallSegmentWidth = (palaceWidth - doorWidth) / 2.0f;
    
    // Cung điện 1 (Trái)
    if(useMaterial) { textures.yellowWall->bind(0); }
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palaceCenter + glm::vec3(-palaceWidth/2 + wallSegmentWidth/2, 0.0f, 0.0f));
    currentShader.setMat4("model", model);
    objects.palaceLeftWall->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palaceCenter + glm::vec3(palaceWidth/2 - wallSegmentWidth/2, 0.0f, 0.0f));
    currentShader.setMat4("model", model);
    objects.palaceRightWall->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palaceCenter + glm::vec3(0.0f, palaceHeight/2 - palaceHeight*0.3f/2, 0.0f));
    currentShader.setMat4("model", model);
    objects.palaceLintel->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palaceCenter + glm::vec3(0.0f, 0.0f, -palaceDepth/2 + 0.4f));
    currentShader.setMat4("model", model);
    objects.palaceBackWall->draw();
    
    if(useMaterial) { textures.roof->bind(0); }
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(objects.palaceCenter.x, palaceHeight, objects.palaceCenter.z));
    currentShader.setMat4("model", model);
    objects.palaceRoof->draw();
    
    // Cung điện 2 (Phải)
    if(useMaterial) { textures.yellowWall->bind(0); }
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palace2Center + glm::vec3(-palaceWidth/2 + wallSegmentWidth/2, 0.0f, 0.0f));
    currentShader.setMat4("model", model);
    objects.palace2LeftWall->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palace2Center + glm::vec3(palaceWidth/2 - wallSegmentWidth/2, 0.0f, 0.0f));
    currentShader.setMat4("model", model);
    objects.palace2RightWall->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palace2Center + glm::vec3(0.0f, palaceHeight/2 - palaceHeight*0.3f/2, 0.0f));
    currentShader.setMat4("model", model);
    objects.palace2Lintel->draw();
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, objects.palace2Center + glm::vec3(0.0f, 0.0f, -palaceDepth/2 + 0.4f));
    currentShader.setMat4("model", model);
    objects.palace2BackWall->draw();
    
    if(useMaterial) { textures.roof->bind(0); }
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(objects.palace2Center.x, palaceHeight, objects.palace2Center.z));
    currentShader.setMat4("model", model);
    objects.palace2Roof->draw();
    
    // === 12. CỘT CỜ (FLAG POLES) ===
    if(objects.cotCo) {
        if(useMaterial) textures.wood->bind(0);
        model = glm::mat4(1.0f);
        model = glm::translate(model, objects.cotCo->position);
        currentShader.setMat4("model", model);
        objects.cotCo->base->draw();
        
        model = glm::mat4(1.0f);
        model = glm::translate(model, objects.cotCo->position + glm::vec3(0.0f, 6.5f, 0.0f));
        currentShader.setMat4("model", model);
        objects.cotCo->pole->draw();
        
        if(useMaterial) textures.flagVN->bind(0);
        currentShader.setMat4("model", objects.cotCo->getFlagTransform());
        objects.cotCo->flag->draw();
    }
    
    if(objects.cotCo2) {
        if(useMaterial) textures.wood->bind(0);
        model = glm::mat4(1.0f);
        model = glm::translate(model, objects.cotCo2->position);
        currentShader.setMat4("model", model);
        objects.cotCo2->base->draw();
        
        model = glm::mat4(1.0f);
        model = glm::translate(model, objects.cotCo2->position + glm::vec3(0.0f, 6.5f, 0.0f));
        currentShader.setMat4("model", model);
        objects.cotCo2->pole->draw();
        
        if(useMaterial) textures.flagDV->bind(0);
        currentShader.setMat4("model", objects.cotCo2->getFlagTransform());
        objects.cotCo2->flag->draw();
    }
    
    // === 13. CÂY CỐI (TREES) ===
    for(Tree* tree : *objects.trees) {
        tree->draw(currentShader, textures.bark, textures.leaf);
    }
    
    // === 14. NGƯỜI DÂN & NGƯỜI CHƠI (PEOPLE & PLAYER) ===
    // Vẽ người dân với hiệu ứng chuyển động chân/tay
    // Cần xử lý vẽ người... Person::draw có lẽ không bind texture?
    // Vertex của Person có chứa màu sắc?
    // Thực tế Person dùng màu đơn giản trong shader? hay texture?
    // Kiểm tra Person::draw. Nó thường vẽ Đầu, Thân v.v.
    // Nếu useMaterial là true, ta nên unbind texture hoặc dựa vào trạng thái nội tại của người.
    // Person không nhận tham số texture. Nên nó dựa vào cái gì đang bind HOẶC màu vertex.
    // Giả định Person/Player hoạt động tốt.
    
    // Reset trạng thái texture cho người/người chơi (Sử dụng màu đơn sắc)
    if(useMaterial) {
        currentShader.setBool("useTexture", false);
        currentShader.setVec3("objectColor", glm::vec3(0.8f, 0.5f, 0.5f)); // Màu cơ bản mặc định cho NPC
    }

    for(Person* person : *objects.people) {
         float angle = person->getWalkingAngle();
         float legSwing = std::sin(person->animationTime) * 0.3f;
         float armSwing = std::sin(person->animationTime) * 0.4f;
         glm::mat4 baseTransform = glm::mat4(1.0f);
         baseTransform = glm::translate(baseTransform, person->position);
         baseTransform = glm::rotate(baseTransform, angle, glm::vec3(0.0f, 1.0f, 0.0f));
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.0f, 1.55f, 0.0f));
         currentShader.setMat4("model", model); person->head->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.0f, 1.1f, 0.0f));
         currentShader.setMat4("model", model); person->torso->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(-0.25f, 1.15f, 0.0f));
         model = glm::rotate(model, armSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.25f, 0.0f));
         currentShader.setMat4("model", model); person->leftArm->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.25f, 1.15f, 0.0f));
         model = glm::rotate(model, -armSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.25f, 0.0f));
         currentShader.setMat4("model", model); person->rightArm->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(-0.12f, 0.7f, 0.0f));
         model = glm::rotate(model, -legSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.35f, 0.0f));
         currentShader.setMat4("model", model); person->leftLeg->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.12f, 0.7f, 0.0f));
         model = glm::rotate(model, legSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.35f, 0.0f));
         currentShader.setMat4("model", model); person->rightLeg->draw();
    }
    
    if(objects.player) {
         // Người chơi màu VÀNG
         if(useMaterial) {
             currentShader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 0.0f));
         }
         float angle = objects.player->getWalkingAngle(); // Giả định góc người chơi đã cập nhật
         float legSwing = std::sin(objects.player->animationTime) * 0.3f;
         float armSwing = std::sin(objects.player->animationTime) * 0.4f;
         glm::mat4 baseTransform = glm::mat4(1.0f);
         baseTransform = glm::translate(baseTransform, objects.player->position);
         baseTransform = glm::rotate(baseTransform, angle, glm::vec3(0.0f, 1.0f, 0.0f));
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.0f, 1.55f, 0.0f));
         currentShader.setMat4("model", model);
         // Luôn vẽ đầu (Yêu cầu người dùng: khôi phục đầu, chỉnh camera thay thế)
         objects.player->head->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.0f, 1.1f, 0.0f));
         currentShader.setMat4("model", model); objects.player->torso->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(-0.25f, 1.15f, 0.0f));
         model = glm::rotate(model, armSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.25f, 0.0f));
         currentShader.setMat4("model", model); objects.player->leftArm->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.25f, 1.15f, 0.0f));
         model = glm::rotate(model, -armSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.25f, 0.0f));
         currentShader.setMat4("model", model); objects.player->rightArm->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(-0.12f, 0.7f, 0.0f));
         model = glm::rotate(model, -legSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.35f, 0.0f));
         currentShader.setMat4("model", model); objects.player->leftLeg->draw();
         
         model = baseTransform; model = glm::translate(model, glm::vec3(0.12f, 0.7f, 0.0f));
         model = glm::rotate(model, legSwing, glm::vec3(1.0f, 0.0f, 0.0f));
         model = glm::translate(model, glm::vec3(0.0f, -0.35f, 0.0f));
         currentShader.setMat4("model", model); objects.player->rightLeg->draw();
    }
    
    // === 15. ĐÈN LỒNG (LANTERNS) ===
    if(objects.lanterns) {
        for(auto& lantern : *objects.lanterns) {
            lantern.render(currentShader, objects.lanternPole, objects.lanternBody, objects.lanternCap);
        }
    }
}
