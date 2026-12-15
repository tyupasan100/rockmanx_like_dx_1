#pragma once 

struct Transform
{
	float x = 0.0f;
	float y = 0.0f;

	float prevX = 0.0f;
	float prevY = 0.0f;
};

struct GroundState
{
	bool isGround;
};

struct Velocity
{
	float vx = 0.0f;
	float vy = 0.0f;
};

struct Collider
{
	int width;
	int height;
};

struct PlayerMovement
{
	PlayerState state;  //player状態.
	Facing facing;

	//速度系.
	float sx;
	int move;

	//フラグ.
	bool canDash;
	bool canJump;
	bool canWallJump;

	//タイマー.
	int dashTimer;
	int wallJumpLockTimer;
	int coyoteTimer;
	int jumpBufferTimer;
};

struct PlayerInput
{
	int move = 0;

	bool jumpPressed = false;
	bool jumpHeld = false;

	bool dashPressed = false;
	bool dashHeld = false;
	bool attackPressed = false;
};

struct Bullet
{  
	int damage;
	float lifetime;
};

struct Faction
{
	Factions faction;
};

struct Enemy
{
	int hp;
	int maxHp;
	int hitDamage;

	EnemyState state;

	int direction = -1;
	float moveSpeed = 1.0f;
};