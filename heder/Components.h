#pragma once
 
struct Transform
{
	float x = 0.0f;
	float y = 0.0f;

	float prevX = 0.0f;
	float prevY = 0.0f;

	bool isGround;
};

struct Velocity
{
	float vx = 0.0f;
	float vy = 0.0f;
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