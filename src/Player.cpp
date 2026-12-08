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

