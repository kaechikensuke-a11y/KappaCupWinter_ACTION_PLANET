#pragma once
#include "sound/SoundSource.h"
class LifeManager;

class Player : public IGameObject
{
public:
	Player();
	~Player();

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void Move();
	void SetPosition(const Vector3& pos) { m_position = pos; }
	void ManagerState();
	void Animation();
	void Rotation();
	void Invincible();
	void Jump();
	void HighJump();

	enum EnAnimationClip
	{
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Num,
	};

	CharacterController& GetCharacterController()//&をつけることで呼び出し側で変更することができる
	{
		return m_characterController;
	}

	//プレイヤーのポジションをエネミーが取得する
	const Vector3& GetPosition() const
	{
		return m_position;
	}

	ModelRender         m_playerRender;
	Vector3             m_position;
	Vector3             m_moveSpeed;
	Quaternion          m_rotation;
	AnimationClip       animationClips[enAnimationClip_Num];
	CharacterController m_characterController;
	Vector3 moveSpeed;

	int playerState = 0;
	int jumpCount   = 0;
	float m_invincibleTime = 5;//無敵時間
	bool getJumpItem = false;
	bool m_isinvincible = false;//無敵時間かどうか
private:
	LifeManager* m_lifemanager;
	
};

