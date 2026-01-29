/*
 * SHADER.H - Class quản lý shader programs
 * 
 * Chức năng:
 * - Đọc vertex shader và fragment shader từ file
 * - Compile và link thành shader program
 * - Cung cấp các hàm tiện ích để set uniform variables
 * 
 * Cách sử dụng:
 *   Shader myShader("vertex.glsl", "fragment.glsl");
 *   myShader.use();
 *   myShader.setMat4("model", modelMatrix);
 */

#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>      // OpenGL function loader
#include <glm/glm.hpp>      // Toán học (vector, matrix)
#include <string>
#include <fstream>          // Đọc file
#include <sstream>          // String stream
#include <iostream>         // In ra console

class Shader
{
public:
    // ========== THUỘC TÍNH ==========
    unsigned int ID;  // ID của shader program (do OpenGL cấp)

    // ========== CONSTRUCTOR ==========
    // Đọc shader từ file, compile và link
    // vertexPath: đường dẫn đến vertex shader (.glsl)
    // fragmentPath: đường dẫn đến fragment shader (.glsl)
    Shader(const char* vertexPath, const char* fragmentPath);
    
    // ========== PHƯƠNG THỨC CÔNG KHAI ==========
    
    // Kích hoạt shader program này (gọi glUseProgram)
    void use();
    
    // --- Các hàm set uniform variables ---
    // Uniform = biến toàn cục trong shader, giống nhau cho tất cả vertices/fragments
    
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    
    // Set vec3 (vector 3 chiều: x, y, z)
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setVec3(const std::string &name, float x, float y, float z) const;
    
    // Set mat4 (ma trận 4x4, dùng cho transformations)
    void setMat4(const std::string &name, const glm::mat4 &mat) const;

private:
    // ========== PHƯƠNG THỨC RIÊNG TƯ ==========
    
    // Kiểm tra lỗi compile/linking và in ra console
    // shader: ID của shader hoặc program
    // type: "VERTEX", "FRAGMENT", hoặc "PROGRAM"
    void checkCompileErrors(unsigned int shader, std::string type);
};

#endif
