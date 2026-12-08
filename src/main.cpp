#include "Common.h"

#include <Windows.h>
#include <string>

// ==============================
// エントリーポイント
// ==============================
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int){
    
    SetOutApplicationLogValidFlag(FALSE);// ログ非表示

    ChangeWindowMode(TRUE);// ウィンドウ設定
    SetGraphMode(SCREEN_WIDTH * SCALE, SCREEN_HEIGHT * SCALE, 32);
    if (DxLib_Init() == -1) return -1;// DXライブラリ初期化

    Graphics::Init();
    SetDrawScreen(DX_SCREEN_BACK);

    World world;
    int prevTime = GetNowCount();// フレーム制御用
    Player player(world);
    Map map;

    MovementSystem movementSystem;
    isGroundSystem isgroundSystem;
    PlayerTimerSystem playerTimerSystem;
    PlayerMovementSystem playerMovementSystem;
    CollisionSystem collisionSystem;
    RenderSystem renderSystem;

    // ==============================
    // メインループ
    // ==============================
    while (ProcessMessage() == 0)
    {
        Graphics::Begin();
        // --------------------------
        // フレーム開始時間
        // --------------------------
        int currentTime = GetNowCount();
        int deltaTime = currentTime - prevTime;
        prevTime = currentTime;

        // --------------------------
        // 入力更新（後で関数化）
        // --------------------------
        // GetHitKeyStateAll などをここに置く予定
        Input::Update();
        movementSystem.Update(world);

        // --------------------------
        // 更新（Update）
        // --------------------------
        // プレイヤー更新
        // 当たり判定
        // 状態遷移
        // 
        isgroundSystem.isGround(map, world);
        collisionSystem.Update(map, world);
        playerTimerSystem.Update(world);
        playerMovementSystem.Update(map, world);
        
       // player.Update(map, world);




        // --------------------------
        // 描画（Draw）
        // --------------------------
        renderSystem.Update(world);
        map.DrawMap();


        DrawString(20, 20, "Game Loop Running", GetColor(255, 255, 255));

        Graphics::End();
        ScreenFlip();

        // --------------------------
        // FPS制御
        // --------------------------
        int frameTime = GetNowCount() - currentTime;
        int waitTime = (1000 / TARGET_FPS) - frameTime;
        if (waitTime > 0)
        {
            WaitTimer(waitTime);
        }
    }

    // ==============================
    // 終了処理
    // ==============================
    DxLib_End();
    return 0;
}