#include "Lantern.h"
#include <glm/gtc/matrix_transform.hpp>

Lantern::Lantern(glm::vec3 pos, glm::vec3 col) 
    : position(pos), color(col) {}

void Lantern::render(Shader& shader, Mesh* pole, Mesh* body, Mesh* cap) {
    glm::mat4 model;
    
    // Cột (brown/wood color)
    shader.setBool("useTexture", false);
    shader.setVec3("objectColor", glm::vec3(0.4f, 0.25f, 0.1f));
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position.x, position.y + 2.0f, position.z));
    shader.setMat4("model", model);
    pole->draw();
    
    // Lantern body (red/yellow with extra glow)
    shader.setVec3("objectColor", color);
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position.x, position.y + 4.5f, position.z));
    shader.setMat4("model", model);
    body->draw();
    
    // Top cap
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position.x, position.y + 5.2f, position.z));
    model = glm::scale(model, glm::vec3(1.0f, 0.5f, 1.0f));
    shader.setMat4("model", model);
    cap->draw();
    
    // Bottom cap
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position.x, position.y + 3.8f, position.z));
    model = glm::scale(model, glm::vec3(1.0f, 0.5f, 1.0f));
    shader.setMat4("model", model);
    cap->draw();
}
