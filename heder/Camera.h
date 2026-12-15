#pragma once

class Camera
{
public:
    Camera(
        float screenWidth,
        float screenHeight,
        float mapWidth,
        float mapHeight
    );

    void Update(float targetX, float targetY);

    float GetX() const;
    float GetY() const;

    float WorldToScreenX(float worldX) const;
    float WorldToScreenY(float worldY) const;

private:
    float x;
    float y;

    float screenWidth;
    float screenHeight;

    float mapWidth;
    float mapHeight;

    // ƒvƒŒƒCƒ„[‚ª‰æ–Ê“à‚ÅˆÚ“®‚Å‚«‚é”ÍˆÍ
    float deadZoneLeft;
    float deadZoneRight;
    float deadZoneTop;
    float deadZoneBottom;

    void ClampPosition();
};