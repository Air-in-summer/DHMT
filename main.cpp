// main.cpp - Hoàng Thành Thăng Long
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "core/InputController.h"
#include "core/SceneRenderer.h"
#include "rendering/Shader.h"
#include "models/Mesh.h"
#include "models/Primitives.h"
#include "models/Texture.h"
#include "objects/HoangThanh.h"
#include "objects/CotCo.h"
#include "objects/Tree.h"
#include "objects/Person.h"
#include "objects/Lantern.h"
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>

// Function prototypes
// Callback implementation
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
void initRain();
void updateEnvironment(float dt);
void renderRain(Shader& shader);

// Cài đặt kích thước màn hình
const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 1000;

// Camera quan sát (Vị trí ban đầu: 0, 15, 50)
Camera camera(glm::vec3(0.0f, 15.0f, 50.0f));
// Timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Điều khiển nhân vật
bool controlPlayer = false;  // Chuyển đổi giữa Camera tự do và Điều khiển nhân vật
Person* player = nullptr;    // Player character
float jumpVelocity = 0.0f;   // For jump physics
const float JUMP_FORCE = 8.0f;
const float GRAVITY = 20.0f;

// Input Controller
InputController* inputController = nullptr;

// Hệ thống Thời tiết & Thời gian
struct RainDrop {
    glm::vec3 position;
    float speed;
};
std::vector<RainDrop> rainSystem;
const int MAX_RAIN_PARTICLES = 1000;
unsigned int rainVAO = 0, rainVBO = 0;



float dayTime = 0.0f; // 0 to 60 seconds
const float DAY_DURATION = 60.0f;
const float DAY_PHASE = 35.0f; // 0-35 is Day, 35-60 is Night
int currentWeather = 0; // 0 = Sunny, 1 = Rainy
glm::vec3 skyColor(0.53f, 0.81f, 0.92f);
glm::vec3 lightColor(1.0f); // Default light color
glm::vec3 lightPos(100.0f, 150.0f, 100.0f); // Global light position
float currentAmbient = 0.5f; // Default ambient
bool isNight = false;

// Function prototypes
void initRain();
void updateEnvironment(float dt);
void renderRain(Shader& shader);

int main()
{
    // Khởi tạo thư viện GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Tạo cửa sổ ứng dụng
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Hoàng Thành Thăng Long", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Khởi tạo bộ điều khiển đầu vào (Singleton)
    static InputController controller(camera, player, controlPlayer, jumpVelocity, SCR_WIDTH, SCR_HEIGHT);
    inputController = &controller;
    
    // Set callbacks using static wrappers from InputController
    glfwSetCursorPosCallback(window, InputController::MouseCallbackWrapper);
    glfwSetScrollCallback(window, InputController::ScrollCallbackWrapper);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Khởi tạo GLAD để quản lý con trỏ hàm OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // OpenGL state
    glEnable(GL_DEPTH_TEST);

    // Biên dịch và liên kết Shader
    Shader shader("shaders/basic.vs", "shaders/basic.fs");
    Shader depthShader("shaders/shadow_depth.vs", "shaders/shadow_depth.fs");
    
    // Cấu hình Shadow Mapping (Đổ bóng)
    const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;
    unsigned int depthMapFBO;
    glGenFramebuffers(1, &depthMapFBO);
    
    unsigned int depthMap;
    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Tải toàn bộ Texture cho cảnh
    Texture* stoneTexture = new Texture("assets/textures/stone.png");
    Texture* concreteTexture = new Texture("assets/textures/concrete.png");
    Texture* grassTexture = new Texture("assets/textures/grass.png");
    Texture* roofTexture = new Texture("assets/textures/roof.png");
    Texture* yellowTexture = new Texture("assets/textures/yellow_wall.jpg");
    Texture* flagTexture = new Texture("assets/textures/vietnam_flag.png");
    Texture* daivietFlagTexture = new Texture("assets/textures/daiviet_flag.png");
    Texture* woodTexture = new Texture("assets/textures/wood.png");
    Texture* barkTexture = new Texture("assets/textures/tree_bark.jpg");
    Texture* leafTexture = new Texture("assets/textures/tree_leaves.png");
    Texture* flowerTexture = new Texture("assets/textures/flower.jpg");
    Texture* redFlowerTexture = new Texture("assets/textures/red_flower.png");
    
    // Khởi tạo các đối tượng trong cảnh (Hoàng Thành, Cột Cờ)
    HoangThanh* hoangThanh = new HoangThanh(glm::vec3(0.0f, 0.0f, 0.0f));
    // Flag Pole 1: Left
    CotCo* cotCo = new CotCo(glm::vec3(-17.33f, 14.0f, 0.0f));
    // Flag Pole 2: Right (Symmetric)
    CotCo* cotCo2 = new CotCo(glm::vec3(17.33f, 14.0f, 0.0f));
    
    // Tạo cây trang trí (tạo ngẫu nhiên vị trí và kích thước)
    srand(static_cast<unsigned int>(time(0))); // Seed global rand
    std::vector<Tree*> trees;
    float startZ = -30.0f;
    float spacingZ = 10.0f;
    
    // Original trees behind citadel (keep as DECIDUOUS)
    for(int i = 0; i < 5; i++) {
        float z = startZ - i * spacingZ;
        
        // Random scale between 4.5 and 6.0
        float scale1 = 4.5f + (rand() % 150) / 100.0f;
        float scale2 = 4.5f + (rand() % 150) / 100.0f;
        
        // Seeds
        int seed1 = i * 123 + 1;
        int seed2 = i * 456 + 2;
        
        // Left Row (DECIDUOUS)
        trees.push_back(new Tree(glm::vec3(-40.0f, 0.0f, z), scale1, seed1, DECIDUOUS));
        // Right Row (DECIDUOUS)
        trees.push_back(new Tree(glm::vec3(40.0f, 0.0f, z), scale2, seed2, DECIDUOUS));
    }
    
    // MỚI: Cây bonsai hình nón ở các bãi cỏ phía trước
    // Chiều cao mục tiêu: 0.5 * floor1Height = 0.5 * 14.0 = 7.0
    // trunk ~3.0*scale + cone 4.0*scale = 7.0*scale total
    // So scale = 7.0 / 7.0 = 1.0
    float bonsaiScale = 1.5f;
    float bonsaiZ = 20.0f;     // Same Z as grass patches (distance from wall)
    
    // Tính toán vị trí trung tâm các bãi cỏ (dựa trên các cổng)
    float startX = -HoangThanh::FLOOR1_WIDTH/2;
    float unitWidth = HoangThanh::FLOOR1_WIDTH / 11.0f;
    float gateWidth = 3.5f;
    float gate1X = startX + unitWidth * 1;
    float gate2X = startX + unitWidth * 4;
    float gate4X = startX + unitWidth * 7;
    float gate5X = startX + unitWidth * 10;
    
    // Moat gate positions (centered in side walls)
    float sideWallWidth = 74.0f;  // HoangThanh::SIDE_MOAT_WALL_WIDTH
    float sideGateWidth = 7.0f;   // HoangThanh::SIDE_GATE_WIDTH
    float lMoatGateX = -26.0f - sideWallWidth + (sideWallWidth / 2.0f);  // -63.0
    float rMoatGateX = 26.0f + (sideWallWidth / 2.0f);                   // +63.0
    
    // 6 Grass patches with new boundaries
    float grass1Left = startX - sideWallWidth;  // -100
    float grass1Right = lMoatGateX - sideGateWidth/2;  // -66.5
    float grass1CenterX = (grass1Left + grass1Right) / 2.0f;
    
    float grass2Left = lMoatGateX + sideGateWidth/2;  // -59.5
    float grass2Right = gate1X - gateWidth/2;
    float grass2CenterX = (grass2Left + grass2Right) / 2.0f;
    
    float grass3Left = gate1X + gateWidth/2;
    float grass3Right = gate2X - gateWidth/2;
    float grass3CenterX = (grass3Left + grass3Right) / 2.0f;
    
    float grass4Left = gate4X + gateWidth/2;
    float grass4Right = gate5X - gateWidth/2;
    float grass4CenterX = (grass4Left + grass4Right) / 2.0f;
    
    float grass5Left = gate5X + gateWidth/2;
    float grass5Right = rMoatGateX - sideGateWidth/2;  // +59.5
    float grass5CenterX = (grass5Left + grass5Right) / 2.0f;
    
    float grass6Left = rMoatGateX + sideGateWidth/2;  // +66.5
    float grass6Right = startX + HoangThanh::FLOOR1_WIDTH + sideWallWidth;  // +100
    float grass6CenterX = (grass6Left + grass6Right) / 2.0f;
    
    // Grass patch 1: 2 trees (left and right of center)
    float offset1 = (grass1Right - grass1Left) * 0.25f;
    trees.push_back(new Tree(glm::vec3(grass1CenterX - offset1, 0.0f, bonsaiZ), bonsaiScale, 1001, CONICAL));
    trees.push_back(new Tree(glm::vec3(grass1CenterX + offset1, 0.0f, bonsaiZ), bonsaiScale, 1002, CONICAL));
    
    // Grass patch 2: 2 trees (left and right of center)
    float offset2 = (grass2Right - grass2Left) * 0.25f;
    trees.push_back(new Tree(glm::vec3(grass2CenterX - offset2, 0.0f, bonsaiZ), bonsaiScale, 1003, CONICAL));
    trees.push_back(new Tree(glm::vec3(grass2CenterX + offset2, 0.0f, bonsaiZ), bonsaiScale, 1009, CONICAL));
    
    // Grass patch 3: 1 tree (center)
    trees.push_back(new Tree(glm::vec3(grass3CenterX, 0.0f, bonsaiZ), bonsaiScale, 1004, CONICAL));
    
    // Grass patch 4: 1 tree (center)
    trees.push_back(new Tree(glm::vec3(grass4CenterX, 0.0f, bonsaiZ), bonsaiScale, 1005, CONICAL));
    
    // Grass patch 5: 2 trees (left and right of center)
    float offset5 = (grass5Right - grass5Left) * 0.25f;
    trees.push_back(new Tree(glm::vec3(grass5CenterX - offset5, 0.0f, bonsaiZ), bonsaiScale, 1006, CONICAL));
    trees.push_back(new Tree(glm::vec3(grass5CenterX + offset5, 0.0f, bonsaiZ), bonsaiScale, 1010, CONICAL));
    
    // Grass patch 6: 2 trees (left and right of center)
    float offset6 = (grass6Right - grass6Left) * 0.25f;
    trees.push_back(new Tree(glm::vec3(grass6CenterX - offset6, 0.0f, bonsaiZ), bonsaiScale, 1007, CONICAL));
    trees.push_back(new Tree(glm::vec3(grass6CenterX + offset6, 0.0f, bonsaiZ), bonsaiScale, 1008, CONICAL));

    // ===== PALACE DIMENSIONS (shared by both palaces) =====
    float palaceWidth = 12.0f;
    float palaceDepth = 10.0f;
    float palaceHeight = 8.0f;
    float doorWidth = 2.5f;
    float wallSegmentWidth = (palaceWidth - doorWidth) / 2.0f;

    // ===== SMALL PALACE 2 (Cung điện 2) - Back-Right Corner (replaces pond) =====
    glm::vec3 palace2Center(62.0f, palaceHeight/2, -68.0f);
    
    // Palace 2 wall segments (same as palace 1)
    Mesh* palace2LeftWall = Primitives::createBox(wallSegmentWidth, palaceHeight, palaceDepth);
    Mesh* palace2RightWall = Primitives::createBox(wallSegmentWidth, palaceHeight, palaceDepth);
    Mesh* palace2Lintel = Primitives::createBox(doorWidth, palaceHeight * 0.3f, palaceDepth);
    Mesh* palace2BackWall = Primitives::createBox(palaceWidth, palaceHeight, 0.8f);
    
    // Palace 2 roof
    Mesh* palace2Roof = Primitives::createTruncatedPyramid(
        14.0f, 12.0f,  // Bottom
        8.0f, 6.0f,     // Top
        3.0f);          // Height

    // ===== SMALL PALACE 1 (Cung điện) - Back-Left Corner =====
    glm::vec3 palaceCenter(-62.0f, palaceHeight/2, -68.0f);
    
    // Palace 1 wall segments (with door in front)
    Mesh* palaceLeftWall = Primitives::createBox(wallSegmentWidth, palaceHeight, palaceDepth);
    Mesh* palaceRightWall = Primitives::createBox(wallSegmentWidth, palaceHeight, palaceDepth);
    Mesh* palaceLintel = Primitives::createBox(doorWidth, palaceHeight * 0.3f, palaceDepth);
    Mesh* palaceBackWall = Primitives::createBox(palaceWidth, palaceHeight, 0.8f);
    
    // Palace 1 roof (truncated pyramid)
    Mesh* palaceRoof = Primitives::createTruncatedPyramid(
        14.0f, 12.0f,  // Bottom (slightly larger than base)
        8.0f, 6.0f,     // Top
        3.0f);          // Height

    // ===== TẠO NGƯỜI DÂN VÀ CHƯỚNG NGẠI VẬT =====
    std::vector<Person*> people;
    std::vector<glm::vec3> circularObstacles;  // vec3(x, z, radius)
    std::vector<glm::vec4> rectangularObstacles; // vec4(centerX, centerZ, halfWidth, halfDepth)
    
    // Thêm vị trí cây vào danh sách vật cản hình tròn
    for(const auto& tree : trees) {
        circularObstacles.push_back(glm::vec3(tree->position.x, tree->position.z, 3.0f));
    }
    
    // Calculate grass patch dimensions (reuse all existing variables from tree section)
    float grassZ = 45.0f;
    float grassDepth = 60.0f;
    // Calculate widths from existing left/right variables
    float grass1Width = grass1Right - grass1Left;
    float grass2Width = grass2Right - grass2Left;
    float grass3Width = grass3Right - grass3Left;
    float grass4Width = grass4Right - grass4Left;
    float grass5Width = grass5Right - grass5Left;
    float grass6Width = grass6Right - grass6Left;
    
    // Thêm các bãi cỏ vào danh sách vật cản hình chữ nhật (6 bãi)
    rectangularObstacles.push_back(glm::vec4(grass1CenterX, grassZ, grass1Width/2, grassDepth/2));
    rectangularObstacles.push_back(glm::vec4(grass2CenterX, grassZ, grass2Width/2, grassDepth/2));
    rectangularObstacles.push_back(glm::vec4(grass3CenterX, grassZ, grass3Width/2, grassDepth/2));
    rectangularObstacles.push_back(glm::vec4(grass4CenterX, grassZ, grass4Width/2, grassDepth/2));
    rectangularObstacles.push_back(glm::vec4(grass5CenterX, grassZ, grass5Width/2, grassDepth/2));
    rectangularObstacles.push_back(glm::vec4(grass6CenterX, grassZ, grass6Width/2, grassDepth/2));
    
    // Palace collision obstacles
    // Palace 1 (Left): X=-62, Z=-68, W=12, D=10
    rectangularObstacles.push_back(glm::vec4(-62.0f, -68.0f, 6.0f, 5.0f));
    
    // Palace 2 (Right): X=62, Z=-68, W=12, D=10
    rectangularObstacles.push_back(glm::vec4(62.0f, -68.0f, 6.0f, 5.0f));
    
    // Back Side Walls collision
    // Left Side Wall (X=-30, Z=-26, W=8, D=44)
    rectangularObstacles.push_back(glm::vec4(-30.0f, -26.0f, 4.0f, 22.0f));
    
    // Right Side Wall (X=30, Z=-26, W=8, D=44)
    rectangularObstacles.push_back(glm::vec4(30.0f, -26.0f, 4.0f, 22.0f));
    
    // MỚI: Vật cản cho Tường bao hồ (Trái và Phải)
    // Mỗi bên có 5 đoạn: Tường thấp 1, Tháp 1, (Cổng - không va chạm), Tháp 2, Tường thấp 2
    float lGateX_moat = HoangThanh::SIDE_MOAT_WALL_WIDTH / 2.0f;  // 37.0
    float w1_end_moat = lGateX_moat - HoangThanh::SIDE_GATE_WIDTH/2 - HoangThanh::TOWER_WIDTH;  // 30.5
    float w2_start_moat = lGateX_moat + HoangThanh::SIDE_GATE_WIDTH/2 + HoangThanh::TOWER_WIDTH;  // 43.5
    float w2_len_moat = HoangThanh::SIDE_MOAT_WALL_WIDTH - w2_start_moat;  // 30.5
    float moatWallZ = 0.0f;
    
    // LEFT Moat Wall (base X = -100)
    float lBaseX_moat = -26.0f - HoangThanh::SIDE_MOAT_WALL_WIDTH;
    // Low Wall 1: from 0 to w1_end (30.5)
    rectangularObstacles.push_back(glm::vec4(lBaseX_moat + w1_end_moat/2, moatWallZ, w1_end_moat/2, HoangThanh::SIDE_WALL_DEPTH/2));
    // Tower 1: at w1_end + towerWidth/2
    rectangularObstacles.push_back(glm::vec4(lBaseX_moat + w1_end_moat + HoangThanh::TOWER_WIDTH/2, moatWallZ, HoangThanh::TOWER_WIDTH/2, HoangThanh::SIDE_WALL_DEPTH/2));
    // GATE at lGateX (37.0) - NO COLLISION
    // Tower 2: at w2_start - towerWidth/2
    rectangularObstacles.push_back(glm::vec4(lBaseX_moat + w2_start_moat - HoangThanh::TOWER_WIDTH/2, moatWallZ, HoangThanh::TOWER_WIDTH/2, HoangThanh::SIDE_WALL_DEPTH/2));
    // Low Wall 2: from w2_start to end
    rectangularObstacles.push_back(glm::vec4(lBaseX_moat + w2_start_moat + w2_len_moat/2, moatWallZ, w2_len_moat/2, HoangThanh::SIDE_WALL_DEPTH/2));
    
    // RIGHT Moat Wall (base X = +26)
    float rBaseX_moat = 26.0f;
    // Low Wall 1
    rectangularObstacles.push_back(glm::vec4(rBaseX_moat + w1_end_moat/2, moatWallZ, w1_end_moat/2, HoangThanh::SIDE_WALL_DEPTH/2));
    // Tower 1
    rectangularObstacles.push_back(glm::vec4(rBaseX_moat + w1_end_moat + HoangThanh::TOWER_WIDTH/2, moatWallZ, HoangThanh::TOWER_WIDTH/2, HoangThanh::SIDE_WALL_DEPTH/2));
    // GATE - NO COLLISION
    // Tower 2
    rectangularObstacles.push_back(glm::vec4(rBaseX_moat + w2_start_moat - HoangThanh::TOWER_WIDTH/2, moatWallZ, HoangThanh::TOWER_WIDTH/2, HoangThanh::SIDE_WALL_DEPTH/2));
    // Low Wall 2
    rectangularObstacles.push_back(glm::vec4(rBaseX_moat + w2_start_moat + w2_len_moat/2, moatWallZ, w2_len_moat/2, HoangThanh::SIDE_WALL_DEPTH/2));
    
    // NEW: Collision for Floor 1 Front Top Walls (6 segments between gates)
    // Floor 1 has 5 gates: gate1, gate2, gate3 (center - still open), gate4, gate5
    // Between gates are 6 top walls, but we only add collision (excluding Gate 3)
    float floor1WallZ = -8.0f;  // Match Floor 1 rendering position
    float floor1WallDepth = HoangThanh::FLOOR1_DEPTH;  // 24.0
    
    // Calculate wall positions between gates
    // Wall 1: from startX to left of gate1
    float wall1Left = startX;
    float wall1Right = gate1X - gateWidth/2;
    rectangularObstacles.push_back(glm::vec4((wall1Left + wall1Right)/2, floor1WallZ, (wall1Right - wall1Left)/2, floor1WallDepth/2));
    
    // Wall 2: from right of gate1 to left of gate2
    float wall2Left = gate1X + gateWidth/2;
    float wall2Right = gate2X - gateWidth/2;
    rectangularObstacles.push_back(glm::vec4((wall2Left + wall2Right)/2, floor1WallZ, (wall2Right - wall2Left)/2, floor1WallDepth/2));
    
    // Gate 3 position (center) - calculate but DON'T add collision
    float gate3X = startX + unitWidth * 5.5f;  // Center gate
    
    // Wall 3: from right of gate2 to left of gate3 (center gate - still open)
    float wall3Left = gate2X + gateWidth/2;
    float wall3Right = gate3X - gateWidth/2;
    rectangularObstacles.push_back(glm::vec4((wall3Left + wall3Right)/2, floor1WallZ, (wall3Right - wall3Left)/2, floor1WallDepth/2));
    
    // Wall 4: from right of gate3 to left of gate4
    float wall4Left = gate3X + gateWidth/2;
    float wall4Right = gate4X - gateWidth/2;
    rectangularObstacles.push_back(glm::vec4((wall4Left + wall4Right)/2, floor1WallZ, (wall4Right - wall4Left)/2, floor1WallDepth/2));
    
    // Wall 5: from right of gate4 to left of gate5
    float wall5Left = gate4X + gateWidth/2;
    float wall5Right = gate5X - gateWidth/2;
    rectangularObstacles.push_back(glm::vec4((wall5Left + wall5Right)/2, floor1WallZ, (wall5Right - wall5Left)/2, floor1WallDepth/2));
    
    // Wall 6: from right of gate5 to end
    float wall6Left = gate5X + gateWidth/2;
    float wall6Right = startX + HoangThanh::FLOOR1_WIDTH;
    rectangularObstacles.push_back(glm::vec4((wall6Left + wall6Right)/2, floor1WallZ, (wall6Right - wall6Left)/2, floor1WallDepth/2));
    
    // Hàm kiểm tra vị trí xuất hiện có an toàn không (không va chạm)
    auto isSafeSpawn = [&](glm::vec3 pos) -> bool {
        // Check citadel walls (with gate exceptions)
        if (pos.x > -26.0f && pos.x < 26.0f && pos.z > -5.0f && pos.z < 5.0f) {
            bool inGate1 = (pos.x > gate1X - gateWidth/2 && pos.x < gate1X + gateWidth/2);
            bool inGate2 = (pos.x > gate2X - gateWidth/2 && pos.x < gate2X + gateWidth/2);
            bool inGate4 = (pos.x > gate4X - gateWidth/2 && pos.x < gate4X + gateWidth/2);
            bool inGate5 = (pos.x > gate5X - gateWidth/2 && pos.x < gate5X + gateWidth/2);
            if (!inGate1 && !inGate2 && !inGate4 && !inGate5) return false;
        }
        
        // Check trees
        for (const auto& obs : circularObstacles) {
            float dist = glm::length(glm::vec2(pos.x - obs.x, pos.z - obs.z));
            if (dist < 0.5f + obs.y) return false;
        }
        
        // Check grass patches
        for (const auto& rect : rectangularObstacles) {
            float left = rect.x - rect.z;
            float right = rect.x + rect.z;
            float bottom = rect.y - rect.w;
            float top = rect.y + rect.w;
            if (pos.x + 0.5f > left && pos.x - 0.5f < right &&
                pos.z + 0.5f > bottom && pos.z - 0.5f < top) return false;
        }
        return true;
    };
    
    // Create 8 people at verified safe starting positions
    std::vector<glm::vec3> spawnPositions = {
        glm::vec3(-85.0f, 0.0f, -50.0f),   // Far left back
        glm::vec3(85.0f, 0.0f, -50.0f),    // Far right back
        glm::vec3(-85.0f, 0.0f, -60.0f),  // Far left back (ok)
        glm::vec3(85.0f, 0.0f, -60.0f),   // Far right back (ok)
        glm::vec3(0.0f, 0.0f, 68.0f),     // Center front (very far) (ok)
        glm::vec3(-50.0f, 0.0f, -30.5f),   // Left side (front of citadel)
        glm::vec3(50.0f, 0.0f, -30.5f),    // Right side (front of citadel)
        glm::vec3(0.0f, 0.0f, -68.0f)     // Center back (very far) (ok)
    };
    
    std::vector<float> speeds = {3.0f, 2.5f, 2.8f, 3.2f, 2.7f, 3.1f, 2.9f, 2.6f};
    //std::vector<float> speeds = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    for (size_t i = 0; i < spawnPositions.size(); i++) {
        if (isSafeSpawn(spawnPositions[i])) {
            people.push_back(new Person(spawnPositions[i], speeds[i]));
        }
    }
    
    // Create player character (special, controllable)
    player = new Person(glm::vec3(0.0f, 0.0f, 30.0f), 0.0f);  // Center front, no auto-movement

    Mesh* ground = Primitives::createPlane(200.0f, 170.0f);
    Mesh* grassPatch = Primitives::createBox(1.0f, 0.1f, 1.0f);  // Thin box for grass (has bottom face)
    
    // Create custom oval mesh (ellipse)
    std::vector<Vertex> ovalVertices;
    std::vector<unsigned int> ovalIndices;
    int segments = 32;
    
    // Center vertex
    ovalVertices.push_back(Vertex(
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec2(0.5f, 0.5f)
    ));
    
    // Ellipse vertices
    for(int i = 0; i <= segments; i++) {
        float theta = (float)i / segments * 2.0f * 3.14159f;
        float x = cos(theta);
        float z = sin(theta);
        
        ovalVertices.push_back(Vertex(
            glm::vec3(x, 0.0f, z),
            glm::vec3(0.0f, 1.0f, 0.0f),
            glm::vec2((x + 1.0f) * 0.5f, (z + 1.0f) * 0.5f)
        ));
    }
    
    // Indices (triangles from center)
    for(int i = 1; i <= segments; i++) {
        ovalIndices.push_back(0);
        ovalIndices.push_back(i);
        ovalIndices.push_back(i + 1);
    }
    
    Mesh* flowerPond = new Mesh(ovalVertices, ovalIndices);
    
    // Tạo mesh cho đèn lồng (Cột, Thân, Nắp)
    Mesh* lanternPole = Primitives::createCylinder(0.1f, 4.0f, 8);     // Cột mảnh, cao 4m
    Mesh* lanternBody = Primitives::createCylinder(0.4f, 1.0f, 32);    // Lantern body (smoother)
    Mesh* lanternCap = Primitives::createSphere(0.45f, 8, 8);          // Top/bottom caps    

    // Khởi tạo struct chứa toàn bộ texture để truyền vào Renderer
    SceneTextures sceneTextures;
    sceneTextures.stone = stoneTexture;
    sceneTextures.concrete = concreteTexture;
    sceneTextures.grass = grassTexture;
    sceneTextures.roof = roofTexture;
    sceneTextures.yellowWall = yellowTexture;
    sceneTextures.flagVN = flagTexture;
    sceneTextures.flagDV = daivietFlagTexture;
    sceneTextures.wood = woodTexture;
    sceneTextures.bark = barkTexture;
    sceneTextures.leaf = leafTexture;
    sceneTextures.flower = flowerTexture;
    sceneTextures.redFlower = redFlowerTexture;

    // Định nghĩa các màu sắc cho đèn lồng
    glm::vec3 redLantern(0.8f, 0.1f, 0.1f);
    glm::vec3 yellowLantern(0.9f, 0.7f, 0.1f);
    glm::vec3 pinkLantern(1.0f, 0.4f, 0.7f);
    glm::vec3 greenLantern(0.1f, 0.8f, 0.1f);

    std::vector<Lantern> lanterns = {
        // 1-4: Palace corners (IN FRONT of palaces, not behind)
        Lantern(glm::vec3(-68.0f, 0.0f, -61.0f), redLantern),  // Palace 1 left front
        Lantern(glm::vec3(-56.0f, 0.0f, -61.0f), redLantern),  // Palace 1 right front
        Lantern(glm::vec3(56.0f, 0.0f, -61.0f), redLantern),   // Palace 2 left front
        Lantern(glm::vec3(68.0f, 0.0f, -61.0f), redLantern),   // Palace 2 right front
        
        // 5-8: Left moat wall
        Lantern(glm::vec3(-90.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),    // Far left edge
        Lantern(glm::vec3(-75.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),     // Left of gate
        Lantern(glm::vec3(-50.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),     // Right of gate
        Lantern(glm::vec3(-35.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),     // Right edge
        
        // 9-12: Right moat wall
        Lantern(glm::vec3(35.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),      // Left edge
        Lantern(glm::vec3(50.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),      // Left of gate
        Lantern(glm::vec3(75.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),      // Right of gate
        Lantern(glm::vec3(90.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), redLantern),     // Far right edge
        
        // 13-16: Floor 1 corners
        Lantern(glm::vec3(-21.0f, HoangThanh::FLOOR1_HEIGHT, 0.0f), greenLantern),   // Left of Dai Viet flag
        Lantern(glm::vec3(-13.5f, HoangThanh::FLOOR1_HEIGHT, 0.0f), greenLantern),   // Right of Dai Viet flag
        Lantern(glm::vec3(13.5f, HoangThanh::FLOOR1_HEIGHT, 0.0f), greenLantern),    // Left of Vietnam flag
        Lantern(glm::vec3(21.0f, HoangThanh::FLOOR1_HEIGHT, 0.0f), greenLantern),    // Right of Vietnam flag
        
        // 17-20: Floor 2 - 4 corners
        Lantern(glm::vec3(-7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -0.0f), pinkLantern),   // Back left
        Lantern(glm::vec3(7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -0.0f), pinkLantern),    // Back right
        Lantern(glm::vec3(-7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -15.0f), pinkLantern),  // Front left
        Lantern(glm::vec3(7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -15.0f), pinkLantern),   // Front right
        
        // 19-20: Left side wall
        Lantern(glm::vec3(-30.0f, HoangThanh::FLOOR1_HEIGHT, -15.0f), redLantern),    
        Lantern(glm::vec3(-30.0f, HoangThanh::FLOOR1_HEIGHT, -37.0f), redLantern),    
        
        // 21-22: Right side wall
        Lantern(glm::vec3(30.0f, HoangThanh::FLOOR1_HEIGHT, -15.0f), redLantern),     
        Lantern(glm::vec3(30.0f, HoangThanh::FLOOR1_HEIGHT, -37.0f), redLantern)
    };

    // Đóng gói toàn bộ đối tượng vào struct để truyền cho Renderer
    SceneObjects sceneObjects;
    sceneObjects.ground = ground;
    sceneObjects.grassPatch = grassPatch;
    sceneObjects.flowerPond = flowerPond;
    sceneObjects.hoangThanh = hoangThanh;
    sceneObjects.cotCo = cotCo;
    sceneObjects.cotCo2 = cotCo2;
    sceneObjects.trees = &trees;
    sceneObjects.people = &people;
    sceneObjects.player = player;
    sceneObjects.lanterns = &lanterns;
    sceneObjects.lanternPole = lanternPole;
    sceneObjects.lanternBody = lanternBody;
    sceneObjects.lanternCap = lanternCap;
    // Palaces
    sceneObjects.palaceLeftWall = palaceLeftWall;
    sceneObjects.palaceRightWall = palaceRightWall;
    sceneObjects.palaceBackWall = palaceBackWall;
    sceneObjects.palaceLintel = palaceLintel;
    sceneObjects.palaceRoof = palaceRoof;
    sceneObjects.palaceCenter = palaceCenter;
    // Palace 2
    sceneObjects.palace2LeftWall = palace2LeftWall;
    sceneObjects.palace2RightWall = palace2RightWall;
    sceneObjects.palace2BackWall = palace2BackWall;
    sceneObjects.palace2Lintel = palace2Lintel;
    sceneObjects.palace2Roof = palace2Roof;
    sceneObjects.palace2Center = palace2Center;

    // Vòng lặp chính của trò chơi
    while (!glfwWindowShouldClose(window)) {
        // Timing
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Input
        // Xử lý đầu vào (Bàn phím/Chuột)
        inputController->processInput(window, deltaTime);
        
        // Cập nhật trạng thái người dân (di chuyển tự động)
        for(Person* person : people) {
            person->update(deltaTime, circularObstacles, rectangularObstacles);
        }
        
        // Cập nhật trạng thái người chơi
        if (player != nullptr) {
            // Xử lý vật lý nhảy (Trọng lực)
            jumpVelocity -= GRAVITY * deltaTime;
            player->position.y += jumpVelocity * deltaTime;
            
            // Ground collision
            if (player->position.y < 0.0f) {
                player->position.y = 0.0f;
                jumpVelocity = 0.0f;
            }
            
            // Cập nhật vị trí và kiểm tra va chạm với môi trường
            if (!controlPlayer) {
                // Auto-movement when not controlled
                player->update(deltaTime, circularObstacles, rectangularObstacles);
            } else {
                // Manual control - check collision
                glm::vec3 newPos = player->position + player->velocity * deltaTime;
                if (!player->checkCollision(newPos, circularObstacles, rectangularObstacles)) {
                    player->position = newPos;
                }
                
                // Camera follows player (First Person View)
                // Camera follows player (First Person View)
                // Position camera at eye level + forward offset to avoid internal clipping
                glm::vec3 frontXZ = glm::normalize(glm::vec3(camera.Front.x, 0.0f, camera.Front.z));
                camera.Position = player->position + glm::vec3(0.0f, 1.6f, 0.0f) + frontXZ * 0.4f;
            }
        }

        // Render
        
        // Cập nhật môi trường (Thời gian, Thời tiết)
        updateEnvironment(deltaTime);
        
        // Tính toán vị trí mặt trời/mặt trăng (Quỹ đạo quay)
        float angle = (dayTime / DAY_DURATION) * 2.0f * 3.14159f;
        float orbitRadius = 150.0f; 
        lightPos.x = sin(angle) * orbitRadius;
        lightPos.z = cos(angle) * orbitRadius;
        lightPos.y = 150.0f; // Fixed height

        // Define lantern colors (used in both depth and lighting passes)
        glm::vec3 redLantern(0.8f, 0.1f, 0.1f);
        glm::vec3 yellowLantern(0.9f, 0.7f, 0.1f);
        glm::vec3 pinkLantern(1.0f, 0.4f, 0.7f);
        glm::vec3 greenLantern(0.1f, 0.8f, 0.1f);

        // ===== 1. PASS 1: ĐỔ BÓNG (SHADOW MAPPING) =====
        // Render cảnh từ góc nhìn của đèn để tạo bản đồ độ sâu
        glm::mat4 lightProjection = glm::ortho(-100.0f, 100.0f, -100.0f, 100.0f, 1.0f, 300.0f);
        glm::mat4 lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
        glm::mat4 lightSpaceMatrix = lightProjection * lightView;
        
        depthShader.use();
        depthShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        
        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);
        
        // Render complete scene for depth pass (all objects cast shadows)
        renderAllGeometry(depthShader, sceneObjects, sceneTextures, false);
        
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        
        // ===== 2. PASS 2: RENDER CHÍNH (ÁNH SÁNG & HIỆU ỨNG) =====
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
        glClearColor(skyColor.r, skyColor.g, skyColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.setBool("useLighting", true); // Default: Lighting ON
        
        // Bind shadow map to texture unit 1
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        shader.setInt("shadowMap", 1);
        shader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        
        // Ma trận Chiếu và Quan sát (Camera)
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), 
                                                (float)SCR_WIDTH / (float)SCR_HEIGHT, 
                                                0.1f, 1000.0f);
        glm::mat4 view = camera.GetViewMatrix();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        
        // Gửi thông tin ánh sáng xuống Shader
        shader.setVec3("u_lightPos", lightPos);
        shader.setVec3("u_viewPos", camera.Position);
        shader.setVec3("u_lightColor", lightColor);
        shader.setFloat("u_ambientStrength", currentAmbient); 
        
        // ===== ĐÈN ĐIỂM TỪ ĐÈN LỒNG (CHỈ BẬT BAN ĐÊM) =====
        bool isNight = (currentAmbient < 0.3f);  // Night when ambient is low
        if (isNight) {
            // Setup 24 lantern point lights
            std::vector<glm::vec3> lanternPositions = {
                glm::vec3(-68.0f, 0.0f, -61.0f), glm::vec3(-56.0f, 0.0f, -61.0f),
                glm::vec3(56.0f, 0.0f, -61.0f), glm::vec3(68.0f, 0.0f, -61.0f),
                glm::vec3(-90.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), glm::vec3(-75.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f),
                glm::vec3(-50.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), glm::vec3(-35.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f),
                glm::vec3(35.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), glm::vec3(50.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f),
                glm::vec3(75.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f), glm::vec3(90.0f, HoangThanh::LOW_WALL_HEIGHT, 0.0f),
                glm::vec3(-21.0f, HoangThanh::FLOOR1_HEIGHT, 0.0f), glm::vec3(-13.5f, HoangThanh::FLOOR1_HEIGHT, 0.0f),
                glm::vec3(13.5f, HoangThanh::FLOOR1_HEIGHT, 0.0f), glm::vec3(21.0f, HoangThanh::FLOOR1_HEIGHT, 0.0f),
                glm::vec3(-7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -0.0f),
                glm::vec3(7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -0.0f),
                glm::vec3(-7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -15.0f),
                glm::vec3(7.67f, HoangThanh::FLOOR1_HEIGHT + HoangThanh::FLOOR2_HEIGHT, -15.0f),
                glm::vec3(-30.0f, HoangThanh::FLOOR1_HEIGHT, -15.0f), glm::vec3(-30.0f, HoangThanh::FLOOR1_HEIGHT, -37.0f),
                glm::vec3(30.0f, HoangThanh::FLOOR1_HEIGHT, -15.0f), glm::vec3(30.0f, HoangThanh::FLOOR1_HEIGHT, -37.0f)
            };
            
            std::vector<glm::vec3> lanternColors = {
                redLantern, redLantern, redLantern, redLantern,
                redLantern, redLantern, redLantern, redLantern, redLantern, redLantern, redLantern, redLantern,
                greenLantern, greenLantern, greenLantern, greenLantern,
                pinkLantern, pinkLantern, pinkLantern, pinkLantern,
                redLantern, redLantern, redLantern, redLantern
            };
            
            shader.setInt("numPointLights", 24);
            shader.setFloat("pointLightIntensity", 1.0f);  // Increased intensity for visibility
            
            for (int i = 0; i < 24; i++) {
                std::string posName = "pointLightPositions[" + std::to_string(i) + "]";
                std::string colorName = "pointLightColors[" + std::to_string(i) + "]";
                shader.setVec3(posName, lanternPositions[i]);
                shader.setVec3(colorName, lanternColors[i]);
            }
        } else {
            shader.setInt("numPointLights", 0);  // No point lights during day
        }
        
        // ===== VẼ MẶT TRỜI / MẶT TRĂNG =====
        // Check if we should draw celestial body (Not raining)
        if (currentWeather == 0) {
            shader.setBool("useTexture", false); 
            shader.setBool("useLighting", false); 
            
            glm::mat4 sunModel = glm::mat4(1.0f);
            sunModel = glm::translate(sunModel, lightPos);
            shader.setMat4("model", sunModel);

            if (!isNight) {
                // SUN
                shader.setVec3("objectColor", glm::vec3(3.0f, 3.0f, 0.5f)); 
                static Mesh* sunMesh = Primitives::createSphere(8.0f, 32, 32); 
                sunMesh->draw();
            } else {
                // MOON
                shader.setVec3("objectColor", glm::vec3(2.0f, 2.0f, 2.0f)); 
                static Mesh* moonMesh = Primitives::createSphere(8.0f, 32, 32); 
                moonMesh->draw();
            }
        }
        
        // Reset state
        shader.setBool("useLighting", true); // RE-ENABLE lighting
        shader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));


        // Gọi hàm render thống nhất cho toàn bộ cảnh (với đầy đủ vật liệu/ánh sáng)
        renderAllGeometry(shader, sceneObjects, sceneTextures, true);

        // Render Rain particles on top
        renderRain(shader);
        
        // ===== DEBUG: COLLISION VISUALIZATION (WHITE BOXES) =====
        // Uncomment below to visualize collision areas
        /*
        shader.setBool("useTexture", false);
        shader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f)); // White color
        
        // Create simple meshes for collision visualization (reuse if already created)
        static Mesh* collisionBox = Primitives::createBox(1.0f, 0.5f, 1.0f);
        static Mesh* collisionCylinder = Primitives::createCylinder(1.0f, 0.5f, 16);
        
        // Render rectangular obstacles
        for (const auto& rect : rectangularObstacles) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(rect.x, 0.25f, rect.y));
            model = glm::scale(model, glm::vec3(rect.z * 2.0f, 0.5f, rect.w * 2.0f));
            shader.setMat4("model", model);
            collisionBox->draw();
        }
        
        // Render circular obstacles (trees)
        for (const auto& obs : circularObstacles) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(obs.x, 0.25f, obs.y));
            model = glm::scale(model, glm::vec3(obs.z, 0.5f, obs.z));
            shader.setMat4("model", model);
            collisionCylinder->draw();
        }
        */

        // Swap buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Dọn dẹp bộ nhớ khi thoát
    delete hoangThanh;
    delete cotCo;
    delete cotCo2;
    delete ground;
    delete grassPatch;
    delete palace2LeftWall;
    delete palace2RightWall;
    delete palace2Lintel;
    delete palace2BackWall;
    delete palace2Roof;
    delete palaceLeftWall;
    delete palaceRightWall;
    delete palaceLintel;
    delete palaceBackWall;
    delete palaceRoof;
    
    for(Tree* tree : trees) delete tree;
    for(Person* person : people) delete person;
    delete player;
    delete stoneTexture;
    delete concreteTexture;
    delete grassTexture;
    delete roofTexture;
    delete yellowTexture;
    delete flagTexture;
    delete daivietFlagTexture;
    delete woodTexture;
    delete barkTexture;
    delete leafTexture;
    delete flowerTexture;

    glfwTerminate();
    return 0;
}

// Function to get ground height at position (x, z) - REVERTED

// processInput, mouse_callback, scroll_callback removed - moved to core/InputController

// Hàm khởi tạo hệ thống hạt mưa
void initRain() {
    rainSystem.clear();
    for (int i = 0; i < MAX_RAIN_PARTICLES; i++) {
        float x = (rand() % 2000 - 1000) / 10.0f; 
        float z = (rand() % 1500 - 750) / 10.0f; 
        float y = (rand() % 500) / 10.0f + 20.0f; 
        float speed = (rand() % 100) / 10.0f + 10.0f; 
        rainSystem.push_back({glm::vec3(x, y, z), speed});
    }

    if (rainVAO == 0) {
        glGenVertexArrays(1, &rainVAO);
        glGenBuffers(1, &rainVBO);
    }
}

// Hàm vẽ các hạt mưa bằng GL_LINES
void renderRain(Shader& shader) {
    if (currentWeather != 1) return; 

    shader.use();
    shader.setBool("useTexture", false);
    shader.setBool("useLighting", false);
    shader.setVec3("objectColor", glm::vec3(0.7f, 0.7f, 0.8f)); 
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);

    glLineWidth(3.0f); // Make rain thicker
    std::vector<float> vertices;
    for (const auto& drop : rainSystem) {
        float dropLen = 1.5f; // Longer drops (was 0.5f)
        vertices.push_back(drop.position.x);
        vertices.push_back(drop.position.y);
        vertices.push_back(drop.position.z);
        
        vertices.push_back(drop.position.x);
        vertices.push_back(drop.position.y - dropLen);
        vertices.push_back(drop.position.z);
    }

    glBindVertexArray(rainVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rainVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glDrawArrays(GL_LINES, 0, vertices.size() / 3);
    glBindVertexArray(0);
}

// Hàm cập nhật chu kỳ ngày/đêm và chuyển đổi màu sắc môi trường
void updateEnvironment(float dt) {
    dayTime += dt;
    if (dayTime >= DAY_DURATION) {
        dayTime = 0.0f;
        // Randomize weather for new day
        currentWeather = (rand() % 100 < 70) ? 1 : 0; 
        if (currentWeather == 1) initRain();
    }

    // Determine Day/Night
    isNight = (dayTime > DAY_PHASE);
    
    // Transitions
    float sunriseEnd = 5.0f;
    float sunsetStart = 30.0f, sunsetEnd = 35.0f;
    float lerpFactor = 0.0f;
    
    if (dayTime < sunriseEnd) {
        // Sunrise: Night -> Day
        lerpFactor = dayTime / sunriseEnd; 
        glm::vec3 nightColor = (currentWeather == 1) ? glm::vec3(0.1f) : glm::vec3(0.05f, 0.05f, 0.1f);
        glm::vec3 dayColorStr = (currentWeather == 1) ? glm::vec3(0.6f) : glm::vec3(0.53f, 0.81f, 0.92f);
        
        skyColor = glm::mix(nightColor, dayColorStr, lerpFactor);
        
        glm::vec3 lightNight = glm::vec3(0.2f, 0.2f, 0.25f);
        glm::vec3 lightDay = (currentWeather == 1) ? glm::vec3(0.6f) : glm::vec3(1.0f);
        lightColor = glm::mix(lightNight, lightDay, lerpFactor);
        
        currentAmbient = glm::mix(0.2f, 0.5f, lerpFactor); // Night 0.2 -> Day 0.5

    } else if (dayTime < sunsetStart) {
        // Full Day
        if (currentWeather == 0) {
            skyColor = glm::vec3(0.53f, 0.81f, 0.92f);
            lightColor = glm::vec3(1.0f);
            currentAmbient = 0.5f;
        } else {
            skyColor = glm::vec3(0.6f, 0.6f, 0.65f); // Gray
            lightColor = glm::vec3(0.7f);
            currentAmbient = 0.4f; 
        }
    } else if (dayTime < sunsetEnd) {
        // Sunset: Day -> Night
        lerpFactor = (dayTime - sunsetStart) / (sunsetEnd - sunsetStart); 
        
        glm::vec3 dayColorStr = (currentWeather == 1) ? glm::vec3(0.6f) : glm::vec3(0.53f, 0.81f, 0.92f);
        glm::vec3 nightColor = (currentWeather == 1) ? glm::vec3(0.1f) : glm::vec3(0.005f, 0.005f, 0.02f);
        
        skyColor = glm::mix(dayColorStr, nightColor, lerpFactor);
        
        glm::vec3 lightDay = (currentWeather == 1) ? glm::vec3(0.6f) : glm::vec3(1.0f);
        glm::vec3 lightNight = glm::vec3(0.2f, 0.2f, 0.25f); 
        lightColor = glm::mix(lightDay, lightNight, lerpFactor);
        
        currentAmbient = glm::mix(0.5f, 0.2f, lerpFactor); // Day 0.5 -> Night 0.2

    } else {
        // Full Night
         if (currentWeather == 0) {
            skyColor = glm::vec3(0.005f, 0.005f, 0.01f); // Pitch black sky
            lightColor = glm::vec3(0.2f, 0.2f, 0.25f); // Moonlight 0.2
            currentAmbient = 0.2f; 
        } else {
            skyColor = glm::vec3(0.05f, 0.05f, 0.08f); 
            lightColor = glm::vec3(0.05f); 
            currentAmbient = 0.02f;
        }
    }
    
    // --- Update Rain ---
    if (currentWeather == 1) {
        for (auto& drop : rainSystem) {
            drop.position.y -= drop.speed * dt;
             if (drop.position.y < 0.0f) {
                 drop.position.y = 50.0f + (rand() % 200) / 10.0f;
                 drop.position.x = (rand() % 2000 - 1000) / 10.0f; 
                 drop.position.z = (rand() % 1500 - 750) / 10.0f;
             }
        }
    }
}
