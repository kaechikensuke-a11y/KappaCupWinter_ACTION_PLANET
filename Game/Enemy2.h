#pragma once
class Player;
class HPBar;
class LifeManager;
class Enemy2 : public IGameObject
{
public:
	Enemy2(){}
	~Enemy2(){}

	void Update();
	bool Start();
	void Move();
	void FindPlayer();//プレイヤーを追いかける関数
	void Render(RenderContext& rc);
	void SetPosition(const Vector3& pos) { m_position = pos; }
	bool m_isSecondPlayerAttack = false;//プレイヤーを攻撃したかどうか管理する
private:
	void Rotation();
	void SearchPlayer();//プレイヤーを見つける関数
	void GetWall(Player* m_player);
	void Damage();

	CharacterController m_characterController;
	PhysicsGhostObject  m_deadObject;
	PhysicsGhostObject  m_attackObject;
	SphereCollider      m_sphereCollider;
	ModelRender         m_enemyModelRender;
	ModelRender         m_jumpModelRender;
	Quaternion          m_rotation;
	FontRender          m_fontRender;
	RigidBody           m_rigidBody;

	Vector3 m_position = Vector3(100.0f, 0.0f, 100.0f);
	Vector3 m_forward; 
	Vector3 m_moveSpeed;

	Player*      m_player = nullptr;
	HPBar*       m_hpbar;
	LifeManager* m_lifemanager;

	int m_timer = 25.0f;
	int jumpCount = 0;
	bool m_isattack = false;
	bool m_isSearchPlayer = false;
	bool m_find = false;
	bool m_isDraw = false;
	bool m_isDead = false;

};

