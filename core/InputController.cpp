#include "InputController.h"
#include <iostream>

InputController* InputController::instance = nullptr;

// Constructor khởi tạo tham chiếu và giá trị mặc định cho chuột
InputController::InputController(Camera& cam, Person*& pl, bool& ctrlPl, float& jumpVel, int scrWidth, int scrHeight)
    : camera(cam), player(pl), controlPlayer(ctrlPl), jumpVelocity(jumpVel)
{
    lastX = scrWidth / 2.0f;
    lastY = scrHeight / 2.0f;
    firstMouse = true;
    instance = this;
}

void InputController::processInput(GLFWwindow* window, float deltaTime)
{
    // Xử lý phím ESC để thoát game
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Chuyển đổi trạng thái hiển thị chuột với phím N
    static bool keyNPressed = false;
    static bool cursorVisible = false;
    
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS && !keyNPressed) {
        cursorVisible = !cursorVisible;
        keyNPressed = true;
        
        if (cursorVisible) {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            firstMouse = true; // Reset trạng thái chuột để tránh bị giật camera khi quay lại
        } else {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_RELEASE) {
        keyNPressed = false;
    }

    // Chuyển đổi mode điều khiển (Camera tự do / Nhân vật) vơi phím 1
    static bool key1Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !key1Pressed) {
        controlPlayer = !controlPlayer;
        key1Pressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) {
        key1Pressed = false;
    }

    if (controlPlayer && player != nullptr) {
        // Mode điều khiển Nhân vật (FPV)
        float playerSpeed = 5.0f;
        glm::vec3 movement(0.0f);
        
        // Lấy hướng nhìn hiện tại (chỉ lấy trên mặt phẳng XZ để không bay lên trời)
        glm::vec3 front = glm::normalize(glm::vec3(camera.Front.x, 0.0f, camera.Front.z));
        glm::vec3 right = glm::normalize(glm::vec3(camera.Right.x, 0.0f, camera.Right.z));
        
        // Tính toán hướng di chuyển dựa trên Camera
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
            movement += front * playerSpeed;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
            movement -= front * playerSpeed;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
            movement -= right * playerSpeed;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
            movement += right * playerSpeed;
        
        // Áp dụng di chuyển cho nhân vật
        if (glm::length(movement) > 0.0f) {
            player->velocity = movement; // velocity includes speed
            player->animationTime += deltaTime * 5.0f;
        } else {
            player->velocity = glm::vec3(0.0f);
        }
        
        // Nhảy với phím Space (chỉ khi đang ở mặt đất)
        static bool spacePressed = false;
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !spacePressed && player->position.y <= 0.01f) {
            jumpVelocity = JUMP_FORCE;
            spacePressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE) {
            spacePressed = false;
        }
    } else {
        // Mode Camera tự do (Ghost Mode)
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera.ProcessKeyboard(FORWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera.ProcessKeyboard(BACKWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera.ProcessKeyboard(LEFT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera.ProcessKeyboard(RIGHT, deltaTime);
    }
}

void InputController::mouseCallback(GLFWwindow* window, double xposIn, double yposIn)
{
    // Không xoay camera nếu chuột đang hiển thị (đang tương tác UI hoặc nghỉ)
    if (glfwGetInputMode(window, GLFW_CURSOR) == GLFW_CURSOR_NORMAL) {
        return;
    }

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void InputController::scrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

// Các hàm Static Wrapper để chuyển tiếp sự kiện từ GLFW sang instance
void InputController::MouseCallbackWrapper(GLFWwindow* window, double xpos, double ypos) {
    if (instance) instance->mouseCallback(window, xpos, ypos);
}

void InputController::ScrollCallbackWrapper(GLFWwindow* window, double xoffset, double yoffset) {
    if (instance) instance->scrollCallback(window, xoffset, yoffset);
}
