#pragma once
#include "ECS.h"

class Map;

class Player
{
public:
    Player(World& world);
    Entity GetEntity() const;

    void DrawPlayer(World& world) const;

private:

    Entity entity; //à íuÅAë¨ìx.
};