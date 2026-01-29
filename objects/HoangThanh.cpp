#include "HoangThanh.h"
#include "../models/Primitives.h"
#include <glm/gtc/matrix_transform.hpp>

HoangThanh::HoangThanh(glm::vec3 pos) : position(pos)
{
    // createMainWall(); // ĐÃ BỎ - createFloors() đã tạo tầng 1 rồi
    createFloors();
    createBackWalls(); // MỚI: Tạo khung bao vuông
    createRoof();
    createMoatGateRoofs();
}

void HoangThanh::createBackWalls()
{
    // Kích thước Tầng 1 (Tham khảo)
    // Rộng = 52.0f
    // Cao = 14.0f
    // Dày = 8.0f
    // Tường trước tại Z=0 (xấp xỉ, nó có độ dày).
    // Chúng ta muốn một hình vuông 52x52.
    // Vậy Tường Sau tại Z = -52.0 (xấp xỉ).
    // Tường Bên nối Z=0 đến Z=-52.
    
    // 1. TƯỜNG BÊN (Dọc theo trục Z)
    // Độ dày tường trước là 8.0. Tường bên nên thẳng hàng với các đầu.
    // Chiều dài: Từ Z=-4 (sau tường trước) đến Z=-48 (trước tường sau) = 44.0
    // 1. SIDE WALLS (Vertical along Z)
    // Front Wall thickness is 8.0. Side walls should align with ends.
    // Length: From Z=-4 (back of front wall) to Z=-48 (front of back wall) = 44.0
    // Aliases removed
    
    // Mesh Tường Trái (Index: Cuối + 1)
    meshes.push_back(Primitives::createBox(SIDE_WALL_DEPTH, FLOOR1_HEIGHT, SIDE_WALL_LENGTH));
    
    // Mesh Tường Phải (Index: Cuối + 2)
    meshes.push_back(Primitives::createBox(SIDE_WALL_DEPTH, FLOOR1_HEIGHT, SIDE_WALL_LENGTH));
    
    // 2. TƯỜNG HẬU (Ngang theo trục X)
    // Người dùng yêu cầu Rộng 68.0f (Khớp với mép ngoài Tường Bên tại +/- 34).
    // Aliases removed
    
    // Đoạn Trái (từ đầu trái đến cổng)
    // Rộng = (52 - 3.5) / 2 = 24.25
    float segmentWidth = (BACK_WALL_WIDTH - BACK_GATE_WIDTH) / 2.0f;
    
    meshes.push_back(Primitives::createBox(segmentWidth, FLOOR1_HEIGHT, SIDE_WALL_DEPTH)); // Sau Trái
    meshes.push_back(Primitives::createBox(segmentWidth, FLOOR1_HEIGHT, SIDE_WALL_DEPTH)); // Sau Phải
    
    // Lanh tô (Đỉnh cổng)
    meshes.push_back(Primitives::createBox(BACK_GATE_WIDTH, BACK_GATE_HEIGHT, SIDE_WALL_DEPTH)); // Sau Đỉnh
}

HoangThanh::~HoangThanh()
{
    for (auto mesh : meshes) {
        delete mesh;
    }
    meshes.clear();
}

void HoangThanh::createMainWall()
{
    // Tường chính với 5 cổng
    // Kích thước: 52 x 10.5 x 8
    float wallWidth = 52.0f;
    float wallHeight = 10.5f;
    float wallThickness = 8.0f;
    float gateHeight = wallHeight / 2.0f;  // 5.25
    
    // Vị trí 5 cổng
    float unitWidth = wallWidth / 11.0f;
    float startX = -wallWidth/2;
    float gateWidth = 3.5f;
    float gateWidthCenter = 3.5f * 1.2f;
    
    float gate1X = startX + unitWidth * 1;
    float gate2X = startX + unitWidth * 4;
    float gate3X = startX + unitWidth * 5.5f;
    float gate4X = startX + unitWidth * 7;
    float gate5X = startX + unitWidth * 10;
    
    // VẼ CÁC CỘT TƯỜNG (từ mặt đất lên đỉnh tường)
    // Cột 1: Từ đầu đến cổng 1
    Mesh* pillar1 = Primitives::createBox(gate1X - gateWidth/2 - startX, wallHeight, wallThickness);
    meshes.push_back(pillar1);
    
    // Cột 2: Giữa cổng 1 và 2
    Mesh* pillar2 = Primitives::createBox(gate2X - gateWidth/2 - (gate1X + gateWidth/2), wallHeight, wallThickness);
    meshes.push_back(pillar2);
    
    // Cột 3: Giữa cổng 2 và 3
    Mesh* pillar3 = Primitives::createBox(gate3X - gateWidthCenter/2 - (gate2X + gateWidth/2), wallHeight, wallThickness);
    meshes.push_back(pillar3);
    
    // Cột 4: Giữa cổng 3 và 4
    Mesh* pillar4 = Primitives::createBox(gate4X - gateWidth/2 - (gate3X + gateWidthCenter/2), wallHeight, wallThickness);
    meshes.push_back(pillar4);
    
    // Cột 5: Giữa cổng 4 và 5
    Mesh* pillar5 = Primitives::createBox(gate5X - gateWidth/2 - (gate4X + gateWidth/2), wallHeight, wallThickness);
    meshes.push_back(pillar5);
    
    // Cột 6: Từ cổng 5 đến cuối
    Mesh* pillar6 = Primitives::createBox(startX + wallWidth - (gate5X + gateWidth/2), wallHeight, wallThickness);
    meshes.push_back(pillar6);
    
    // TƯỜNG TRÊN MỖI CỔNG (từ Y=5.25 đến Y=10.5)
    float topWallHeight = gateHeight;
    
    Mesh* topWall1 = Primitives::createBox(gateWidth, topWallHeight, wallThickness);
    meshes.push_back(topWall1);
    
    Mesh* topWall2 = Primitives::createBox(gateWidth, topWallHeight, wallThickness);
    meshes.push_back(topWall2);
    
    Mesh* topWall3 = Primitives::createBox(gateWidthCenter, topWallHeight, wallThickness);
    meshes.push_back(topWall3);
    
    Mesh* topWall4 = Primitives::createBox(gateWidth, topWallHeight, wallThickness);
    meshes.push_back(topWall4);
    
    Mesh* topWall5 = Primitives::createBox(gateWidth, topWallHeight, wallThickness);
    meshes.push_back(topWall5);
}

void HoangThanh::createFloors()
{
    // TẦNG 1: 5 cổng, KHÔNG CÓ TƯỜNG TRÊN    
    float unitWidth = FLOOR1_WIDTH / 11.0f;
    float startX = -FLOOR1_WIDTH/2;
    float gateWidthCenter = GATE1_WIDTH * 1.2f;
    
    float gate1X = startX + unitWidth * 1;
    float gate2X = startX + unitWidth * 4;
    float gate3X = startX + unitWidth * 5.5f;
    float gate4X = startX + unitWidth * 7;
    float gate5X = startX + unitWidth * 10;
    
    // 6 cột tường tầng 1 (không có tường trên)
    Mesh* pillar1 = Primitives::createBox(gate1X - GATE1_WIDTH/2 - startX, FLOOR1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(pillar1);
    
    Mesh* pillar2 = Primitives::createBox(gate2X - GATE1_WIDTH/2 - (gate1X + GATE1_WIDTH/2), FLOOR1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(pillar2);
    
    Mesh* pillar3 = Primitives::createBox(gate3X - gateWidthCenter/2 - (gate2X + GATE1_WIDTH/2), FLOOR1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(pillar3);
    
    Mesh* pillar4 = Primitives::createBox(gate4X - GATE1_WIDTH/2 - (gate3X + gateWidthCenter/2), FLOOR1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(pillar4);
    
    Mesh* pillar5 = Primitives::createBox(gate5X - GATE1_WIDTH/2 - (gate4X + GATE1_WIDTH/2), FLOOR1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(pillar5);
    
    Mesh* pillar6 = Primitives::createBox(startX + FLOOR1_WIDTH - (gate5X + GATE1_WIDTH/2), FLOOR1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(pillar6);
    
    // TƯỜNG TRÊN CÁC CỔNG TẦNG 1
    Mesh* f1topWall1 = Primitives::createBox(GATE1_WIDTH, GATE1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(f1topWall1);
    
    Mesh* f1topWall2 = Primitives::createBox(GATE1_WIDTH, GATE1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(f1topWall2);
    
    Mesh* f1topWall3 = Primitives::createBox(gateWidthCenter, GATE1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(f1topWall3);
    
    Mesh* f1topWall4 = Primitives::createBox(GATE1_WIDTH, GATE1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(f1topWall4);
    
    Mesh* f1topWall5 = Primitives::createBox(GATE1_WIDTH, GATE1_HEIGHT, FLOOR1_DEPTH);
    meshes.push_back(f1topWall5);
    
    // TƯỜNG HÀO (Tường phòng thủ bên cạnh)
    
    // TƯỜNG BÊN TRÁI (5 meshes: 2 Tường thấp, 2 Tháp, 1 Tường trên)
    // Một cổng duy nhất nằm giữa các vị trí cũ: (22.2 + 51.8) / 2 = 37.0
    float lGateX = SIDE_MOAT_WALL_WIDTH / 2.0f;  // 37.0 (ở giữa)
    
    // Tính toán biên giới hạn X
    float w1_end = lGateX - SIDE_GATE_WIDTH/2 - TOWER_WIDTH;  // 37.0 - 3.5 - 3.0 = 30.5
    float w2_start = lGateX + SIDE_GATE_WIDTH/2 + TOWER_WIDTH;  // 37.0 + 3.5 + 3.0 = 43.5
    
    // 1. Tường thấp 1 (từ đầu đến tháp trái)
    meshes.push_back(Primitives::createBox(w1_end, LOW_WALL_HEIGHT, SIDE_WALL_DEPTH));
    // 2. Tháp Trái
    meshes.push_back(Primitives::createBox(TOWER_WIDTH, TOWER_HEIGHT, SIDE_WALL_DEPTH));
    // 3. Tường trên (phía trên cổng)
    meshes.push_back(Primitives::createBox(SIDE_GATE_WIDTH, LINTEL_HEIGHT, SIDE_WALL_DEPTH));
    // 4. Tháp Phải
    meshes.push_back(Primitives::createBox(TOWER_WIDTH, TOWER_HEIGHT, SIDE_WALL_DEPTH));
    // 5. Tường thấp 2 (từ tháp phải đến cuối)
    meshes.push_back(Primitives::createBox(SIDE_MOAT_WALL_WIDTH - w2_start, LOW_WALL_HEIGHT, SIDE_WALL_DEPTH));
    
    // TƯỜNG BÊN PHẢI (5 meshes) - Kích thước y hệt
    // 6. Tường thấp 1
    meshes.push_back(Primitives::createBox(w1_end, LOW_WALL_HEIGHT, SIDE_WALL_DEPTH));
    // 7. Tháp Trái
    meshes.push_back(Primitives::createBox(TOWER_WIDTH, TOWER_HEIGHT, SIDE_WALL_DEPTH));
    // 8. Tường trên
    meshes.push_back(Primitives::createBox(SIDE_GATE_WIDTH, LINTEL_HEIGHT, SIDE_WALL_DEPTH));
    // 9. Tháp Phải
    meshes.push_back(Primitives::createBox(TOWER_WIDTH, TOWER_HEIGHT, SIDE_WALL_DEPTH));
    // 10. Tường thấp 2
    meshes.push_back(Primitives::createBox(SIDE_MOAT_WALL_WIDTH - w2_start, LOW_WALL_HEIGHT, SIDE_WALL_DEPTH));
    
    // ===== CẦU THANG (16 meshes) =====
    // Cầu thang 1 (Đất -> Tường thấp): 5 bậc, từ Sau (Z < -4) đến Tường (Z = -4)
    float stair1StepHeight = LOW_WALL_HEIGHT / 5.0f; // 9.1 / 5 = 1.82
    float stair1StepDepth = 2.0f;
    float stairWidth = 4.0f;
    
    // Cầu thang Trái 1 (Indices 29-33)
    for(int i=0; i<5; i++) {
        meshes.push_back(Primitives::createBox(stairWidth, stair1StepHeight * (i+1), stair1StepDepth));
    }
    // Cầu thang Phải 1 (Indices 34-38)
    for(int i=0; i<5; i++) {
        meshes.push_back(Primitives::createBox(stairWidth, stair1StepHeight * (i+1), stair1StepDepth));
    }
    
    // Cầu thang 2 (Tường thấp -> Tầng 1): 3 bậc, trên đỉnh Tường, leo theo trục X lên Floor 1
    float stair2Height = FLOOR1_HEIGHT - LOW_WALL_HEIGHT; // 14.0 - 9.1 = 4.9
    float stair2StepHeight = stair2Height / 3.0f; // 1.63
    float stair2StepWidth = 2.0f; // Chiều dài bậc theo trục X
    float stair2Depth = SIDE_WALL_DEPTH * 0.5f; // Một nửa độ sâu của tường
    
    // Cầu thang Trái 2 (Indices 39-41)
    for(int i=0; i<3; i++) {
        meshes.push_back(Primitives::createBox(stair2StepWidth, stair2StepHeight * (i+1), stair2Depth));
    }
    // Cầu thang Phải 2 (Indices 42-44)
    for(int i=0; i<3; i++) {
        meshes.push_back(Primitives::createBox(stair2StepWidth, stair2StepHeight * (i+1), stair2Depth));
    }

    // TẦNG 2: Rộng = 1/3 tầng 1, Dày = 3/4 tầng 1, CÓ 3 CỔNG
    // Dimensions uses static constants (FLOOR2_..., GATE2_...)
    // Aliases removed
    
    // Vị trí 3 cổng tầng 2
    float unit2 = FLOOR2_WIDTH / 7.0f;
    float start2X = -FLOOR2_WIDTH/2;
    float gate2_left = start2X + unit2 * 1.5f;
    float gate2_center = 0.0f;  // Cổng giữa ở trung tâm
    float gate2_right = start2X + unit2 * 5.5f;
    
    // 4 cột + 3 tường trên (tất cả cổng đều cùng kích thước)
    // Cột 1: Từ đầu đến cổng trái
    Mesh* f2pillar1 = Primitives::createBox(gate2_left - GATE2_WIDTH/2 - start2X, FLOOR2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2pillar1);
    
    // Cột 2: Giữa cổng trái và cổng giữa
    Mesh* f2pillar2 = Primitives::createBox(gate2_center - GATE2_WIDTH/2 - (gate2_left + GATE2_WIDTH/2), FLOOR2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2pillar2);
    
    // Cột 3: Giữa cổng giữa và cổng phải
    Mesh* f2pillar3 = Primitives::createBox(gate2_right - GATE2_WIDTH/2 - (gate2_center + GATE2_WIDTH/2), FLOOR2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2pillar3);
    
    // Cột 4: Từ cổng phải đến cuối
    Mesh* f2pillar4 = Primitives::createBox(start2X + FLOOR2_WIDTH - (gate2_right + GATE2_WIDTH/2), FLOOR2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2pillar4);
    
    // Top walls (tất cả cùng kích thước)
    Mesh* f2topWallLeft = Primitives::createBox(GATE2_WIDTH, GATE2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2topWallLeft);
    
    Mesh* f2topWallCenter = Primitives::createBox(GATE2_WIDTH, GATE2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2topWallCenter);
    
    Mesh* f2topWallRight = Primitives::createBox(GATE2_WIDTH, GATE2_HEIGHT, FLOOR2_DEPTH);
    meshes.push_back(f2topWallRight);
    
    // TẦNG 3: Kích thước cố định từ hằng số
    // gate3Height và gate3Width là hằng số static
    
    // 2 cột (full chiều cao) + 1 tường trên (nửa chiều cao) - giống pattern tầng 1
    Mesh* f3pillarLeft = Primitives::createBox((FLOOR3_WIDTH - GATE3_WIDTH)/2, FLOOR3_HEIGHT, FLOOR3_DEPTH);
    meshes.push_back(f3pillarLeft);
    
    Mesh* f3pillarRight = Primitives::createBox((FLOOR3_WIDTH - GATE3_WIDTH)/2, FLOOR3_HEIGHT, FLOOR3_DEPTH);
    meshes.push_back(f3pillarRight);
    
    Mesh* f3topWall = Primitives::createBox(GATE3_WIDTH, GATE3_HEIGHT, FLOOR3_DEPTH);
    meshes.push_back(f3topWall);
}

void HoangThanh::createRoof()
{
    // Tầng 3 dimensions (for roof calculations)
    
    // MÁI LỚN (hình chóp tứ giác cụt lớn)
    float roof1BottomWidth = FLOOR3_WIDTH * 1.25f;   // 7.22
    float roof1BottomDepth = FLOOR3_DEPTH * 1.25f;   // 5.0
    float roof1TopWidth = FLOOR3_WIDTH * 0.5f;       // 2.89
    float roof1TopDepth = FLOOR3_DEPTH * 0.5f;       // 2.0

    Mesh* roofLarge = Primitives::createTruncatedPyramid(
        roof1BottomWidth, roof1BottomDepth,
        roof1TopWidth, roof1TopDepth,
        ROOF1_HEIGHT
    );
    meshes.push_back(roofLarge);
    
    // MÁI NHỎ (hình chóp tứ giác cụt nhỏ, đặt trên mái lớn)
    float roof2BottomWidth = FLOOR3_WIDTH * 0.75f;   // 4.34
    float roof2BottomDepth = FLOOR3_DEPTH * 0.75f;   // 3.0
    float roof2TopWidth = FLOOR3_WIDTH * 0.3f;       // 1.73
    float roof2TopDepth = FLOOR3_DEPTH * 0.3f;       // 1.2
    
    Mesh* roofSmall = Primitives::createTruncatedPyramid(
        roof2BottomWidth, roof2BottomDepth,
        roof2TopWidth, roof2TopDepth,
        ROOF2_HEIGHT
    );
    meshes.push_back(roofSmall);
}

void HoangThanh::createMoatGateRoofs()
{
    // Cổng hào dimensions (từ createFloors)
    
    // Cập nhật Quy tắc Tỷ lệ (Chiều rộng X của mái phải che phủ toàn bộ cấu trúc cổng = Cổng + 2 Tháp)
    float totalGateWidth = SIDE_GATE_WIDTH + 2 * TOWER_WIDTH; // 7.0 + 2*3.0 = 13.0
    
    // Width (X): Dựa trên Tổng chiều rộng cổng (13.0)
    // Depth (Z): Dựa trên Chiều sâu tường bên (8.0) - Người dùng nói Z đúng (1.6x = 12.8)
    
    float r1BottomW = totalGateWidth * 1.25f;  // 13.0 * 1.25 = 16.25 (Rộng hơn 13.0)
    float r1BottomD = SIDE_WALL_DEPTH * 1.6f;    // 12.8 (Giữ nguyên)
    float r1TopW = totalGateWidth * 0.6f;      // 7.8
    float r1TopD = SIDE_WALL_DEPTH * 0.7f;
    // Removed alias r1Height

    float r2BottomW = totalGateWidth * 0.9f;   // 11.7
    float r2BottomD = SIDE_WALL_DEPTH * 1.1f;
    float r2TopW = totalGateWidth * 0.4f;
    float r2TopD = SIDE_WALL_DEPTH * 0.4f;
    // Removed alias r2Height
    
    // Tạo 2 bộ mái (Trái, Phải) - CHỈ SỐ MỚI
    // Chỉ số cũ 57-64 (4 cổng)
    // Chỉ số mới 54-57 (2 cổng):
    // 54: Lớn Trái
    // 55: Nhỏ Trái
    // 56: Lớn Phải
    // 57: Nhỏ Phải
    
    for(int i=0; i<2; i++) {
        // Large Roof
        meshes.push_back(Primitives::createTruncatedPyramid(
            r1BottomW, r1BottomD, r1TopW, r1TopD, MOAT_ROOF1_HEIGHT
        ));
        
        // Small Roof
        meshes.push_back(Primitives::createTruncatedPyramid(
            r2BottomW, r2BottomD, r2TopW, r2TopD, MOAT_ROOF2_HEIGHT
        ));
    }
}

void HoangThanh::draw(Shader& shader)
{
    // Rendering được xử lý trong main.cpp
    // Hàm này chỉ để placeholder
}
