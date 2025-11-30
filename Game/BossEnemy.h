#pragma once
class Player;
class HPBar;
class LifeManager;
class GoastEnemy;
class Enemy2;
class GoalDoor;
class BossEnemy : public IGameObject
{
public:
	~BossEnemy();
	void Update();
	bool Start();
	void Move();
	void FindPlayer();
	void Render(RenderContext& rc);
	void SetPosition(const Vector3& pos) { m_position = pos;}
	Vector3 GetPosition()
	{
		return m_position;
	}

	bool m_isThirdPlayerAttack = false;
	bool  m_isdead = false;
private:
	void Rotation();
	void SearchPlayer();
	void GetWall(Player* m_player);
	void Invincible();

	CharacterController m_characterController;
	PhysicsGhostObject m_deadObject;
	PhysicsGhostObject m_attackObject;
	SphereCollider m_sphereCollider;
	ModelRender m_bossModelRender;
	Quaternion m_rotation;
	FontRender m_fontRender;
	RigidBody m_rigidBody;

	Vector3 m_position = Vector3{ 100.0f,0.0f,100.0f };
	Vector3 m_forward;
	Vector3 m_moveSpeed;

	Player* m_player = nullptr;
	HPBar* m_hpbar;
	LifeManager* m_lifemanager;
	GoastEnemy* m_goastenemy;
	Enemy2* m_enemy2;
	GoalDoor* m_goaldoor;

	int   m_timer            = 25.0f;
	int   m_jumpCount        = 0;
	int   m_teleportCount    = 1;
	int   m_deathCount       = 0;
	float m_spawn            = 0.0f;
	float m_spawnInterval    = 5.0f;
	float m_teleport         = 0.0f;
	float m_teleportinterval = 100.0f;
	float m_deathtimer       = 5.0f;
	bool  m_isattack         = false;
	bool  m_isSearchPlayer   = false;
	bool  m_isspawn          = false;
	bool  m_isinvincible     = false;

};

