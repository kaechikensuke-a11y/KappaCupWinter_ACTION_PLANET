#pragma once
class Player;
class GameCamera;
class GoastEnemy;
class Enemy2;
class HPBar;
class GameOver;
class ThirdStage;
class BossEnemy;
class GoalDoor;
class FinalClear;

class ThirdGame : public IGameObject
{
public:
	ThirdGame();
	~ThirdGame();

	void Update();
	void Render(RenderContext& rc);

	float m_thirdSecond = 180.0f;
private:
	FontRender m_timerFontRender;
	FontRender m_playerPosFontRender;
	GameCamera* m_gamecamera;
	GoastEnemy* m_goastenemy;
	ThirdStage* m_thirdstage;
	FinalClear* m_finalclear;
	GoalDoor* m_goaldoor;
	BossEnemy* m_bossenemy;
	GameOver  * m_gameover;
	Player    * m_player;
	Enemy2    * m_enemy2;
	HPBar     * m_hpbar;


};

