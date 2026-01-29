// Camera.h
#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

// Định nghĩa các hướng di chuyển của Camera để trừu tượng hóa việc xử lý bàn phím
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

// Các giá trị mặc định cho Camera
const float YAW = -90.0f;       // Góc quay ngang mặc định (nhìn về phía -Z)
const float PITCH = 0.0f;       // Góc quay dọc mặc định (nhìn thẳng)
const float SPEED = 30.0f;      // Tốc độ di chuyển
const float SENSITIVITY = 0.1f; // Độ nhạy chuột
const float ZOOM = 45.0f;       // Góc nhìn (FOV)

class Camera
{
public:
    // Thuộc tính của Camera
    glm::vec3 Position;      // Vị trí camera trong không gian
    glm::vec3 Front;         // Vector hướng nhìn (Forward)
    glm::vec3 Up;            // Vector hướng lên (Up)
    glm::vec3 Right;         // Vector hướng phải (Right) - tính từ Cross(Front, WorldUp)
    glm::vec3 WorldUp;       // Vector hướng lên của thế giới thực (thường là 0,1,0)
    
    // Góc Euler
    float Yaw;
    float Pitch;
    
    // Tùy chỉnh Camera
    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;

    // Constructor khởi tạo Camera với các vector và giá trị vector
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
    {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }

    // Trả về ma trận quan sát (View Matrix) tính từ các vector Euler và LookAt Matrix
    glm::mat4 GetViewMatrix()
    {
        return glm::lookAt(Position, Position + Front, Up);
    }

    // Xử lý đầu vào bàn phím (WSAD)
    void ProcessKeyboard(Camera_Movement direction, float deltaTime)
    {
        float velocity = MovementSpeed * deltaTime;
        if (direction == FORWARD)
            Position += Front * velocity;
        if (direction == BACKWARD)
            Position -= Front * velocity;
        if (direction == LEFT)
            Position -= Right * velocity;
        if (direction == RIGHT)
            Position += Right * velocity;
    }

    // Xử lý đầu vào di chuyển chuột (Thay đổi góc nhìn)
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
    {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;

        Yaw += xoffset;
        Pitch += yoffset;

        // Giới hạn góc quay dọc để tránh bị lật ngược (Gimbal Lock)
        if (constrainPitch)
        {
            if (Pitch > 89.0f)
                Pitch = 89.0f;
            if (Pitch < -89.0f)
                Pitch = -89.0f;
        }
        updateCameraVectors();
    }

    // Xử lý sự kiện lăn chuột (Zoom)
    void ProcessMouseScroll(float yoffset)
    {
        Zoom -= (float)yoffset;
        if (Zoom < 1.0f)
            Zoom = 1.0f;
        if (Zoom > 45.0f)
            Zoom = 45.0f;
    }

private:
    // Tính toán lại vector Front, Right, Up từ góc Yaw và Pitch mới
    void updateCameraVectors()
    {
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
        Right = glm::normalize(glm::cross(Front, WorldUp)); // Normalize
        Up = glm::normalize(glm::cross(Right, Front));
    }
};