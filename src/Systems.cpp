#include "Common.h"

void MovementSystem::Update(World& world)
{
    auto& transforms =world.GetPool<Transform>().data;

    for (auto& [entity, transform] : transforms)
    {
        Velocity& velocity = world.GetComponent<Velocity>(entity);
        if (world.HasComponent<CollisionState>(entity)) {
            CollisionState& collisionState = world.GetComponent<CollisionState>(entity);
            if (!collisionState.hitGround) velocity.vy += GRAVITY;
            if (velocity.vy > MAX_FALL_SPEED)velocity.vy = MAX_FALL_SPEED;
        }
            
        transform.prevX = transform.x;
        transform.prevY = transform.y;

        transform.x += velocity.vx;
        transform.y += velocity.vy;
    }
}

void CollisionSystem::Update(Map& map, World& world)
{
    auto& collisionStates = world.GetPool<CollisionState>().data;

    for (auto& [entity, collisionState] : collisionStates)
    {

        collisionState.hitCeiling = false;
        collisionState.hitGround = false;
        collisionState.hitRightWall = false;
        collisionState.hitLeftWall = false;

        ResolveCeilingCollision(map, world, entity);
        ResolveGroundCollision(map, world, entity);
        ResolveGroundSnap(map, world, entity);
        ResolveWallCollision(map, world, entity);

    }
}

void CollisionSystem::ResolveCeilingCollision(Map& map, World& world, int entity)
{
    Transform& transform = world.GetComponent<Transform>(entity);
    Velocity& velocity = world.GetComponent<Velocity>(entity);
    Collider& collider = world.GetComponent<Collider>(entity);
    CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

    if (velocity.vy >= 0)return;

    int headY = transform.y;
    int leftX = transform.x + RESPITE;
    int rightX = transform.x + collider.width - RESPITE;

    if (!map.IsBlockAtPixel(leftX, headY) &&
        !map.IsBlockAtPixel(rightX, headY))
        return;

    int tileY = (headY / TILE_SIZE + 1) * TILE_SIZE;
    transform.y = tileY;
    velocity.vy = 0;
    collisionState.hitCeiling = true;
}

void CollisionSystem::ResolveGroundCollision(Map& map, World& world, int entity)
{
    Transform& transform = world.GetComponent<Transform>(entity);
    Velocity& velocity = world.GetComponent<Velocity>(entity);
    Collider& collider = world.GetComponent<Collider>(entity);
    CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

    //落下中のみ.
    if (velocity.vy < 0)return;

    // 今の足のyと1フレーム前の足のyを取得.
    int prevFootY = transform.prevY + collider.height;
    int currFootY = transform.y + collider.height;

    // 左右の足.
    int leftX = transform.x + RESPITE;
    int rightX = transform.x + collider.width - RESPITE;

    /*
    //sweep
    int bestSweepGroundY = -1;
    // sweep 範囲（足の通過した X 範囲）
    int sweepLeft = min(prevX + FOOT_RESPITE, x + FOOT_RESPITE);
    int sweepRight = max(prevX + PLAYER_WIDTH - FOOT_RESPITE,
        x + PLAYER_WIDTH - FOOT_RESPITE);
    // 横方向 sweep
    for (int px = sweepLeft; px <= sweepRight; px++)
    {
        // 少し上まで見る（斜面・段差用）
        int g = map.GetGroundY(px, currFootY);
        if (g >= 0)
        {
            if (bestSweepGroundY < 0)
                bestSweepGroundY = g;
            else
                bestSweepGroundY = min(bestSweepGroundY, g);
        }
    }

    //初期化.
    int gL = bestSweepGroundY;
    int gR = bestSweepGroundY;
    */

    //初期化.
    int gL = -1;
    int gR = -1;

    //少し上まで見る.
    for (int offset = 0; offset <= MAX_STEP_HEIGHT; offset++)
    {
        //左右の足の地面のyを取得する.
        int checkY = currFootY - offset;
        int groundYL = map.GetGroundY(leftX, checkY);
        int groundYR = map.GetGroundY(rightX, checkY);

        //高い位置のyを保存.
        if (gL < 0)gL = groundYL;
        else if (groundYL > 0) gL = min(gL, groundYL);

        if (gR < 0)gR = groundYR;
        else if (groundYR > 0) gR = min(gR, groundYR);
    }

    //デバッグ用

    //高いほうのyを取得.
    int targetFootY = -1;
    if (gL > 0 && gR > 0)targetFootY = min(gL, gR);
    else targetFootY = max(gL, gR);

    //距離によってどうか.
    if (targetFootY >= 0)
    {
        //playerのyに変換.
        int targetY = targetFootY - collider.height;
        int step = transform.y - targetY;

        //足が地面のyより下か.
        if (currFootY >= targetFootY)
        {
            transform.y = targetY;
            velocity.vy = 0;
            collisionState.hitGround = true;
            return;
        }

        /*
        if (step > 0 && step <= MAX_STEP_HEIGHT)
        {
            y -= step;
            vy = 0;
            isGround = true;
            return;
        }
        */
    }
}

void CollisionSystem::ResolveGroundSnap(Map& map, World& world, int entity)
{
    Transform& transform = world.GetComponent<Transform>(entity);
    Velocity& velocity = world.GetComponent<Velocity>(entity);
    CollisionState& collisionState = world.GetComponent<CollisionState>(entity);
    Collider& collider = world.GetComponent<Collider>(entity);

    // 上昇中・ジャンプ中は吸いつかせない.
    if (velocity.vy < 0) return;

    // playerの足.
    int footY = transform.y + collider.height;

    // playerの左右の足.
    int leftX = transform.x + RESPITE;
    int rightX = transform.x + collider.width - RESPITE;

    int gL = -1;
    int gR = -1;

    //少し下から少し上までのブロックを見る.
    for (int offset = -MAX_STEP_HEIGHT; offset <= MAX_STEP_HEIGHT; offset++)
    {
        //左右の足の地面の高さを取得する.
        int checkY = footY - offset;

        int groundYL = map.GetGroundY(leftX, checkY);
        int groundYR = map.GetGroundY(rightX, checkY);

        //高い位置のyを保存.
        if (gL < 0)gL = groundYL;
        else if (groundYL > 0) gL = min(gL, groundYL);

        if (gR < 0)gR = groundYR;
        else if (groundYR > 0) gR = min(gR, groundYR);
    }

    //左右の高いほうの地面のyを取得.
    int targetFootY = -1;
    if (gL >= 0 && gR >= 0) targetFootY = min(gL, gR);
    else targetFootY = max(gL, gR);

    //空中なら終わり.
    if (targetFootY < 0) return;

    //足と地面の差を取得.
    int delta = targetFootY - footY;

    int snapHeight = DASH_SNAP_HEIGHT;

    // 「少し下にある地面だけ」吸いつく.
    if (delta >= 0 && delta <= snapHeight)
    {
        transform.y += delta;
        velocity.vy = 0;
        collisionState.hitGround = true;
    }
}

void CollisionSystem::ResolveWallCollision(Map& map, World& world, int entity)
{
    Transform& transform = world.GetComponent<Transform>(entity);
    Velocity& velocity = world.GetComponent<Velocity>(entity);
    Collider& collider = world.GetComponent<Collider>(entity);
    CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

    if (velocity.vx == 0) return;

    const int topY = transform.y + 2;
    const int bottomY = transform.y + collider.height - 6;

    if (velocity.vx > 0)
    {
        // 右壁
        int rightX = transform.x + collider.width;

        if (map.IsBlockAtPixel(rightX, topY) ||
            map.IsBlockAtPixel(rightX, bottomY))
        {
            int tileX = (rightX / TILE_SIZE) * TILE_SIZE;
            transform.x = tileX - collider.width;
            velocity.vx = 0;
            collisionState.hitRightWall = true;
            
        }
    }
    else
    {
        // 左壁
        int leftX = transform.x;

        if (map.IsBlockAtPixel(leftX, topY) ||
            map.IsBlockAtPixel(leftX, bottomY))
        {
            int tileX = (leftX / TILE_SIZE + 1) * TILE_SIZE;
            transform.x = tileX;
            velocity.vx = 0;
            collisionState.hitLeftWall = true;
        }
    }
}

void PlayerMovementSystem::Update(Map& map, World& world)
{
    auto& playerMovements = world.GetPool<PlayerMovement>().data;

    for (auto& [entity, playerMovement] : playerMovements)
    {
        Velocity& velocity = world.GetComponent<Velocity>(entity);
        Transform& transform = world.GetComponent<Transform>(entity);
        PlayerInput& playerInput = world.GetComponent<PlayerInput>(entity);
        CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

        playerMovement.move = playerInput.move;
        playerMovement.canJump = (playerMovement.coyoteTimer > 0 && playerInput.jumpPressed) || 
                                     (collisionState.hitGround && playerMovement.jumpBufferTimer > 0);
        playerMovement.canWallJump = (playerMovement.coyoteTimer > 0 && playerInput.jumpPressed) ||
                                         (playerMovement.state == PlayerState::Wall && playerMovement.jumpBufferTimer > 0);

        if (collisionState.hitGround && playerMovement.dashTimer <= 0 && !playerMovement.canDash)
        {
            playerMovement.state = PlayerState::Idle;
        }

        if (playerMovement.state != PlayerState::Dash)
        {
            
            if (playerMovement.move < 0) playerMovement.facing = Facing::Left;
            if (playerMovement.move > 0) playerMovement.facing = Facing::Right;

            if (collisionState.hitGround && (playerMovement.state == PlayerState::Fall || playerMovement.move == 0))
            {
                playerMovement.state = PlayerState::Idle;
            }

            if (collisionState.hitGround && playerMovement.move != 0) {
                playerMovement.state = PlayerState::Run;
            }

            if (collisionState.hitGround && playerMovement.canDash && playerInput.dashPressed)
            {
                playerMovement.dashTimer = DASH_DURATION;
                playerMovement.canDash = false;
                playerMovement.state = PlayerState::Dash;
            }
        }

        if (playerMovement.dashTimer <= 0 && collisionState.hitGround && (!playerInput.jumpPressed))
        {
            playerMovement.canDash = true;
        }

        if (playerMovement.state != PlayerState::Wall && playerMovement.canJump)
        {
            playerMovement.canJump = false;
            playerMovement.coyoteTimer = 0;
            playerMovement.jumpBufferTimer = 0;
            playerMovement.dashTimer = 0;
            velocity.vy = -JUMP_SPEED;
            playerMovement.state = PlayerState::Jump;
        }

        if (!collisionState.hitGround && playerMovement.canWallJump)
        {
            playerMovement.canWallJump = false;
            playerMovement.coyoteTimer = 0;
            playerMovement.jumpBufferTimer = 0;
            velocity.vy = -WALL_JUMP_Y_SPEED;
            playerMovement.sx = WALL_JUMP_X_SPEED;
            velocity.vx = (playerMovement.facing == Facing::Right) ? -playerMovement.sx : playerMovement.sx;
            playerMovement.wallJumpLockTimer = WALL_JUMP_LOCK_FRAMES;
            playerMovement.state = PlayerState::Jump;
        }

        if (velocity.vy > 0)
        {
            playerMovement.dashTimer = 0;
            playerMovement.state = PlayerState::Fall;
        }

        if (!collisionState.hitGround && velocity.vy > 0)
        {
            if (IsTouchingWall(map, playerMovement.move, entity, world))
            {
                playerMovement.state = PlayerState::Wall;
                velocity.vy = WALL_SLIDE_SPEED;
            }
        }


        switch (playerMovement.state)
        {
        case PlayerState::Idle:
        {
            playerMovement.sx = RUN_SPEED;
        }
            break;
        case PlayerState::Run:
        {
            playerMovement.sx = RUN_SPEED;
        }   
            break;
        case PlayerState::Jump: break;
        case PlayerState::Fall: break;
        case PlayerState::Dash: 
            if (playerMovement.dashTimer == DASH_DURATION)
            {
                //ダッシュのスピードを
                playerMovement.sx = DASH_SPEED;
                velocity.vx = (playerMovement.facing == Facing::Right) ? playerMovement.sx : -playerMovement.sx;
            }

            playerMovement.dashTimer--;
            break;
        case PlayerState::Wall: 
            playerMovement.sx = RUN_SPEED;
            break;

        }

        
        if (playerMovement.state == PlayerState::Dash)
        {
        }
        else
        {
            //if (!isGround) {
            //    //空中での速度制御.
            //    //壁ジャンプでのkeylock.
            //    if (wallJumpLockTimer > 0)
            //    {
            //        wallJumpLockTimer--;
            //    }
            //    ApplyAirControl(world);
            //}
            //else
            //{
            //    //地上での速度.
            //    velocity.vx = sx * move;
            //}
            velocity.vx = playerMovement.sx * playerMovement.move;
        }
    }
}

bool PlayerMovementSystem::IsTouchingWall(Map& map, int dir,int entity, World& world) {
    Transform& transform = world.GetComponent<Transform>(entity);

    if (dir == 0)return false;

    int checkX = (dir > 0) ? (transform.x + PLAYER_WIDTH) : transform.x - 1;
    int topY = transform.y + 4;
    int bottomY = transform.y + PLAYER_HEIGHT - 4;

    return map.IsBlockAtPixel(checkX, topY) ||
        map.IsBlockAtPixel(checkX, bottomY);
}

void isGroundSystem::isGround(Map& map, World& world)
{

    auto& collisionStates = world.GetPool<CollisionState>().data;

    for (auto& [entity, collisionState] : collisionStates)
    {
        Transform& transform = world.GetComponent<Transform>(entity);

        //playerの足.
        const int footY = transform.y + PLAYER_HEIGHT;

        //playerの左右の足.
        const int leftX = transform.x + RESPITE;
        const int rightX = transform.x + PLAYER_WIDTH - RESPITE;

        //左右の足の地面のyを取得.
        int gL = map.GetGroundY(leftX, footY);
        int gR = map.GetGroundY(rightX, footY);

        //左右の足が地面のyより高いか低いかの判定.
        if (gL > 0 && gL <= footY)
        {
            collisionState.hitGround = true;
            return;
        }
        if (gR > 0 && gR <= footY)
        {
            collisionState.hitGround = true;
            return;
        }

        collisionState.hitGround = false;
        return;
    }
}

void PlayerTimerSystem::Update(World& world)
{
    auto& playerMovements = world.GetPool<PlayerMovement>().data;

    for (auto& [entity, playerMovement] : playerMovements)
    {
        Transform& transform = world.GetComponent<Transform>(entity);
        PlayerInput& playerInput = world.GetComponent<PlayerInput>(entity);
        CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

        if (playerInput.jumpPressed)
        {
            playerMovement.jumpBufferTimer = JUMP_BUFFER_TIME;
        }
        else if (playerMovement.jumpBufferTimer > 0)
        {
            playerMovement.jumpBufferTimer--;
        }

        if (collisionState.hitGround)
        {
            playerMovement.coyoteTimer = COYOTE_TIME;
        }
        else if (playerMovement.coyoteTimer > 0)
        {
            playerMovement.coyoteTimer--;
        }

    }
}

void RenderSystem::Update(World& world, Camera& camera)
{
    auto& transforms = world.GetPool<Transform>().data;

    for (auto& [entity, transform] : transforms)
    {
        if (!world.HasComponent<PlayerMovement>(entity))
            continue;

        if (!world.HasComponent<Velocity>(entity))
            continue;

        if (!world.HasComponent<CollisionState>(entity))
            continue;
        Velocity& velocity = world.GetComponent<Velocity>(entity);
        PlayerMovement& playerMovement = world.GetComponent<PlayerMovement>(entity);
        CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

        float Ex = camera.WorldToScreenX(transform.x);
        float Ey = camera.WorldToScreenY(transform.y);

        if (playerMovement.state == PlayerState::Idle)DrawString(20, 40, "idle", GetColor(255, 255, 255));
        if (playerMovement.state == PlayerState::Run)DrawString(20, 40, "run", GetColor(255, 255, 255));
        if (playerMovement.state == PlayerState::Fall)DrawString(20, 40, "fall", GetColor(255, 255, 255));
        if (playerMovement.state == PlayerState::Jump)DrawString(20, 40, "jump", GetColor(255, 255, 255));
        if (playerMovement.state == PlayerState::Dash)DrawString(20, 40, "dash", GetColor(255, 255, 255));
        if (playerMovement.state == PlayerState::Wall)DrawString(20, 40, "wall", GetColor(255, 255, 255));
        if (playerMovement.canDash)DrawString(20, 60, "dtrue", GetColor(255, 255, 255));
        else DrawString(20, 60, "dfalse", GetColor(255, 255, 255));
        if (collisionState.hitGround)DrawString(20, 100, "g,true", GetColor(255, 255, 255));
        else DrawString(20, 100, "g,false", GetColor(255, 255, 255));
        if (playerMovement.canJump)DrawString(20, 120, "true", GetColor(255, 255, 255));
        else DrawString(20, 120, "false", GetColor(255, 255, 255));
        DrawFormatString(20, 80, GetColor(255, 255, 255), "%d", playerMovement.dashTimer);
        DrawFormatString(60, 80, GetColor(255, 255, 255), "%d", static_cast<int>(transform.x));
        DrawFormatString(100, 80, GetColor(255, 255, 255), "%d", static_cast<int>(transform.y));
        DrawFormatString(140, 80, GetColor(255, 255, 255), "%d", playerMovement.coyoteTimer);
        DrawFormatString(180, 80, GetColor(255, 255, 255), "%d", playerMovement.jumpBufferTimer);
        DrawFormatString(220, 80, GetColor(255, 255, 255), "%d", static_cast<int>(velocity.vx));
        DrawFormatString(260, 80, GetColor(255, 255, 255), "%d", static_cast<int>(velocity.vy));

        DrawBox(
            static_cast<int>(Ex),
            static_cast<int>(Ey),
            static_cast<int>(Ex + 16),
            static_cast<int>(Ey + 16),
            GetColor(255, 255, 255), TRUE
        );

        if (playerMovement.facing == Facing::Right)//キャラの向き
        {
            DrawCircle(static_cast<int>(Ex + 16), static_cast<int>(Ey), 1, GetColor(255, 0, 0), true, true);
        }
        if (playerMovement.facing == Facing::Left)
        {
            DrawCircle(static_cast<int>(Ex), static_cast<int>(Ey), 1, GetColor(255, 0, 0), true, true);
        }

        DrawCircle(static_cast<int>(Ex + RESPITE), static_cast<int>(Ey + PLAYER_HEIGHT), 1, GetColor(0, 255, 0), true, true);
        DrawCircle(static_cast<int>(Ex + PLAYER_WIDTH - RESPITE), static_cast<int>(Ey + PLAYER_HEIGHT), 1, GetColor(0, 255, 0), true, true);
        DrawCircle(static_cast<int>(Ex + PLAYER_WIDTH / 2), static_cast<int>(Ey + PLAYER_HEIGHT), 1, GetColor(0, 255, 255), true, true);

        DrawCircle(static_cast<int>(Ex), static_cast<int>(Ey + 2), 1, GetColor(255, 255, 0), true, true);
        DrawCircle(static_cast<int>(Ex), static_cast<int>(Ey + PLAYER_HEIGHT - 4), 1, GetColor(255, 255, 0), true, true);

        DrawCircle(static_cast<int>(Ex + PLAYER_WIDTH), static_cast<int>(Ey + 2), 1, GetColor(255, 255, 0), true, true);
        DrawCircle(static_cast<int>(Ex + PLAYER_WIDTH), static_cast<int>(Ey + PLAYER_HEIGHT - 4), 1, GetColor(255, 255, 0), true, true);

        DrawCircle(static_cast<int>(Ex + RESPITE), static_cast<int>(Ey), 1, GetColor(255, 0, 255), true, true);
        DrawCircle(static_cast<int>(Ex + PLAYER_WIDTH - RESPITE), static_cast<int>(Ey), 1, GetColor(255, 0, 255), true, true);
    }

    auto& enemies = world.GetPool<Enemy>().data;

    for (auto& [entity, enemy] : enemies)
    {
        Transform& transform = world.GetComponent<Transform>(entity);
        CollisionState& collisionState = world.GetComponent<CollisionState>(entity);

        float x = camera.WorldToScreenX(transform.x);
        float y = camera.WorldToScreenY(transform.y);

        DrawFormatString(x, y - PLAYER_HEIGHT, GetColor(255, 255, 255), "%d", enemy.hp);
        DrawFormatString(x, y - PLAYER_HEIGHT * 2, GetColor(255, 255, 255), "%d", enemy.direction);
        if (collisionState.hitLeftWall || collisionState.hitRightWall)DrawString(x + 10, y - PLAYER_HEIGHT, "true", GetColor(255, 255, 255));
        else DrawString(x + 10, y - PLAYER_HEIGHT, "false", GetColor(255, 255, 255));
        DrawBox(
            static_cast<int>(x),
            static_cast<int>(y),
            static_cast<int>(x + 16),
            static_cast<int>(y + 16),
            GetColor(255, 0, 0),
            TRUE
        );
    }

    auto& bullets = world.GetPool<Bullet>().data;

    for (auto& [bulletEntity, bullet] : bullets)
    {
        Transform& bulletTransform = world.GetComponent<Transform>(bulletEntity);

        float Ex = camera.WorldToScreenX(bulletTransform.x);
        float Ey = camera.WorldToScreenY(bulletTransform.y);
        DrawCircle(static_cast<int>(Ex), static_cast<int>(Ey), 1, GetColor(0, 255, 0), true, true);
    }
}

void PlayerInputSystem::Update(World& world)
{
    auto& playerInputs = world.GetPool<PlayerInput>().data;

    for (auto& [entity, playerInput] : playerInputs)
    {
        if (Input::Trigger(KEY_JUMP)) {
            playerInput.jumpPressed = true;
        }
        else {
            playerInput.jumpPressed = false;
        }

        if (Input::Trigger(KEY_DASH)) {
            playerInput.dashPressed = true;
        }
        else {
            playerInput.dashPressed = false;
        }

        if (Input::Press(KEY_LEFT)) {
            playerInput.move = -1;
        }
        else if (Input::Press(KEY_RIGHT)) {
            playerInput.move = 1;
        }
        else {
            playerInput.move = 0;
        }

        if (Input::Trigger(KEY_SHOT)) {
            playerInput.attackPressed = true;
        }
        else
        {
            playerInput.attackPressed = false;
        }
    }
}

void PlayerAttackSystem::Update(World& world)
{
    auto& playerInputs = world.GetPool<PlayerInput>().data;

    for (auto& [entity, playerInput] : playerInputs)
    {
        Transform& transform = world.GetComponent<Transform>(entity);
        PlayerMovement& playerMovement = world.GetComponent<PlayerMovement>(entity);

        if (playerInput.attackPressed) {
            Entity bulletEntity = world.CreateEntity();
            world.AddComponent(
                bulletEntity,
                Faction{
                    Factions::Player
                }
            );
            world.AddComponent(
                bulletEntity,
                Bullet{
                    BULLET_DAMAGE,
                    BULLET_LIFETIME
                }
            );
            world.AddComponent(
                bulletEntity,
                Transform{
                    transform.x + PLAYER_HEIGHT / 2,
                    transform.y + PLAYER_WIDTH / 2
                }
            );
            world.AddComponent(
                bulletEntity,
                Velocity{
                    BULLET_X_SPEED * static_cast<float>(playerMovement.facing),
                    BULLET_Y_SPEED
                }
            );
               
        }
    }
}

void BulletSystem::Update(Map& map, World& world)
{
    auto& bullets = world.GetPool<Bullet>().data;

    std::vector<Entity> destroyList;

    for (auto& [bulletEntity, bullet] : bullets)
    {
        Transform& bulletTransform = world.GetComponent<Transform>(bulletEntity);
        Velocity& bulletVelocity = world.GetComponent<Velocity>(bulletEntity);
        Faction& faction = world.GetComponent<Faction>(bulletEntity);

        bullet.lifetime--;

        if (bullet.lifetime <= 0)
        {
            destroyList.push_back(bulletEntity);
            continue;
        }
        if (map.IsBlockAtPixel(bulletTransform.x, bulletTransform.y)) {
            destroyList.push_back(bulletEntity);
            continue;
        }

        if (faction.faction == Factions::Player) {
            auto& enemies = world.GetPool<Enemy>().data;
            for (auto& [enemyEntity, enemy] : enemies)
            {
                Transform& enemyTransform = world.GetComponent<Transform>(enemyEntity);

                if (enemy.state == EnemyState::Dead)continue;

                if (enemyTransform.x < bulletTransform.x &&
                    bulletTransform.x < enemyTransform.x + PLAYER_WIDTH &&
                    enemyTransform.y < bulletTransform.y &&
                    bulletTransform.y < enemyTransform.y + PLAYER_HEIGHT)
                {
                    destroyList.push_back(bulletEntity);
                    enemy.state = EnemyState::Damage;
                    enemy.hitDamage = bullet.damage;

                    break;
                }



            }
        }
    }


    for (Entity entity : destroyList)
    {
        world.DestroyEntity(entity);
    }
}

Entity EnemySystem::SpawnEnemy(World& world, float x, float y)
{
    Entity enemyEntity = world.CreateEntity();

    world.AddComponent(
        enemyEntity,
        Transform{ x, y }
    );

    world.AddComponent(
        enemyEntity,
        Velocity{ 0.0f, 0.0f }
    );

    world.AddComponent(
        enemyEntity,
        Collider{
           ENEMY_WIDTH,
           ENEMY_HEIGHT
        }
    );

    world.AddComponent(
        enemyEntity,
        Health{
            3,
            3
        }
    );

    world.AddComponent(
        enemyEntity,
        Enemy{
            0,
            EnemyState::Idle,
            -1,
            1.5f
        }
    );

    world.AddComponent(
        enemyEntity,
        CollisionState{
            false,
            false,
            false,
            false
        }
    );

    return enemyEntity;
}

void EnemySystem::Update(Map& map, World& world)
{
    auto& enemies = world.GetPool<Enemy>().data;

    std::vector<Entity> destroyList;
    bool enemyspown = false;

    for (auto& [enemyEntity, enemy] : enemies)
    {
        if (enemy.state == EnemyState::Damage)
        {
            enemy.state = EnemyState::Move;
            enemy.hp -= enemy.hitDamage;
            enemy.hitDamage = 0;
        }

        if (enemy.hp <= 0) {
            enemy.state = EnemyState::Dead;
            enemyspown = true;
            destroyList.push_back(enemyEntity);
        }

        if (enemy.state == EnemyState::Dead ||
            enemy.state == EnemyState::Damage)
        {
            continue;
        }

    }

    for (Entity entity : destroyList)
    {
        world.DestroyEntity(entity);
    }

    if (enemyspown) {
        SpawnEnemy(world, 300, 100);
    }

}

void EnemyAiSystem::Update(Map& map, World& world)
{
    auto& enemies = world.GetPool<Enemy>().data;

    for (auto& [entity, enemy] : enemies)
    {
        Transform& transform = world.GetComponent<Transform>(entity);
        Collider& collider = world.GetComponent<Collider>(entity);

        if (enemy.state == EnemyState::Idle)enemy.state = EnemyState::Move;
        if (enemy.state != EnemyState::Move)continue;


        auto& velocity = world.GetComponent<Velocity>(entity);

        // 壁に当たっていたら反転
        auto& collisionState = world.GetComponent<CollisionState>(entity);

        if (collisionState.hitRightWall || collisionState.hitLeftWall)
        {
            enemy.direction *= -1;
        }
        else if (collisionState.hitGround)
        {
            int frontX;
            if (enemy.direction > 0)
                frontX = transform.x + collider.width + 1;
            else
                frontX = transform.x - 1;

            int footY = transform.y + collider.height;

            // 前方の足元に地面があるか
            if (map.GetGroundY(frontX, footY + 2) < 0)
            {
                enemy.direction *= -1;
            }

        }

        // 移動方向を速度に反映
        velocity.vx = enemy.direction * enemy.moveSpeed;

    }

}