#pragma once

class Player;
class HPBar;
class LifeManager;

class GoastEnemy : public IGameObject
{
public:
	GoastEnemy() {}
	~GoastEnemy() {}

	void Update();
	void Render(RenderContext& rc);
	bool Start();
	void Move();
	void Findplayer();//プレイヤーを追いかける関数
	void SetPosition(const Vector3& pos) { m_position = pos; }
	bool m_isPlayerAttack = false;//プレイヤーを攻撃したかどうか

private:
	void Rotation();
	void SearchPlayer();
	void GetWall(Player *m_player);
	void Damage();
//ポジションをせっていする。
	PhysicsGhostObject m_deadObject;
	PhysicsGhostObject m_attackObject;
	Vector3        m_position = Vector3(100.0f, 0.0f, 100.0f);
	Vector3        m_forward; //前に進むコード(Z方向のこと)
	Vector3        m_moveSpeed;
	ModelRender    m_enemyModelRender;
	Quaternion     m_rotation;
	Player*        m_player = nullptr;
	HPBar*         m_hpbar;
	LifeManager*   m_lifemanager;
	SphereCollider m_spherCollider; //当たり判定
	RigidBody      m_rigidBody; //物理演算を行うもの
	FontRender     m_fontRender;
	CharacterController m_characterController;
	int m_timer = 25.0f;
	bool m_isattack = false;
	bool m_isSearchPlayer = false; //プレイヤーを見つけたかどうか
	bool m_find = false;
	int  m_bgm = 0;
	int m_sound = 0;
	
};

