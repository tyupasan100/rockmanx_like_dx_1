#pragma once
#include "ECS.h"

class Map;

class Player
{
public:
    Player(World& world);
    Entity GetEntity() const;

private:

    Entity entity; //à íuÅAë¨ìx.
};