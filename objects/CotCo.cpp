#include "CotCo.h"
#include "../models/Primitives.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

/**
 * Cột cờ - V2.0-Beta hỗ trợ animation
 */

CotCo::CotCo(glm::vec3 pos) 
    : position(pos), waveTime(0.0f), flagHeight(1.0f), 
      isRaising(false), isLowering(false), animationSpeed(0.1f)
{
    // Bệ đỡ
    base = Primitives::createBox(2.0f, 0.5f, 2.0f);

    // Cột cao (trụ tròn màu trắng)
    // Cao 12.5f, Bán kính 0.2f
    float poleHeight = 12.5f;
    float poleRadius = 0.2f;
    pole = Primitives::createCylinder(poleRadius, poleHeight, 16);

    // Lá cờ (Mặt phẳng hình chữ nhật)
    // Tỷ lệ 3:2 (Rộng 3.0, Cao 2.0)
    flag = Primitives::createPlane(3.0f, 2.0f); 
}

CotCo::~CotCo()
{
    delete pole;
    delete flag;
    delete base;
}

void CotCo::update(float deltaTime)
{
    // Hiệu ứng sóng - liên tục
    waveTime += deltaTime * 2.0f; // Tần số sóng
    
    // Hiệu ứng Kéo cờ / Hạ cờ
    if (isRaising && flagHeight < 1.0f)
    {
        flagHeight += animationSpeed * deltaTime;
        if (flagHeight >= 1.0f)
        {
            flagHeight = 1.0f;
            isRaising = false;
        }
    }
    else if (isLowering && flagHeight > 0.0f)
    {
        flagHeight -= animationSpeed * deltaTime;
        if (flagHeight <= 0.0f)
        {
            flagHeight = 0.0f;
            isLowering = false;
        }
    }
}

glm::vec3 CotCo::getFlagPosition()
{
    // Cột được đặt trên bệ (bệ cao 0.5 -> đỉnh bệ 0.25 so với tâm bệ).
    // Cột cao 12.5. Đáy ở 0.25, Đỉnh ở 12.75.
    // Cờ cao 2.0. Tâm đến mép trên = 1.0. Tâm đến mép dưới = 1.0.
    
    // Vị trí Max (Kéo lên): Mép trên cờ chạm đỉnh cột (12.75).
    // Tâm Y = 12.75 - 1.0 = 11.75.
    
    // Vị trí Min (Hạ xuống): Mép dưới cờ chạm đỉnh bệ (0.25).
    // Tâm Y = 0.25 + 1.0 = 1.25.
    
    float minY = 1.25f; 
    float maxY = 11.75f;
    
    float currentY = minY + (maxY - minY) * flagHeight;
    
    return position + glm::vec3(0.0f, currentY, 0.0f);
}

glm::mat4 CotCo::getFlagTransform()
{
    // Transform của bệ tại độ cao hiện tại
    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::translate(transform, getFlagPosition());
    
    // Định vị cờ sao cho mép trái nằm sát cột
    // Cờ rộng 3.0 x cao 2.0. Gốc tọa độ tại tâm.
    // Dịch phải một đoạn width/2 (1.5).
    transform = glm::translate(transform, glm::vec3(1.5f, 0.0f, 0.0f));
    
    // Xoay 90 độ quanh trục X để cờ treo thẳng đứng (plane được tạo trên mặt phẳng XZ)
    transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(1, 0, 0));
    
    // Hiệu ứng sóng - sóng ngang nhẹ (giả lập gió thổi từ bên trái)
    float waveAngle = std::sin(waveTime) * 10.0f; // ±10 độ
    
    // Xoay quanh trục Y (cột thẳng đứng)
    transform = glm::rotate(transform, glm::radians(waveAngle), glm::vec3(0, 1, 0));
    
    return transform;
}

void CotCo::raiseFlag()
{
    if (!isRaising && flagHeight < 1.0f)
    {
        isRaising = true;
        isLowering = false;
    }
}

void CotCo::lowerFlag()
{
    if (!isLowering && flagHeight > 0.0f)
    {
        isLowering = true;
        isRaising = false;
    }
}
