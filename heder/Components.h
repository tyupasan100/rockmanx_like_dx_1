#pragma once 

struct Transform
{
	float x = 0.0f;
	float y = 0.0f;

	float prevX = 0.0f;
	float prevY = 0.0f;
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

struct Health
{
	int hp = 16;
	int maxHp = 16;
};

struct Damageable
{
	int invincibleTimer = 0;
	bool isDead = false;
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

struct PlayerStatus
{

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
	int hitDamage;

	EnemyState state;

	int direction;
	float moveSpeed;

	int attackTimer = 120;
};

struct CollisionState
{
	bool hitRightWall;
	bool hitLeftWall;
	bool hitGround;
	bool hitCeiling;
};