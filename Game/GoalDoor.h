#pragma once
class Player;
class ThirdGame;
class BossEnemy;
class FinalClear;
class GoalDoor : public IGameObject
{
public:
	GoalDoor(){}
	~GoalDoor(){}

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void Clear();

	ModelRender m_DoorModelRender;
	Vector3 m_position;
	bool isDelete = false;
	bool isKillBossEnemy = false;
private:
	Player* m_player;
	ThirdGame* m_thirdgame;
	BossEnemy* m_bossenemy;
	FinalClear* m_finalclear;
};

