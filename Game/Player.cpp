#include "stdafx.h"
#include "Player.h"
#include "LifeManager.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
namespace
{
    const float JUMP      = {  700.0f };
    const float JUMPPOWER = { 1400.0f };
    const float HIGHJUMP  = { 2000.0f,};
    //const Vector3 FIRSTPOSITION = {917.4f,-27.0f,2514.0f};//本番用の座標
    const Vector3 FIRSTPOSITION = { 0.0f,0.0f,0.0f };
    float SPEEDPOWER = 240.0f;
}
Player::Player()
{
    m_position = FIRSTPOSITION;
	animationClips[enAnimationClip_Idle].Load("Assets/animData/playerIdle.tka");
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
    animationClips[enAnimationClip_Jump].Load("Assets/animData/playerJump.tka");
    animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	animationClips[enAnimationClip_Walk].Load("Assets/animData/playerwalk.tka");
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
    animationClips[enAnimationClip_Run].Load("Assets/animData/playerRun.tka");
    animationClips[enAnimationClip_Run].SetLoopFlag(true);

	m_playerRender.Init("Assets/modelData/player.tkm", animationClips, enAnimationClip_Num, enModelUpAxisZ);
    m_playerRender.SetPosition(FIRSTPOSITION);
	m_characterController.Init(15.0f, 35.0f, m_position);

    g_soundEngine->ResistWaveFileBank(3,"Assets/sound/jump.wav");
    g_soundEngine->ResistWaveFileBank(6,"Assets/sound/firstPosition.wav");
}

Player::~Player()
{

}

bool Player::Start()
{
  m_lifemanager = FindGO<LifeManager>("lifemanager");

    return true;
}

void Player::Update()
{
    Move();
    Rotation();
    ManagerState();
    Animation();
    Invincible();

    m_playerRender.Update();
    if (m_position.y <= -600.0f)
    {
        m_position = FIRSTPOSITION;
        m_playerRender.SetPosition(FIRSTPOSITION);
        m_characterController.SetPosition(m_position);
        m_lifemanager->m_hp += 0.5f;
        m_isinvincible = true;
        SoundSource* firstposition = NewGO<SoundSource>(6);
        firstposition->Init(6);
        firstposition->Play(false);
    }
}

void Player::Jump()
{
    m_moveSpeed.y += JUMPPOWER;
}

void Player::HighJump()
{
    m_moveSpeed.y += HIGHJUMP;
}

void Player::Move()
{
    //xzの移動速度を0.0fにする。

    m_moveSpeed.x = 0.0f;
    m_moveSpeed.z = 0.0f;

    //左スティックの入力量を取得。

    Vector3 stickL;

    stickL.x = g_pad[0]->GetLStickXF();
    stickL.y = g_pad[0]->GetLStickYF();

    //カメラの前方向と右方向のベクトルを持ってくる。
    Vector3 forward = g_camera3D->GetForward();
    Vector3 right = g_camera3D->GetRight();

    //y方向には移動させない。
    forward.y = 0.0f;
    forward.Normalize();
    right.y = 0.0f;
    right.Normalize();

    ////移動速度にスティックの入力量を加算する。
    //if (g_pad[0]->IsPress(enButtonB))
    //{
    //    return;
    //}
    //
    //else
    //{
    //    right *= stickL.x * SPEEDPOWER;
    //    forward *= stickL.y * SPEEDPOWER;
    //}
    //移動速度に上記で計算したベクトルを加算する。
   

    //地面に付いていたら。
    if (m_characterController.IsOnGround())
    {
        //重力を無くす。
        m_moveSpeed.y = 0.0f;
        jumpCount = 0;
    }

    if (g_pad[0]->IsPress(enButtonY))
    {
        SPEEDPOWER = 480.0f;
    }

    else
    {
        SPEEDPOWER = 240.0f;
    }

    right *= stickL.x * SPEEDPOWER;
    forward *= stickL.y * SPEEDPOWER;
        //Aボタンが押されたら。
        if (g_pad[0]->IsTrigger(enButtonA))
        {
            //ジャンプさせる。
            
            switch (getJumpItem)
            {
            case true:
                if (jumpCount < 2)
                {
                    SoundSource* jumpBGM = NewGO<SoundSource>(3);
                    jumpBGM->Init(3);
                    jumpBGM->Play(false);
                    m_moveSpeed.y = JUMP;
                    jumpCount++;

                }
                break;
            case false:
                if (jumpCount < 1)
                {
                    SoundSource* jumpBGM = NewGO<SoundSource>(3);
                    jumpBGM->Init(3);
                    jumpBGM->Play(false);
                    m_moveSpeed.y = JUMP;
                    jumpCount++;
                }
               
                break;

            }
     
        }

    
    //地面に付いていなかったら。
    else
    {
        //重力を発生させる。
        m_moveSpeed.y -= 20.0f;
    }
    m_moveSpeed += right + forward;

    //キャラクターコントローラーを使って座標を移動させる。
    m_position = m_characterController.Execute(m_moveSpeed, 1.0f / 60.0f);

    //絵描きさんに座標を教える。
    m_playerRender.SetPosition(m_position);
}

void Player::Invincible()//無敵の処理
{
    if (m_isinvincible == false)
    {
        return;
    }

    m_invincibleTime -= g_gameTime->GetFrameDeltaTime();

    if (m_invincibleTime <= 0.0f)
    {
        m_isinvincible = false;
        m_invincibleTime = 5.0f;
    }


}

void Player::Rotation()
{
    if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
    {
        //キャラクターの方向を変える。
        m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
        //絵描きさんに回転を教える。
        m_playerRender.SetRotation(m_rotation);
    }
}

void Player::ManagerState()
{

    if (m_characterController.IsOnGround() == false)
    {
        playerState = enAnimationClip_Jump;
        return;
    }

    if (fabsf(m_moveSpeed.x) >= 0.001f or fabsf(moveSpeed.z) >= 0.001f)
    {
        //ステートを2(歩き)にする。
        playerState = enAnimationClip_Walk;

        //ダッシュ判定
       if (g_pad[0]->IsPress(enButtonY))
        {
            playerState = 3;
        }
    }
 
    else
    {
        playerState = enAnimationClip_Idle;
    }
}


void Player::Animation()
{
    switch (playerState) {
        //プレイヤーステートが0(待機)だったら。
    case 0:
        //待機アニメーションを再生する。
        m_playerRender.PlayAnimation(enAnimationClip_Idle);
        break;
        //プレイヤーステートが１(歩き中)だったら。
    case 1:
        //歩きアニメーションを再生する。
        m_playerRender.PlayAnimation(enAnimationClip_Walk);
        break;

    case 2:
        //ジャンプアニメーションを再生する。
        m_playerRender.PlayAnimation(enAnimationClip_Jump);
        break;
    
    case 3:
        m_playerRender.PlayAnimation(enAnimationClip_Run);
        break;
    }

}

void Player::Render(RenderContext& rc)
{
    if (m_isinvincible == true)
    {
        float blink = 0.2;
        if (fmod(m_invincibleTime, blink * 2) < blink)
        {
            return; // 描画をスキップ
        }
    }
    m_playerRender.Draw(rc);

}


