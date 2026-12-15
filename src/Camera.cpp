#include "Common.h"

Camera::Camera(
    float screenWidth,
    float screenHeight,
    float mapWidth,
    float mapHeight
)
{
    x = 0.0f;
    y = 0.0f;

    this->screenWidth = screenWidth;
    this->screenHeight = screenHeight;

    this->mapWidth = mapWidth;
    this->mapHeight = mapHeight;

    // 画面中央付近をデッドゾーンにする
    deadZoneLeft = screenWidth * 0.35f;
    deadZoneRight = screenWidth * 0.65f;
    deadZoneTop = screenHeight * 0.35f;
    deadZoneBottom = screenHeight * 0.65f;
}

void Camera::Update(float targetX, float targetY)
{
    // プレイヤーの画面上の位置
    float screenX = targetX - x;
    float screenY = targetY - y;

    // 横方向
    if (screenX < deadZoneLeft)
    {
        x = targetX - deadZoneLeft;
    }
    else if (screenX > deadZoneRight)
    {
        x = targetX - deadZoneRight;
    }

    // 縦方向
    if (screenY < deadZoneTop)
    {
        y = targetY - deadZoneTop;
    }
    else if (screenY > deadZoneBottom)
    {
        y = targetY - deadZoneBottom;
    }

    ClampPosition();
}

void Camera::ClampPosition()
{
    float maxX = mapWidth - screenWidth;
    float maxY = mapHeight - screenHeight;

    if (maxX < 0.0f) maxX = 0.0f;
    if (maxY < 0.0f) maxY = 0.0f;

    if (x < 0.0f) x = 0.0f;
    if (y < 0.0f) y = 0.0f;

    if (x > maxX) x = maxX;
    if (y > maxY) y = maxY;
}

float Camera::GetX() const
{
    return x;
}

float Camera::GetY() const
{
    return y;
}

float Camera::WorldToScreenX(float worldX) const
{
    return worldX - x;
}

float Camera::WorldToScreenY(float worldY) const
{
    return worldY - y;
}