#pragma once

#include "Common.h"
#include "Components.h"

class MovementSystem
{
public:

	void Update(World& world);
};

class CollisionSystem
{
public:
	void Update(Map& map, World& world);
	
private:
	void ResolveGroundCollision(Map& map, World& world, int entity);
	void ResolveWallCollision(Map& map, World& world, int entity);
	void ResolveCeilingCollision(Map& map, World& world, int entity);
	void ResolveGroundSnap(Map& map, World& world, int entity);
};

class PlayerMovementSystem
{
public:

	void Update(Map& map, World& world);

private:
	bool IsTouchingWall(Map& map, int dir,int entity, World& world);
};

class isGroundSystem
{
public:
	void isGround(Map& map, World& world);
};

class PlayerTimerSystem
{
public:
	void Update(World& world);
};

class RenderSystem
{
public:
	void Update(World& world, Camera& camera);
};

class PlayerInputSystem
{
public:
	void Update(World& world);
};

class PlayerAttackSystem
{
public:
	void Update(World& world);
};

class BulletSystem
{
public:
	void Update(Map& map, World& world);
};

class EnemySystem
{
public:
	
	void Update(Map& map, World& world);
	Entity SpawnEnemy(World& world, float x, float y);
};

class EnemyAiSystem
{
public:
	
	void Update(Map& map, World& world);
};