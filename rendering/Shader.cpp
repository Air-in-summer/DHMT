/*
 * SHADER.CPP - Implementation của Shader class
 */

#include "Shader.h"

// ========== CONSTRUCTOR ==========
Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    // ===== BƯỚC 1: ĐỌC SHADER TỪ FILE =====
    
    std::string vertexCode;      // Lưu code vertex shader
    std::string fragmentCode;    // Lưu code fragment shader
    std::ifstream vShaderFile;   // File stream cho vertex shader
    std::ifstream fShaderFile;   // File stream cho fragment shader
    
    // Cho phép ifstream throw exception khi có lỗi đọc file
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    
    try 
    {
        // Mở files
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;
        
        // Đọc toàn bộ nội dung file vào stream
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        
        // Đóng file (không cần nữa)
        vShaderFile.close();
        fShaderFile.close();
        
        // Convert stream sang string
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
    }
    
    // Convert string sang C-string (const char*) để truyền cho OpenGL
    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();
    
    // ===== BƯỚC 2: COMPILE SHADERS =====
    
    unsigned int vertex, fragment;  // IDs của vertex và fragment shader
    
    // --- Compile Vertex Shader ---
    vertex = glCreateShader(GL_VERTEX_SHADER);        // Tạo shader object
    glShaderSource(vertex, 1, &vShaderCode, NULL);    // Gán source code
    glCompileShader(vertex);                          // Compile
    checkCompileErrors(vertex, "VERTEX");             // Kiểm tra lỗi
    
    // --- Compile Fragment Shader ---
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");
    
    // ===== BƯỚC 3: LINK SHADERS THÀNH PROGRAM =====
    
    ID = glCreateProgram();           // Tạo shader program
    glAttachShader(ID, vertex);       // Gắn vertex shader
    glAttachShader(ID, fragment);     // Gắn fragment shader
    glLinkProgram(ID);                // Link lại thành 1 program hoàn chỉnh
    checkCompileErrors(ID, "PROGRAM");
    
    // ===== BƯỚC 4: DỌN DẸP =====
    // Xóa shader objects (đã link vào program rồi, không cần nữa)
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

// ========== KÍCH HOẠT SHADER ==========
void Shader::use()
{
    glUseProgram(ID);  // Báo OpenGL sử dụng shader program này
}

// ========== CÁC HÀM SET UNIFORM ==========

void Shader::setBool(const std::string &name, bool value) const
{
    // Tìm location của uniform variable, set giá trị (bool -> int)
    glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}

void Shader::setInt(const std::string &name, int value) const
{
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) const
{
    glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setVec3(const std::string &name, const glm::vec3 &value) const
{
    // glUniform3fv: 3 floats, vector
    // &value[0]: con trỏ đến phần tử đầu tiên
    glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
}

void Shader::setVec3(const std::string &name, float x, float y, float z) const
{
    // Overload: truyền trực tiếp 3 giá trị
    glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z);
}

void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const
{
    // glUniformMatrix4fv: ma trận 4x4
    // 1: số lượng ma trận
    // GL_FALSE: không transpose
    // &mat[0][0]: con trỏ đến phần tử đầu tiên
    glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

// ========== KIỂM TRA LỖI ==========
void Shader::checkCompileErrors(unsigned int shader, std::string type)
{
    int success;
    char infoLog[1024];  // Buffer lưu thông báo lỗi
    
    if (type != "PROGRAM")  // Kiểm tra compile shader
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" 
                      << infoLog << "\n -- --------------------------------------------------- -- " 
                      << std::endl;
        }
    }
    else  // Kiểm tra link program
    {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" 
                      << infoLog << "\n -- --------------------------------------------------- -- " 
                      << std::endl;
        }
    }
}
