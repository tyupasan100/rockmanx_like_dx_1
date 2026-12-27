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
            50.0f
        }
    );

    world.AddComponent(
        entity,
        CollisionState{
            false,
            false,
            false,
            false
        }
    );

    world.AddComponent(
        entity,
        Velocity{}
    );

    world.AddComponent(
        entity,
        Collider{
            PLAYER_WIDTH,
            PLAYER_HEIGHT
        }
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

    world.AddComponent(
        entity,
        PlayerInput{
            0,
            false,
            false,
            false,
            false,
            false
        }
    );

    world.AddComponent(
        entity,
        CollisionState{
            false,
            false,
            false
        }
    );

}

Entity Player::GetEntity() const
{
    return entity;
}

