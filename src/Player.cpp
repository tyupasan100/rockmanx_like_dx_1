#include "Common.h"

Player::Player(World& world)
{
    entity = world.CreateEntity();

    world.AddComponent(
        entity,
        Transform{
            100.0f,
            50.0f,
            100.0f,
            50.0f,
            false
        }
    );

    world.AddComponent(
        entity,
        Velocity{}
    );

    world.AddComponent(
        entity,
        PlayerMovement{
            PlayerState::Idle,
            Facing::Right,
            0,
            0,
            true,
            false,
            false,
            0,
            0,
            0,
            0
        }
    );
}

Entity Player::GetEntity() const
{
    return entity;
}

void Player::DrawPlayer(World& world) const
{
    Transform& transform = world.GetComponent<Transform>(entity);
    Velocity& velocity = world.GetComponent<Velocity>(entity);
    PlayerMovement& playerMovement = world.GetComponent<PlayerMovement>(entity);

    if (playerMovement.state == PlayerState::Idle)DrawString(20, 40, "idle", GetColor(255, 255, 255));
    if (playerMovement.state == PlayerState::Run)DrawString(20, 40, "run", GetColor(255, 255, 255));
    if (playerMovement.state == PlayerState::Fall)DrawString(20, 40, "fall", GetColor(255, 255, 255));
    if (playerMovement.state == PlayerState::Jump)DrawString(20, 40, "jump", GetColor(255, 255, 255));
    if (playerMovement.state == PlayerState::Dash)DrawString(20, 40, "dash", GetColor(255, 255, 255));
    if (playerMovement.state == PlayerState::Wall)DrawString(20, 40, "wall", GetColor(255, 255, 255));
    if(playerMovement.canDash)DrawString(20, 60, "true", GetColor(255, 255, 255));
    else DrawString(20, 60, "false", GetColor(255, 255, 255));
    if (transform.isGround)DrawString(20, 100, "true", GetColor(255, 255, 255));
    else DrawString(20, 100, "false", GetColor(255, 255, 255));
    if (playerMovement.canJump)DrawString(20, 120, "true", GetColor(255, 255, 255));
    else DrawString(20, 120, "false", GetColor(255, 255, 255));
    DrawFormatString(20, 80, GetColor(255, 255, 255) , "%d", playerMovement.dashTimer);
    DrawFormatString(60, 80, GetColor(255, 255, 255), "%d", static_cast<int>(transform.x));
    DrawFormatString(100, 80, GetColor(255, 255, 255), "%d", static_cast<int>(transform.y));
    DrawFormatString(140, 80, GetColor(255, 255, 255), "%d", playerMovement.coyoteTimer);
    DrawFormatString(180, 80, GetColor(255, 255, 255), "%d", playerMovement.jumpBufferTimer);
    DrawFormatString(220, 80, GetColor(255, 255, 255), "%d", static_cast<int>(velocity.vx));
    DrawFormatString(260, 80, GetColor(255, 255, 255), "%d", static_cast<int>(velocity.vy));

    DrawBox(
        static_cast<int>(transform.x),
        static_cast<int>(transform.y),
        static_cast<int>(transform.x + 16),
        static_cast<int>(transform.y + 16),
        GetColor(255, 255, 255), TRUE
    );

    if (playerMovement.facing == Facing::Right)//ƒLƒƒƒ‰‚ÌŒü‚«
    {
        DrawCircle(static_cast<int>(transform.x + 16), static_cast<int>(transform.y), 1, GetColor(255, 0, 0), true, true);
    }
    if (playerMovement.facing == Facing::Left)
    {
        DrawCircle(static_cast<int>(transform.x), static_cast<int>(transform.y), 1, GetColor(255, 0, 0), true, true);
    }
    
    DrawCircle(static_cast<int>(transform.x + RESPITE), static_cast<int>(transform.y + PLAYER_HEIGHT), 1, GetColor(0, 255, 0), true, true);
    DrawCircle(static_cast<int>(transform.x + PLAYER_WIDTH - RESPITE), static_cast<int>(transform.y + PLAYER_HEIGHT), 1, GetColor(0, 255, 0), true, true);
    DrawCircle(static_cast<int>(transform.x + PLAYER_WIDTH / 2), static_cast<int>(transform.y + PLAYER_HEIGHT), 1, GetColor(0, 255, 255), true, true);
    
    DrawCircle(static_cast<int>(transform.x), static_cast<int>(transform.y + 2), 1, GetColor(255, 255, 0), true, true);
    DrawCircle(static_cast<int>(transform.x), static_cast<int>(transform.y + PLAYER_HEIGHT - 4), 1, GetColor(255, 255, 0), true, true);
    
    DrawCircle(static_cast<int>(transform.x + PLAYER_WIDTH), static_cast<int>(transform.y + 2), 1, GetColor(255, 255, 0), true, true);
    DrawCircle(static_cast<int>(transform.x + PLAYER_WIDTH), static_cast<int>(transform.y + PLAYER_HEIGHT - 4), 1, GetColor(255, 255, 0), true, true);

    DrawCircle(static_cast<int>(transform.x + RESPITE), static_cast<int>(transform.y), 1, GetColor(255, 0, 255), true, true);
    DrawCircle(static_cast<int>(transform.x + PLAYER_WIDTH - RESPITE), static_cast<int>(transform.y), 1, GetColor(255, 0, 255), true, true);
}