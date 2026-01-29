#ifndef INPUT_CONTROLLER_H
#define INPUT_CONTROLLER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "../objects/Person.h"
#include "Camera.h"

// Forward declaration if needed, but we include Camera.h and Person.h

class InputController {
public:
    // Tham chiếu đến các biến trạng thái game (để điều khiển)
    Camera& camera;
    Person*& player;        // Tham chiếu đến con trỏ Player (để cập nhật vị trí)
    bool& controlPlayer;    // Tham chiếu biến bool (xác định mode điều khiển)
    float& jumpVelocity;    // Tham chiếu biến vận tốc nhảy
    
    
    // Constants (could be passed in config)
    const float JUMP_FORCE = 8.0f;
    
    // Mouse state
    float lastX;
    float lastY;
    bool firstMouse;
    
    // Instance Singleton để các hàm static callback có thể truy cập
    static InputController* instance;

    InputController(Camera& cam, Person*& pl, bool& ctrlPl, float& jumpVel, int scrWidth, int scrHeight);
    
    // Vòng lặp xử lý đầu vào chính (gọi mỗi frame)
    void processInput(GLFWwindow* window, float deltaTime);
    
    // Callbacks
    // Các hàm xử lý sự kiện chuột (Callback thành viên)
    void mouseCallback(GLFWwindow* window, double xpos, double ypos);
    void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    
    // Wrapper Static để đăng ký với GLFW (chuyển tiếp đến instance)
    static void MouseCallbackWrapper(GLFWwindow* window, double xpos, double ypos);
    static void ScrollCallbackWrapper(GLFWwindow* window, double xoffset, double yoffset);
};

#endif
